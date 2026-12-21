.data
.balign 8
restptr: .quad 0
assembled: .zero 67072
protectfields: .asciz "X-Frame-Options: DENY\r\nX-Content-Type-Options: nosniff\r\nContent-Security-Policy: frame-ancestors 'self'\r\nReferrer-Policy: strict-origin-when-cross-origin\r\n"
corsfields: .asciz "Access-Control-Allow-Origin: *\r\nAccess-Control-Allow-Methods: GET, HEAD, OPTIONS\r\nAccess-Control-Allow-Headers: origin, content-type\r\n"
preflight: .asciz "HTTP/1.1 204 No Content\r\nConnection: close\r\n\r\n"
optionsmethod: .asciz "OPTIONS /"
wildcard: .asciz "*"
.text
 L(R,protecton)
 Z(needcors)
 J(decorate)
needcors:
 L(R,corsarg)
 Z(sendheaders)
decorate:
 L(A,cursor)
 P(B,crlf)
 CALL(strstr)
 Z(done)
 I(B,2)
 ADD(R,B)
 S(restptr)
 L(B,cursor)
 SUB(R,B)
 MOVE(C,R)
 P(A,assembled)
 CALL(memcpy)
 MOVE(A,R)
 L(B,restptr)
 L(C,cursor)
 SUB(B,C)
 ADD(A,B)
 ZERO(A)
 L(R,protecton)
 Z(corscheck)
 P(A,assembled)
 P(B,protectfields)
 CALL(strcat)
corscheck:
 L(R,corsarg)
 Z(joinfields)
 P(A,assembled)
 P(B,corsfields)
 CALL(strcat)
joinfields:
 P(A,assembled)
 L(B,restptr)
 CALL(strcat)
 P(R,assembled)
 S(cursor)
sendheaders:
