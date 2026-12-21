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
.balign 8
dynamicarg: .quad 0
dynamicon: .quad 1
optdynamic: .asciz "--compression"
envdynamic: .asciz "SERVER_COMPRESSION"
.balign 8
sidecararg: .quad 0
sidecaron: .quad 1
optsidecar: .asciz "--compression-static"
envsidecar: .asciz "SERVER_COMPRESSION_STATIC"
.balign 8
cachearg: .quad 0
cacheon: .quad 1
optcache: .asciz "--cache-control-headers"
envcache: .asciz "SERVER_CACHE_CONTROL_HEADERS"
.balign 8
tagsarg: .quad 0
tagson: .quad 1
opttags: .asciz "--etag"
envtags: .asciz "SERVER_ETAG"
.balign 8
slashedarg: .quad 0
slashedon: .quad 1
optslashed: .asciz "--redirect-trailing-slash"
envslashed: .asciz "SERVER_REDIRECT_TRAILING_SLASH"
.balign 8
hiddenarg: .quad 0
hiddenon: .quad 0
opthidden: .asciz "--include-hidden"
envhidden: .asciz "SERVER_INCLUDE_HIDDEN"
.balign 8
hostarg: .quad 0
hoston: .quad 0
opthost: .asciz "--host"
envhost: .asciz "SERVER_HOST"
.balign 8
limitarg: .quad 0
limiton: .quad 0
optlimit: .asciz "--max-header-size"
envlimit: .asciz "SERVER_MAX_HEADER_SIZE"
.balign 8
idlearg: .quad 0
idleon: .quad 0
optidle: .asciz "--idle-timeout"
envidle: .asciz "SERVER_IDLE_TIMEOUT"
.balign 8
statusarg: .quad 0
statuson: .quad 0
optstatus: .asciz "--maintenance-mode-status"
envstatus: .asciz "SERVER_MAINTENANCE_MODE_STATUS"
.balign 8
indexarg: .quad 0
indexon: .quad 0
optindex: .asciz "--index-files"
envindex: .asciz "SERVER_INDEX_FILES"
optver: .asciz "--version"
optv: .asciz "-V"
opta: .asciz "-a"
#ifndef SWS_VERSION
#define SWS_VERSION "dev"
#endif
versionline: .ascii "static-web-server-asm "
.asciz SWS_VERSION
.balign 8
inlinearg: .quad 0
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
usage: .asciz "sws [--help] [--version] [--host IPv4] [--index-files FILE] [--max-header-size N] [--idle-timeout SEC]\n    [--maintenance-mode-status CODE] [--compression] [--compression-static] [--cache-control-headers] [--etag]\n    [--redirect-trailing-slash] [--include-hidden] [--tls --tls-cert CERT --tls-key KEY] [-w|--config-file FILE] [-d|--root DIR] [-p|--port 1..65535] [--health]\n    [--metrics] [--maintenance-mode] [--security-headers] [--cors-allow-origins *] [--page404 FILE] [--page-fallback FILE]\nEnvironment: SERVER_ROOT, SERVER_PORT, SERVER_HEALTH=true|false\nDefault: 127.0.0.1:18089, current directory"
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
 P(A,envdynamic)
 CALL(getenv)
 S(dynamicarg)
 P(A,envsidecar)
 CALL(getenv)
 S(sidecararg)
 P(A,envcache)
 CALL(getenv)
 S(cachearg)
 P(A,envtags)
 CALL(getenv)
 S(tagsarg)
 P(A,envslashed)
 CALL(getenv)
 S(slashedarg)
 P(A,envhidden)
 CALL(getenv)
 S(hiddenarg)
 P(A,envhost)
 CALL(getenv)
 S(hostarg)
 P(A,envlimit)
 CALL(getenv)
 S(limitarg)
 P(A,envidle)
 CALL(getenv)
 S(idlearg)
 P(A,envstatus)
 CALL(getenv)
 S(statusarg)
 P(A,envindex)
 CALL(getenv)
 S(indexarg)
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
 I(R,0)
 S(inlinearg)
 L(A,argvalue)
 I(B,61)
 CALL(strchr)
 Z(matchopt)
 ZERO(R)
 I(B,1)
 ADD(R,B)
 S(inlinearg)
matchopt:
 OPTION(opta,sethost)
 OPTION(optver,printversion)
 OPTION(optv,printversion)
 OPTION(optdynamic,setdynamic)
 OPTION(optsidecar,setsidecar)
 OPTION(optcache,setcache)
 OPTION(opttags,settags)
 OPTION(optslashed,setslashed)
 OPTION(opthidden,sethidden)
 OPTION(opthost,sethost)
 OPTION(optlimit,setlimit)
 OPTION(optidle,setidle)
 OPTION(optstatus,setstatus)
 OPTION(optindex,setindex)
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
setdynamic:
 P(R,dynamicarg)
 J(boolarg)
setsidecar:
 P(R,sidecararg)
 J(boolarg)
setcache:
 P(R,cachearg)
 J(boolarg)
settags:
 P(R,tagsarg)
 J(boolarg)
setslashed:
 P(R,slashedarg)
 J(boolarg)
sethidden:
 P(R,hiddenarg)
 J(boolarg)
sethost:
 P(R,hostarg)
 J(valuearg)
setlimit:
 P(R,limitarg)
 J(valuearg)
setidle:
 P(R,idlearg)
 J(valuearg)
setstatus:
 P(R,statusarg)
 J(valuearg)
setindex:
 P(R,indexarg)
 J(valuearg)
printversion:
 P(A,versionline)
 CALL(puts)
 I(A,0)
 CALL(exit)
boolarg:
 S(destination)
 L(R,inlinearg)
 Z(implicittrue)
 J(storevalue)
implicittrue:
 P(R,trueval)
 J(storevalue)
sethealth:
 P(R,healtharg)
 J(boolarg)
setmetrics:
 P(R,metricsarg)
 J(boolarg)
setmaintenance:
 P(R,maintenancearg)
 J(boolarg)
setprotect:
 P(R,protectarg)
 J(boolarg)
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
 P(R,tlsarg)
 J(boolarg)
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
 L(R,inlinearg)
 Z(separatevalue)
 J(storevalue)
separatevalue:
 NEXTARG
 Z(invalidargs)
storevalue:
 L(B,destination)
 STOREPTR(B)
 J(nextarg)
configure:
#include "toml.inc"
#define CHECKFLAG(n) L(R,n##arg) ; Z(n##valid) ; L(A,n##arg) ; P(B,trueval) ; CALL(strcmp) ; EQ(0,n##yes) ; L(A,n##arg) ; P(B,falseval) ; CALL(strcmp) ; EQ(0,n##no) ; J(invalidargs) ; n##yes: ; I(R,1) ; S(n##on) ; J(n##valid) ; n##no: ; I(R,0) ; S(n##on) ; n##valid:
 CHECKFLAG(dynamic)
 CHECKFLAG(sidecar)
 CHECKFLAG(cache)
 CHECKFLAG(tags)
 CHECKFLAG(slashed)
 CHECKFLAG(hidden)
#include "limits.inc"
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
