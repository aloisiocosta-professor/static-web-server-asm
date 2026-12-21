/* Startup-only scalar TOML subset. Pointers into cfgtext remain valid
   for the lifetime of all workers. Unknown keys/sections fail startup. */
.data
.balign 8
cfgfile: .quad 0
cfgkey: .quad 0
cfgval: .quad 0
cfgsep: .quad 0
cfgrow: .quad 0
cfgnext: .quad 0
cfgsection: .quad 0
cfgtable: .zero 1024
cfglimit: .quad 0
cfgtext: .zero 65537
eols: .asciz "\r\n"
keybreak: .asciz " \t="
valuebreak: .asciz " \t#"
generalblock: .asciz "[general]"
advancedblock: .asciz "[advanced]"
redirblock: .asciz "[[advanced.redirects]]"
rewriteblock: .asciz "[[advanced.rewrites]]"
sourcekey: .asciz "source"
destkey: .asciz "destination"
kindkey: .asciz "kind"
status301: .asciz "301"
status302: .asciz "302"
status307: .asciz "307"
status308: .asciz "308"
.text
 P(R,cfgtable)
 S(cfgnext)
 L(R,configarg)
 Z(configfinish)
 L(A,configarg)
 P(B,mode)
 CALL(fopen)
 Z(invalidargs)
 S(cfgfile)
 MOVE(D,R)
 P(A,cfgtext)
 I(B,1)
 I(C,65536)
 CALL(fread)
 I(B,65536)
 LT(R,B,cfgread)
 J(invalidargs)
cfgread:
 L(A,cfgfile)
 CALL(ferror)
 EQ(0,cfgclose)
 J(invalidargs)
cfgclose:
 L(A,cfgfile)
 CALL(fclose)
 P(A,cfgtext)
 J(cfgline)
cfgcontinue:
 I(A,0)
cfgline:
 P(B,eols)
 CALL(strtok)
 Z(cfgverify)
 S(cfgkey)
#define TRIM(slot) L(A,slot) ; P(B,spaces) ; CALL(strspn) ; L(B,slot) ; ADD(R,B) ; S(slot)
 TRIM(cfgkey)
 BYTEAT(R)
 Z(cfgcontinue)
 EQ(35,cfgcontinue)
#define MATCH(slot,key,label) L(A,slot) ; P(B,key) ; CALL(strcmp) ; EQ(0,label)
 MATCH(cfgkey,generalblock,newgeneral)
 MATCH(cfgkey,advancedblock,newgeneral)
 MATCH(cfgkey,redirblock,newredirect)
 MATCH(cfgkey,rewriteblock,newrewrite)
 L(A,cfgkey)
 P(B,keybreak)
 CALL(strcspn)
 Z(invalidargs)
 L(B,cfgkey)
 ADD(R,B)
 S(cfgsep)
 TRIM(cfgsep)
 BYTEAT(R)
 EQ(61,cfgequal)
 J(invalidargs)
cfgequal:
 L(R,cfgsep)
 I(B,1)
 ADD(R,B)
 S(cfgval)
 L(A,cfgkey)
 P(B,keybreak)
 CALL(strcspn)
 L(B,cfgkey)
 ADD(R,B)
 ZERO(R)
 TRIM(cfgval)
 BYTEAT(R)
 Z(invalidargs)
 EQ(34,cfgquoted)
 EQ(39,cfgquoted)
 L(A,cfgval)
 P(B,valuebreak)
 CALL(strcspn)
 Z(invalidargs)
 L(B,cfgval)
 ADD(R,B)
 S(cfgsep)
 BYTEAT(R)
 Z(cfgdispatch)
 EQ(35,cfgcut)
 L(R,cfgsep)
 I(B,1)
 ADD(R,B)
 S(destination)
 J(cfgtrailing)
cfgquoted:
 MOVE(B,R)
 L(A,cfgval)
 I(C,1)
 ADD(A,C)
 MOVE(R,A)
 S(cfgval)
 CALL(strchr)
 Z(invalidargs)
 S(cfgsep)
 I(B,1)
 ADD(R,B)
 S(destination)
cfgtrailing:
 TRIM(destination)
 BYTEAT(R)
 Z(cfgcut)
 EQ(35,cfgcut)
 J(invalidargs)
cfgcut:
 L(R,cfgsep)
 ZERO(R)
cfgdispatch:
 L(R,cfgsection)
 Z(cfgscalar)
 MATCH(cfgkey,sourcekey,setsource)
 MATCH(cfgkey,destkey,setdest)
 MATCH(cfgkey,kindkey,setkind)
 J(invalidargs)
cfgscalar:
#define SCALAR(key,label) L(A,cfgkey) ; P(B,key+2) ; CALL(strcmp) ; EQ(0,label)
 SCALAR(optdynamic,cdynamic)
 SCALAR(optsidecar,csidecar)
 SCALAR(optcache,ccache)
 SCALAR(opttags,ctags)
 SCALAR(optslashed,cslashed)
 SCALAR(opthidden,chidden)
 SCALAR(opthost,chost)
 SCALAR(optlimit,climit)
 SCALAR(optidle,cidle)
 SCALAR(optstatus,cstatus)
 SCALAR(optindex,cindex)
 SCALAR(opttls,ctls)
 SCALAR(optcert,ccert)
 SCALAR(optkey,ckey)
 SCALAR(optroot,croot)
 SCALAR(optport,cport)
 SCALAR(opthealth,chealth)
 SCALAR(optmetrics,cmetrics)
 SCALAR(optmaintenance,cmaintenance)
 SCALAR(optprotect,cprotect)
 SCALAR(optcors,ccors)
 SCALAR(optfallback,cfallback)
 SCALAR(opterror,cerror)
 J(invalidargs)
#define APPLY(slot) L(R,cfgval) ; S(slot) ; J(cfgcontinue)
cdynamic:
 APPLY(dynamicarg)
csidecar:
 APPLY(sidecararg)
ccache:
 APPLY(cachearg)
ctags:
 APPLY(tagsarg)
cslashed:
 APPLY(slashedarg)
chidden:
 APPLY(hiddenarg)
chost:
 APPLY(hostarg)
climit:
 APPLY(limitarg)
cidle:
 APPLY(idlearg)
cstatus:
 APPLY(statusarg)
cindex:
 APPLY(indexarg)
ctls:
 APPLY(tlsarg)
ccert:
 APPLY(certarg)
ckey:
 APPLY(keyarg)
croot:
 APPLY(rootarg)
cport:
 APPLY(portarg)
chealth:
 APPLY(healtharg)
cmetrics:
 APPLY(metricsarg)
cmaintenance:
 APPLY(maintenancearg)
cprotect:
 APPLY(protectarg)
ccors:
 APPLY(corsarg)
cfallback:
 APPLY(fallbackarg)
cerror:
 APPLY(errorarg)
newgeneral:
 I(R,0)
 S(cfgsection)
 J(cfgcontinue)
newredirect:
 P(R,status301)
 J(cfgnew)
newrewrite:
 I(R,0)
cfgnew:
 S(cfgsection)
 L(R,cfgnext)
 P(B,cfglimit)
 LT(R,B,cfgallocate)
 J(invalidargs)
cfgallocate:
 S(cfgrow)
 I(B,32)
 ADD(R,B)
 S(cfgnext)
 L(B,cfgrow)
 L(R,cfgsection)
 STOREPTR(B)
 I(R,1)
 S(cfgsection)
 J(cfgcontinue)
setsource:
 I(R,8)
 J(cfgpath)
setdest:
 I(R,16)
cfgpath:
 S(cfgsep)
 L(A,cfgval)
 CALL(strlen)
 I(B,4096)
 LT(R,B,cfgpathvalid)
 J(invalidargs)
cfgpathvalid:
 L(R,cfgval)
 BYTEAT(R)
 EQ(47,cfgsave)
 J(invalidargs)
cfgsave:
 L(B,cfgrow)
 L(C,cfgsep)
 ADD(B,C)
 L(R,cfgval)
 STOREPTR(B)
 J(cfgcontinue)
setkind:
 MATCH(cfgval,status301,savekind)
 MATCH(cfgval,status302,savekind)
 MATCH(cfgval,status307,savekind)
 MATCH(cfgval,status308,savekind)
 J(invalidargs)
savekind:
 L(B,cfgrow)
 L(R,cfgval)
 STOREPTR(B)
 J(cfgcontinue)
cfgverify:
 P(R,cfgtable)
cfgloop:
 L(B,cfgnext)
 LT(R,B,verifyrow)
 J(configfinish)
verifyrow:
 S(cfgrow)
 I(B,8)
 ADD(R,B)
 LOADPTR
 Z(invalidargs)
 L(R,cfgrow)
 I(B,16)
 ADD(R,B)
 LOADPTR
 Z(invalidargs)
 L(R,cfgrow)
 I(B,32)
 ADD(R,B)
 J(cfgloop)
configfinish:
