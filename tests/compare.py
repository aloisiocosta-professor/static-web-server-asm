"""Compare local Windows binaries downloaded from the upstream releases."""
import http.client, subprocess, tempfile, time
from pathlib import Path

with tempfile.TemporaryDirectory() as root:
    Path(root,"index.html").write_bytes(b"home")
    Path(root,"data.bin").write_bytes(b"0123456789")
    for exe in [*Path("dist").glob("v*/**/static-web-server.exe"),Path("sws.exe")]:
        upstream = exe.name != "sws.exe"
        port = 18139 if upstream else 18089
        args = ["--host","127.0.0.1","--port",str(port),"--root",root] if upstream else []
        if "beta" in str(exe) or not upstream:
            args += ["--health"]
        print(exe)
        p = subprocess.Popen([str(exe.resolve()),*args],cwd=root,stderr=subprocess.DEVNULL)
        try:
            for path,method,value in [("/", "GET",None),("/livez","GET",None),("/readyz","HEAD",None),("/data.bin","HEAD","1-3"), *(("/data.bin","GET",v) for v in ["1-3","-3","6-","12-","4-2","1-2,4-5"])]:
                for _ in range(50):
                    assert p.poll() is None
                    c = http.client.HTTPConnection("127.0.0.1",port,timeout=3)
                    try:
                        c.request(method,path,headers={"Range":"bytes="+value} if value else {})
                        break
                    except ConnectionRefusedError:
                        time.sleep(.03)
                r = c.getresponse()
                print(method,path,value,r.status,r.getheader("Content-Range"),r.getheader("Content-Length"),r.read()[:14])
                c.close()
        finally:
            p.terminate()
            p.wait()
