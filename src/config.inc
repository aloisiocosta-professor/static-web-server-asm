.data
.balign 8
argptr: .quad 0
argvalue: .quad 0
destination: .quad 0
fallbackarg: .quad 0
errorarg: .quad 0
rootarg: .quad 0
portarg: .quad 0
healtharg: .quad 0
healthon: .quad 0
optfallback: .asciz "--page-fallback"
opterror: .asciz "--page404"
envfallback: .asciz "SERVER_FALLBACK_PAGE"
enverror: .asciz "SERVER_ERROR_PAGE_404"
optroot: .asciz "--root"
optport: .asciz "--port"
opthealth: .asciz "--health"
opthelp: .asciz "--help"
shortroot: .asciz "-d"
shortport: .asciz "-p"
shorthelp: .asciz "-h"
envroot: .asciz "SERVER_ROOT"
envport: .asciz "SERVER_PORT"
envhealth: .asciz "SERVER_HEALTH"
trueval: .asciz "true"
falseval: .asciz "false"
livepath: .asciz "livez"
readypath: .asciz "readyz"
probeget: .asciz "HTTP/1.1 200 OK\r\nConnection: close\r\nContent-Type: text/plain; charset=utf-8\r\nContent-Length: 2\r\n\r\nOK"
probehead: .asciz "HTTP/1.1 200 OK\r\nConnection: close\r\nContent-Type: text/plain; charset=utf-8\r\n\r\n"
unavailable: .asciz "HTTP/1.1 503 Service Unavailable\r\nConnection: close\r\nContent-Length: 0\r\n\r\n"
usage: .asciz "sws [-d|--root DIR] [-p|--port 1..65535] [--health] [--page404 FILE] [--page-fallback FILE]\nEnvironment: SERVER_ROOT, SERVER_PORT, SERVER_HEALTH=true|false\nDefault: 127.0.0.1:18089, current directory"
.text
/* argv is null terminated on all five ABIs. Read environment first. */
 MOVE(R,B)
 S(argptr)
 P(A,envfallback)
 CALL(getenv)
 S(fallbackarg)
 P(A,enverror)
 CALL(getenv)
 S(errorarg)
 P(A,envroot)
 CALL(getenv)
 S(rootarg)
 P(A,envport)
 CALL(getenv)
 S(portarg)
 P(A,envhealth)
 CALL(getenv)
 S(healtharg)
#define NEXTARG L(R,argptr) ; I(B,8) ; ADD(R,B) ; S(argptr) ; LOADPTR
#define OPTION(key,dest) L(A,argvalue) ; P(B,key) ; CALL(strcmp) ; EQ(0,dest)
nextarg:
 NEXTARG
 Z(configure)
 S(argvalue)
 OPTION(optfallback,setfallback)
 OPTION(opterror,seterror)
 OPTION(optroot,setroot)
 OPTION(shortroot,setroot)
 OPTION(optport,setport)
 OPTION(shortport,setport)
 OPTION(opthealth,sethealth)
 OPTION(opthelp,helptext)
 OPTION(shorthelp,helptext)
 J(invalidargs)
sethealth:
 P(R,trueval)
 S(healtharg)
 J(nextarg)
setfallback:
 P(R,fallbackarg)
 J(valuearg)
seterror:
 P(R,errorarg)
 J(valuearg)
setroot:
 P(R,rootarg)
 J(valuearg)
setport:
 P(R,portarg)
valuearg:
 S(destination)
 NEXTARG
 Z(invalidargs)
 L(B,destination)
 STOREPTR(B)
 J(nextarg)
configure:
 L(R,healtharg)
 Z(rootconfig)
 L(A,healtharg)
 P(B,falseval)
 CALL(strcmp)
 EQ(0,rootconfig)
 L(A,healtharg)
 P(B,trueval)
 CALL(strcmp)
 EQ(0,enablehealth)
 J(invalidargs)
enablehealth:
 I(R,1)
 S(healthon)
rootconfig:
 L(R,rootarg)
 Z(portconfig)
 L(A,rootarg)
#ifdef _WIN32
 CALL(_chdir)
#else
 CALL(chdir)
#endif
 EQ(0,portconfig)
 J(invalidargs)
portconfig:
 L(R,portarg)
 Z(configured)
 L(A,portarg)
 P(B,digits)
 CALL(strspn)
 Z(invalidargs)
 L(B,portarg)
 ADD(R,B)
 BYTEAT(R)
 Z(portnumber)
 J(invalidargs)
portnumber:
 L(A,portarg)
 I(B,0)
 I(C,10)
 CALL(strtoull)
 Z(invalidargs)
 I(B,65536)
 LT(R,B,validport)
 J(invalidargs)
validport:
 MOVE(A,R)
 CALL(htons)
 PORTSTORE
 J(configured)
invalidargs:
 P(A,usage)
 CALL(puts)
 J(fail)
helptext:
 P(A,usage)
 CALL(puts)
 I(A,0)
 CALL(exit)
configured:
