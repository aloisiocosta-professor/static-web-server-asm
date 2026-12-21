.data
.balign 8
tlson: .quad 0
tlsarg: .quad 0
certarg: .quad 0
keyarg: .quad 0
configarg: .quad 0
argptr: .quad 0
argvalue: .quad 0
destination: .quad 0
fallbackarg: .quad 0
errorarg: .quad 0
rootarg: .quad 0
portarg: .quad 0
healtharg: .quad 0
healthon: .quad 0
.balign 8
metricsarg: .quad 0
metricson: .quad 0
optmetrics: .asciz "--metrics"
envmetrics: .asciz "SERVER_METRICS"
.balign 8
maintenancearg: .quad 0
maintenanceon: .quad 0
optmaintenance: .asciz "--maintenance-mode"
envmaintenance: .asciz "SERVER_MAINTENANCE_MODE"
.balign 8
protectarg: .quad 0
protecton: .quad 0
optprotect: .asciz "--security-headers"
envprotect: .asciz "SERVER_SECURITY_HEADERS"
.balign 8
corsarg: .quad 0
corson: .quad 0
optcors: .asciz "--cors-allow-origins"
envcors: .asciz "SERVER_CORS_ALLOW_ORIGINS"
optfallback: .asciz "--page-fallback"
opterror: .asciz "--page404"
envfallback: .asciz "SERVER_FALLBACK_PAGE"
enverror: .asciz "SERVER_ERROR_PAGE_404"
opttls: .asciz "--tls"
shorttls: .asciz "-t"
optcert: .asciz "--tls-cert"
optkey: .asciz "--tls-key"
envtls: .asciz "SERVER_TLS"
envcert: .asciz "SERVER_TLS_CERT"
envkey: .asciz "SERVER_TLS_KEY"
optconfig: .asciz "--config-file"
shortconfig: .asciz "-w"
envconfig: .asciz "SERVER_CONFIG_FILE"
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
usage: .asciz "sws [--tls --tls-cert CERT --tls-key KEY] [-w|--config-file FILE] [-d|--root DIR] [-p|--port 1..65535] [--health]\n    [--metrics] [--maintenance-mode] [--security-headers] [--cors-allow-origins *] [--page404 FILE] [--page-fallback FILE]\nEnvironment: SERVER_ROOT, SERVER_PORT, SERVER_HEALTH=true|false\nDefault: 127.0.0.1:18089, current directory"
.text
/* argv is null terminated on all five ABIs. Read environment first. */
 MOVE(R,B)
 S(argptr)
 P(A,envtls)
 CALL(getenv)
 S(tlsarg)
 P(A,envcert)
 CALL(getenv)
 S(certarg)
 P(A,envkey)
 CALL(getenv)
 S(keyarg)
 P(A,envconfig)
 CALL(getenv)
 S(configarg)
 P(A,envmetrics)
 CALL(getenv)
 S(metricsarg)
 P(A,envmaintenance)
 CALL(getenv)
 S(maintenancearg)
 P(A,envprotect)
 CALL(getenv)
 S(protectarg)
 P(A,envcors)
 CALL(getenv)
 S(corsarg)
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
 OPTION(optmetrics,setmetrics)
 OPTION(optmaintenance,setmaintenance)
 OPTION(optprotect,setprotect)
 OPTION(optcors,setcors)
 OPTION(optfallback,setfallback)
 OPTION(opterror,seterror)
 OPTION(opttls,settls)
 OPTION(shorttls,settls)
 OPTION(optcert,setcert)
 OPTION(optkey,setkey)
 OPTION(optconfig,setconfig)
 OPTION(shortconfig,setconfig)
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
setmetrics:
 P(R,trueval)
 S(metricsarg)
 J(nextarg)
setmaintenance:
 P(R,trueval)
 S(maintenancearg)
 J(nextarg)
setprotect:
 P(R,trueval)
 S(protectarg)
 J(nextarg)
setcors:
 P(R,corsarg)
 J(valuearg)
setfallback:
 P(R,fallbackarg)
 J(valuearg)
seterror:
 P(R,errorarg)
 J(valuearg)
settls:
 P(R,trueval)
 S(tlsarg)
 J(nextarg)
setcert:
 P(R,certarg)
 J(valuearg)
setkey:
 P(R,keyarg)
 J(valuearg)
setconfig:
 P(R,configarg)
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
#include "toml.inc"
 L(R,metricsarg)
 Z(metricsvalid)
 L(A,metricsarg)
 P(B,falseval)
 CALL(strcmp)
 EQ(0,metricsvalid)
 L(A,metricsarg)
 P(B,trueval)
 CALL(strcmp)
 EQ(0,enablemetrics)
 J(invalidargs)
enablemetrics:
 I(R,1)
 S(metricson)
metricsvalid:
 L(R,maintenancearg)
 Z(maintenancevalid)
 L(A,maintenancearg)
 P(B,falseval)
 CALL(strcmp)
 EQ(0,maintenancevalid)
 L(A,maintenancearg)
 P(B,trueval)
 CALL(strcmp)
 EQ(0,enablemaintenance)
 J(invalidargs)
enablemaintenance:
 I(R,1)
 S(maintenanceon)
maintenancevalid:
 L(R,protectarg)
 Z(protectvalid)
 L(A,protectarg)
 P(B,falseval)
 CALL(strcmp)
 EQ(0,protectvalid)
 L(A,protectarg)
 P(B,trueval)
 CALL(strcmp)
 EQ(0,enableprotect)
 J(invalidargs)
enableprotect:
 I(R,1)
 S(protecton)
protectvalid:
 L(R,corsarg)
 Z(corsvalid)
 L(A,corsarg)
 P(B,wildcard)
 CALL(strcmp)
 EQ(0,corsvalid)
 J(invalidargs)
corsvalid:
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
