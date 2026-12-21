"""Local TLS integration test with a disposable certificate and hostname verification."""
import http.client
import os
from pathlib import Path
import shutil
import ssl
import subprocess
import sys
import tempfile
import time

with tempfile.TemporaryDirectory() as temp:
    folder = Path(temp)
    root = folder / "public"
    root.mkdir()
    (root / "index.html").write_bytes(b"hello https")
    key, cert = folder / "key.pem", folder / "cert.pem"
    openssl = shutil.which("openssl") or "C:/Program Files/Git/usr/bin/openssl.exe"
    subprocess.run([openssl, "req", "-x509", "-newkey", "rsa:2048", "-nodes",
                    "-keyout", str(key), "-out", str(cert), "-days", "1",
                    "-subj", "/CN=localhost", "-addext", "subjectAltName=IP:127.0.0.1"],
                   check=True, stderr=subprocess.PIPE)
    ctx = ssl.create_default_context(cafile=str(cert))
    server = subprocess.Popen([*sys.argv[1:-1], str(Path(sys.argv[-1]).resolve()),
                               "-d", str(root), "-p", "18334", "--tls",
                               "--tls-cert", str(cert), "--tls-key", str(key)])
    try:
        for low,high in [(0,4),(6,10)]:
            for _ in range(100):
                assert server.poll() is None, "TLS process stopped"
                c = http.client.HTTPSConnection("127.0.0.1",18334,context=ctx,timeout=10)
                try:
                    c.request("GET","/",headers={"Range":f"bytes={low}-{high}"})
                    break
                except ConnectionRefusedError:
                    time.sleep(.1)
            else:
                raise RuntimeError("TLS startup timeout")
            r = c.getresponse()
            assert r.status==206 and r.read()==b"hello https"[low:high+1]
            c.close()
        print("TLS certificate, hostname, reconnect and range checks passed")
    finally:
        server.terminate()
        server.wait(timeout=5)
