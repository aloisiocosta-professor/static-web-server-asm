/* One optional SPA retry, then one configured HTML error page.
   Only relative names go through the same component checks. */
.data
.balign 8
retrykind: .quad 0
fetchdest: .quad 0
destname: .asciz "Sec-Fetch-Dest:"
documentdest: .asciz "document\r\n"
iframedest: .asciz "iframe\r\n"
framedest: .asciz "frame\r\n"
deferror: .asciz "404.html"
errfmt: .asciz "HTTP/1.1 404 Not Found\r\nConnection: close\r\nContent-Type: text/html; charset=utf-8\r\nContent-Length: %lld\r\n\r\n"
.text
 L(R,fileptr)
 Z(considerretry)
 J(empty404)
considerretry:
 L(R,retrykind)
 EQ(2,empty404)
 EQ(1,errorretry)
 L(R,headonly)
 Z(considerfallback)
 J(errorretry)
considerfallback:
 L(R,fallbackarg)
 Z(errorretry)
 L(R,fetchdest)
 Z(byextension)
#define DEST(name,len) L(A,fetchdest) ; P(B,name) ; I(C,len) ; CASECMP ; EQ(0,sparetry)
 DEST(documentdest,10)
 DEST(iframedest,8)
 DEST(framedest,7)
 J(errorretry)
byextension:
 L(A,originalpath)
 I(B,46)
 CALL(strrchr)
 Z(sparetry)
 MOVE(A,R)
 P(B,html)
 CALL(strcmp)
 EQ(0,sparetry)
 J(errorretry)
sparetry:
 I(R,1)
 S(retrykind)
 L(R,fallbackarg)
 J(retryfile)
errorretry:
 I(R,2)
 S(retrykind)
 L(R,errorarg)
 Z(default404)
 J(retryfile)
default404:
 P(R,deferror)
retryfile:
 S(cursor)
 L(A,cursor)
 CALL(strlen)
 Z(empty404)
 I(B,8192)
 LT(R,B,copyname)
 J(empty404)
empty404:
