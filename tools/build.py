"""Build the pinned, unmodified Mbed TLS release, then link the Assembly server."""
import hashlib, os, platform, re, subprocess, sys
from pathlib import Path

version="mbedtls-3.6.8"
sha="bc54b818e87f49c0b3281dd85d24adaede0e63b4e822e3fbd49c005a38b9595b"
windows = os.name=="nt"
cc = os.getenv("CC") or ("clang" if windows else "gcc")
out = sys.argv[1]
folder = Path("dist")
folder.mkdir(exist_ok=True)
archive = folder / (version+".tar.bz2")
url = f"https://github.com/Mbed-TLS/mbedtls/releases/download/{version}/{archive.name}"
src = folder/version
build = folder/("tls-"+cc.split("/")[-1].replace(".exe",""))
run = lambda *args: subprocess.run(args,check=True)
if not archive.exists():
    run("curl.exe" if windows else "curl","-fsSL","--retry","3",url,"-o",str(archive))
if hashlib.sha256(archive.read_bytes()).hexdigest()!=sha:
    raise RuntimeError("Unexpected Mbed TLS archive digest")
if not src.exists():
    run("tar","-xf",str(archive),"-C",str(folder))
opts = ["-DENABLE_TESTING=OFF","-DENABLE_PROGRAMS=OFF","-DMBEDTLS_FATAL_WARNINGS=OFF",
        "-DCMAKE_BUILD_TYPE=Release"]
if windows:
    opts.extend(["-A","ARM64" if platform.machine().upper() in ("ARM64","AARCH64") else "x64",
                 "-DMSVC_STATIC_RUNTIME=ON"])
else:
    opts.extend(["-DCMAKE_SYSTEM_NAME=Linux","-DCMAKE_C_COMPILER="+cc])
run("cmake","-S",str(src),"-B",str(build),*opts)
run("cmake","--build",str(build),"--config","Release","--parallel","4")
# Compile-time ABI checks only. No C application code is linked.
checks = '#include "mbedtls/ssl.h"\n#include "mbedtls/entropy.h"\n#include "mbedtls/ctr_drbg.h"\n'
for kind in ["ssl_config","ssl_context","entropy_context","ctr_drbg_context","x509_crt","pk_context"]:
    checks+=f'_Static_assert(sizeof(mbedtls_{kind})<=65536, "TLS storage too small");\n'
subprocess.run([cc,"-x","c","-std=c11","-fsyntax-only","-I"+str(src/"include"),"-"],input=checks.encode(),check=True)
names=["mbedtls","mbedx509","mbedcrypto","everest","p256m"]
libs=[str(next(build.rglob(n+".lib" if windows else "lib"+n+".a"))) for n in names]
codec="libdeflate-1.27"
codecfile=folder/(codec+".tar.gz")
if not codecfile.exists():
    run("curl.exe" if windows else "curl","-fsSL","--retry","3",
        f"https://github.com/ebiggers/libdeflate/releases/download/v1.27/{codecfile.name}",
        "-o",str(codecfile))
if hashlib.sha256(codecfile.read_bytes()).hexdigest()!="fd87458fadf2cbac51d66762c81f41ed7c7a2bb42047f3c4e6cb74675bae9c72":
    raise ValueError("Unexpected libdeflate digest")
if not (folder/codec).exists():
    run("tar","-xf",str(codecfile),"-C",str(folder))
defbuild=folder/("codec-"+build.name)
run("cmake","-S",str(folder/codec),"-B",str(defbuild),*opts,
    "-DLIBDEFLATE_BUILD_SHARED_LIB=OFF","-DLIBDEFLATE_BUILD_GZIP=OFF",
    "-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded")
run("cmake","--build",str(defbuild),"--config","Release","--parallel","4")
libs.append(str(next(defbuild.rglob("deflatestatic.lib" if windows else "libdeflate.a"))))
flags=["-lws2_32","-lbcrypt","-llegacy_stdio_definitions"] if windows else ["-pthread","-static"]
release=os.getenv("SWS_VERSION") or "dev"
if release != "dev" and not re.fullmatch(r"v(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)",release):
    raise ValueError("Invalid release version")
run(cc,f'-DSWS_VERSION="{release}"',"-DWITH_COMPRESSION","-DWITH_TLS","src/server.S","-o",out,*libs,*flags)
