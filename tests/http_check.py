import socket, subprocess, sys, tempfile, time
from pathlib import Path

def exchange(parts):
    with socket.create_connection(("127.0.0.1",18089), timeout=4) as s:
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
    p = subprocess.Popen([*sys.argv[1:-1],str(Path(sys.argv[-1]).resolve())], cwd=root)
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
        assert b"Content-Length: 4" in h
        h,b = exchange([b"GET /app.css HTTP/1.1\r\nHost: localhost\r\n\r\n"])
        assert b"text/css" in h and b == b"body{}"
        for target,status,expected in [(b"GET /data.bin?v=1",200,payload),
                                       (b"HEAD /data.bin",200,b""),
                                       (b"GET /absent",404,b""),
                                       (b"GET /sub/file",400,b"")]:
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
            ("0-2,4-5",200,payload,None)]:
            h,b=exchange([f"GET /data.bin HTTP/1.1\r\nHost: localhost\r\nrAnGe: bytes={spec}\r\n\r\n".encode()])
            assert int(h.split()[1]) == status and b == expected, (spec,h,len(b))
            if field:
                assert f"Content-Range: bytes {field}".encode() in h
        h,b=exchange([b"GET /data.bin HTTP/1.1\r\nRange: bytes=1-2\r\nIf-Range: old\r\n\r\n"])
        assert b == payload
        print("HTTP smoke tests passed")
    finally:
        p.terminate()
        p.wait(timeout=5)
