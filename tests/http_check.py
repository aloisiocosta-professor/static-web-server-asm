import os, socket, subprocess, sys, tempfile, time
from pathlib import Path

def exchange(parts,port=18329):
    with socket.create_connection(("127.0.0.1",port), timeout=4) as s:
        for part in parts:
            s.sendall(part)
        data = bytearray()
        while block := s.recv(65536):
            data.extend(block)
        return bytes(data).split(b"\r\n\r\n",1)

with tempfile.TemporaryDirectory() as root:
    payload = bytes(range(256))*257
    Path(root,"index.html").write_bytes(b"home")
    Path(root,"data.bin").write_bytes(payload)
    Path(root,"app.css").write_bytes(b"body{}")
    import gzip
    dynamic = b"Assembly and HTTP. "*4096
    Path(root,"note.txt").write_bytes(dynamic)
    compressed = gzip.compress(b"body{}")
    Path(root,"app.css.gz").write_bytes(compressed)
    Path(root,"docs").mkdir()
    Path(root,"docs/index.html").write_bytes(b"docs")
    Path(root,"docs/site.css").write_bytes(b"css")
    if os.name != "nt":
        Path(root,"alias").symlink_to("docs", target_is_directory=True)
    Path(root,"404.html").write_bytes(b"lost")
    p = subprocess.Popen([*sys.argv[1:-1],str(Path(sys.argv[-1]).resolve()),"--root",root,"--port","18329","--health"], env={**os.environ,"SERVER_PORT":"18090","SERVER_HEALTH":"false","SERVER_ROOT":"absent"})
    try:
        for _ in range(100):
            assert p.poll() is None, "server stopped"
            try:
                h,b = exchange([b"GET / HTTP/1.1\r\n",b"Host: localhost\r\n\r\n"])
                break
            except ConnectionRefusedError:
                time.sleep(.05)
        else:
            raise RuntimeError("startup timeout")
        assert b == b"home" and b"text/html" in h
        import re
        tag = re.search(rb'ETag: (W/"[0-9a-f]+-4")',h)[1]
        date = re.search(rb'Last-Modified: ([^\r]+)',h)[1]
        for condition,code in [(b"If-None-Match: "+tag,304),
                               (b'If-None-Match: "old", '+tag[2:],304),
                               (b"If-None-Match: *",304),
                               (b"If-Match: "+tag,412),
                               (b"If-Match: *",200),
                               (b"If-Modified-Since: "+date,304),
                               (b'If-None-Match: "old"\r\nIf-Modified-Since: '+date,200),
                               (b"Range: bytes=1-2\r\nIf-Range: "+date,206)]:
            resp,body=exchange([b"GET / HTTP/1.1\r\nHost: localhost\r\n"+condition+b"\r\n\r\n"])
            assert int(resp.split()[1]) == code,(condition,resp)
            assert body == {200:b"home",206:b"om"}.get(code,b"")
        assert b"Content-Length: 4" in h
        h,b = exchange([b"GET /app.css HTTP/1.1\r\nHost: localhost\r\n\r\n"])
        assert b"text/css" in h and b == b"body{}"
        assert b"Cache-Control: max-age=31536000" in h
        for enc,data in [("br, gzip",compressed),("gzip;q=0",b"body{}"),("zstd",b"body{}")]:
            h,b=exchange([f"GET /app.css HTTP/1.1\r\nAccept-Encoding: {enc}\r\n\r\n".encode()])
            assert b == data and b"Vary: Accept-Encoding" in h and b"text/css" in h
            assert (b"Content-Encoding: gzip" in h) == (data==compressed)
        import zlib
        for enc,decode in [("gzip",gzip.decompress),("deflate",zlib.decompress)]:
            h,b=exchange([f"GET /note.txt HTTP/1.1\r\nAccept-Encoding: {enc}\r\n\r\n".encode()])
            assert f"Content-Encoding: {enc}".encode() in h and decode(b)==dynamic
            assert f"Content-Length: {len(b)}".encode() in h
        for target,status,expected in [(b"GET /data.bin?v=1",200,payload),
                                       (b"HEAD /data.bin",200,b""),
                                       (b"GET /absent",404,b"lost"),
                                       (b"GET /sub/file",404,b"lost")]:
            h,b = exchange([target+b" HTTP/1.1\r\nHost: localhost\r\n\r\n"])
            if status == 200:
                assert f"Content-Length: {len(payload)}".encode() in h
            assert int(h.split()[1]) == status and b == expected, (target,h,len(b))
        for spec, status, expected, field in [
            ("1-4",206,payload[1:5],"1-4/65792"),
            ("0-20000",206,payload[:20001],"0-20000/65792"),
            ("65790-",206,payload[-2:],"65790-65791/65792"),
            ("-9",206,payload[-9:],"65783-65791/65792"),
            ("65790-99999",206,payload[-2:],"65790-65791/65792"),
            ("65792-",416,b"","*/65792"),
            ("-0",416,b"","*/65792"),
            ("7-2",416,b"","*/65792"),
            ("0-2,4-5",206,payload[:3],"0-2/65792")]:
            h,b=exchange([f"GET /data.bin HTTP/1.1\r\nHost: localhost\r\nrAnGe: bytes={spec}\r\n\r\n".encode()])
            assert int(h.split()[1]) == status and b == expected, (spec,h,len(b))
            if field:
                assert f"Content-Range: bytes {field}".encode() in h
        h,b=exchange([b"GET /data.bin HTTP/1.1\r\nRange: bytes=1-2\r\nIf-Range: old\r\n\r\n"])
        assert b == payload
        h,b=exchange([b"HEAD /data.bin HTTP/1.1\r\nRange: bytes=1-3\r\n\r\n"])
        assert b"200 OK" in h and not b and b"Content-Length: 65792" in h
        for endpoint in ("livez","readyz"):
            for method in ("GET","HEAD"):
                h,b=exchange([f"{method} /{endpoint} HTTP/1.1\r\nHost: localhost\r\n\r\n".encode()])
                assert b"200 OK" in h and b == (b"OK" if method == "GET" else b"")
        for path,code,expected in [("docs/",200,b"docs"),("docs/site.css",200,b"css"),
                                   ("docs",308,b""),("docs/../data.bin",404,b"lost"),
                                   ("alias/site.css",404,b"lost"),("docs//",400,b"")]:
            resp,body=exchange([f"GET /{path} HTTP/1.1\r\nHost: localhost\r\n\r\n".encode()])
            assert int(resp.split()[1]) == code and body == expected, (path,resp,body)
            if code == 308:
                assert b"Location: /docs/" in resp
        from concurrent.futures import ThreadPoolExecutor
        with socket.create_connection(("127.0.0.1",18329),timeout=3) as slow:
            slow.sendall(b"GET / HTTP/1.1\r\n")
            def parallel(i):
                req = f"GET /data.bin HTTP/1.1\r\nRange: bytes={i}-{i+17500}\r\n\r\n"
                resp,body=exchange([req.encode()])
                assert b"206 Partial Content" in resp and body == payload[i:i+17501]
            with ThreadPoolExecutor(max_workers=6) as pool:
                list(pool.map(parallel,range(48)))
        print("HTTP smoke tests passed")
    finally:
        p.terminate()
        p.wait(timeout=5)
    settings = {**os.environ,"SERVER_ROOT":root,"SERVER_PORT":"18330",
                "SERVER_FALLBACK_PAGE":"index.html","SERVER_ERROR_PAGE_404":"404.html",
                "SERVER_HEALTH":"true","SERVER_METRICS":"true","SERVER_CORS_ALLOW_ORIGINS":"*","SERVER_SECURITY_HEADERS":"true"}
    p = subprocess.Popen([*sys.argv[1:-1],str(Path(sys.argv[-1]).resolve())],env=settings)
    try:
        for target,dest,status,expected in [
                ("route","",200,b"home"),("file.js","",404,b"lost"),
                ("route","script",404,b"lost"),("route","empty",404,b"lost"),
                ("user.name","document",200,b"home"),("readyz","",200,b"OK")]:
            extra = f"Sec-Fetch-Dest: {dest}\r\n" if dest else ""
            req=f"GET /{target} HTTP/1.1\r\nHost: localhost\r\n{extra}\r\n"
            for _ in range(100):
                assert p.poll() is None
                try:
                    h,b=exchange([req.encode()],18330)
                    break
                except ConnectionRefusedError:
                    time.sleep(.05)
            else:
                raise RuntimeError("fallback startup timeout")
            assert int(h.split()[1])==status and b==expected,(target,h,b)
            assert b"X-Content-Type-Options: nosniff" in h and b"Access-Control-Allow-Origin: *" in h
        h,b=exchange([b"OPTIONS / HTTP/1.1\r\nOrigin: https://example.org\r\n\r\n"],18330)
        assert b"204 No Content" in h and not b
        h,b=exchange([b"GET /metrics HTTP/1.1\r\nHost: localhost\r\n\r\n"],18330)
        assert b"sws_assembly_connections_total" in b and int(b.split()[-1])>=8
    finally:
        p.terminate()
        p.wait(timeout=5)
    p = subprocess.Popen([*sys.argv[1:-1],str(Path(sys.argv[-1]).resolve()),
                          "--port","18331","--maintenance-mode","--health"],cwd=root)
    try:
        for _ in range(100):
            assert p.poll() is None
            try:
                h,b=exchange([b"GET / HTTP/1.1\r\nHost: localhost\r\n\r\n"],18331)
                break
            except ConnectionRefusedError:
                time.sleep(.05)
        else:
            raise RuntimeError("maintenance startup timeout")
        assert b"503 Maintenance" in h
        h,b=exchange([b"GET /livez HTTP/1.1\r\nHost: localhost\r\n\r\n"],18331)
        assert b"200 OK" in h and b == b"OK"
    finally:
        p.terminate()
        p.wait(timeout=5)
    conf=Path(root,"settings.toml")
    conf.write_text("""[general]
port = 18332 # override CLI
health = true
root = "."
[advanced]
[[advanced.rewrites]]
source = "/app"
destination = "/docs/site.css"
[[advanced.redirects]]
source = "/old"
destination = "/docs/"
kind = 308
""",encoding="ascii")
    p=subprocess.Popen([*sys.argv[1:-1],str(Path(sys.argv[-1]).resolve()),
                        "-w",str(conf),"--port","18333"],cwd=root)
    try:
        for _ in range(100):
            assert p.poll() is None
            try:
                h,b=exchange([b"GET /livez HTTP/1.1\r\nHost: localhost\r\n\r\n"],18332)
                break
            except ConnectionRefusedError:
                time.sleep(.05)
        else:
            raise RuntimeError("config startup timeout")
        assert b == b"OK"
        for _ in range(8):
            h,b=exchange([b"GET /app HTTP/1.1\r\nHost: localhost\r\n\r\n"],18332)
            assert b == b"css" and b"text/css" in h,(h,b)
            h,b=exchange([b"GET /old HTTP/1.1\r\nHost: localhost\r\n\r\n"],18332)
            assert b"308 " in h and b"Location: /docs/" in h,(h,b)
    finally:
        p.terminate()
        p.wait(timeout=5)
    Path(root,"docs/start.html").write_bytes(b"custom")
    Path(root,".visible").write_bytes(b"hidden")
    p=subprocess.Popen([*sys.argv[1:-1],str(Path(sys.argv[-1]).resolve()),
        "--port=18335","--host","127.0.0.1","--index-files","start.html",
        "--include-hidden","--compression=false","--compression-static=false",
        "--etag=false","--cache-control-headers=false","--redirect-trailing-slash=false",
        "--max-header-size","256","--idle-timeout","2"],cwd=root)
    try:
        for _ in range(100):
            assert p.poll() is None
            try:
                h,b=exchange([b"GET /docs HTTP/1.1\r\nHost: localhost\r\n\r\n"],18335)
                break
            except ConnectionRefusedError:
                time.sleep(.05)
        else:
            raise RuntimeError("settings startup timeout")
        assert b == b"custom" and b"ETag:" not in h and b"Cache-Control:" not in h,(h,b)
        for name,text in [("app.css",b"body{}"),("note.txt",dynamic),(".visible",b"hidden")]:
            h,b=exchange([f"GET /{name} HTTP/1.1\r\nAccept-Encoding: gzip\r\n\r\n".encode()],18335)
            assert b == text and b"Content-Encoding:" not in h
        h,b=exchange([b"GET / HTTP/1.1\r\nX-Test: "+b"x"*232],18335)
        assert b"431 Request Header" in h
    finally:
        p.terminate()
        p.wait(timeout=5)
