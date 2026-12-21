"""Differential contract against the beta. Run from the repository root."""
import gzip
import hashlib
import http.client
import os
from pathlib import Path
import subprocess
import re
import sys
import tarfile
import tempfile
import time
import zipfile

version = "v3.0.0-beta.6"
archives = {
    "linux": ("x86_64-unknown-linux-musl.tar.gz",
              "fc09e464d843fab6e6cfa88658f13a8194d58edc2bcb8e2a9d41a387ca617035"),
    "windows": ("x86_64-pc-windows-msvc.zip",
                "99062f01eed0832c002c381744f7972aa89821524c9abfa6b4cb358bf7cf1fa2"),
    "windows-arm": ("aarch64-pc-windows-msvc.zip",
                    "5c09ae73cc0a8df9cce661f8546fcb15136afb4b903af077e47053e9258bc03b"),
}

def baseline(folder):
    windows = os.name == "nt"
    key = ("windows-arm" if os.getenv("RUNNER_ARCH") == "ARM64"
           else "windows") if windows else "linux"
    suffix, digest = archives[key]
    name = f"static-web-server-{version}-{suffix}"
    archive = Path("dist") / name
    archive.parent.mkdir(exist_ok=True)
    if not archive.is_file():
        url = "https://github.com/static-web-server/static-web-server/releases/download/"
        subprocess.run(["curl.exe" if windows else "curl", "-fsSL", "--retry", "3",
                        f"{url}{version}/{name}", "-o", str(archive)], check=True)
    if hashlib.sha256(archive.read_bytes()).hexdigest() != digest:
        raise ValueError("Unexpected reference binary archive")
    exe = folder / ("static-web-server.exe" if windows else "static-web-server")
    if windows:
        with zipfile.ZipFile(archive) as z:
            exe.write_bytes(z.read(next(n for n in z.namelist() if Path(n).name == exe.name)))
    else:
        with tarfile.open(archive) as t:
            member = next(m for m in t if m.isfile() and Path(m.name).name == exe.name)
            exe.write_bytes(t.extractfile(member).read())
        exe.chmod(0o700)
    return exe

def sample(command, root, port):
    proc = subprocess.Popen([*command, "-d",str(root),"-p",str(port),"--health"],
                            cwd=root,stderr=subprocess.DEVNULL)
    rows = {}
    def request(label, path, headers=None, method="GET"):
        for _ in range(100):
            if proc.poll() is not None:
                raise RuntimeError(f"Server failed at {label}")
            conn = http.client.HTTPConnection("127.0.0.1",port,timeout=8)
            try:
                conn.request(method,path,headers=headers or {})
                break
            except ConnectionRefusedError:
                time.sleep(.05)
        else:
            raise RuntimeError("No listener")
        resp = conn.getresponse()
        body = resp.read()
        fields = dict((k.lower(),v) for k,v in resp.getheaders())
        conn.close()
        rows[label] = (resp.status, fields.get("content-range"), fields.get("content-length"),
                       fields.get("content-encoding"), body)
        return fields

    try:
        request("index","/")
        request("live","/livez")
        request("ready","/readyz",method="HEAD")
        request("directory","/docs/")
        request("query","/data.bin?v=2")
        request("HEAD range","/data.bin",{"Range":"bytes=2-4"},"HEAD")
        for interval in ["1-3","-3","6-","12-","4-2","1-2,4-5","0-50","0-9","0-","-10","-11","-0","x-y","3-80"]:
            request(interval,"/data.bin",{"Range":"bytes="+interval})
        fields = request("validators","/data.bin")
        request("etag","/data.bin",{"If-None-Match":fields["etag"]})
        request("revalidation","/data.bin",{"If-Modified-Since":fields["last-modified"]})
        request("precompressed","/app.css",{"Accept-Encoding":"gzip"})
        return rows
    finally:
        proc.terminate()
        proc.wait(timeout=8)

with tempfile.TemporaryDirectory() as folder:
    root = Path(folder) / "public"
    root.mkdir()
    (root/"index.html").write_bytes(b"home")
    (root/"docs").mkdir()
    (root/"docs/index.html").write_bytes(b"docs")
    (root/"data.bin").write_bytes(b"0123456789")
    (root/"app.css").write_bytes(b"body{}"*256)
    (root/"app.css.gz").write_bytes(gzip.compress((root/"app.css").read_bytes()))
    upstream=str(baseline(Path(folder)))
    candidate=[*sys.argv[1:-1],str(Path(sys.argv[-1]).resolve())]
    def options(command):
        output=subprocess.check_output([*command,"--help"],encoding="utf-8",errors="replace")
        pattern = r"(?m)^\s+(?:-\w, )?(--[a-z][a-z0-9-]*)" if command==[upstream] else r"--[a-z][a-z0-9-]*"
        return set(re.findall(pattern,output))
    names=options([upstream])
    exposed=options(candidate)
    absent=sorted(names-exposed)
    report=(f"### CLI - {version}\n\n{len(names & exposed)} / {len(names)} long option names in common. "
            "Name overlap does not establish behavioral parity.\n\nMissing options: "
            +", ".join(absent))
    print(report)
    if os.getenv("GITHUB_STEP_SUMMARY"):
        with open(os.environ["GITHUB_STEP_SUMMARY"],"a",encoding="utf-8") as stream:
            print(report,file=stream)
    reference = sample([upstream,"-a","127.0.0.1"],root,18445)
    actual = sample([*sys.argv[1:-1],str(Path(sys.argv[-1]).resolve())],root,18446)
    errors = [name for name in reference if reference[name] != actual[name]]
    for name in errors:
        print(name,repr(reference[name])[:120],repr(actual[name])[:120])
    print(f"{len(reference)-len(errors)}/{len(reference)} differential checks passed vs {version}")
    if errors:
        sys.exit(1)
