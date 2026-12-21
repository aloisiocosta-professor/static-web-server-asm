/* Bounded decimal values for per-connection limits and status codes. */
.data
.balign 8
maxheaders: .quad 16384
maintcode: .quad 503
maintformat: .asciz "HTTP/1.1 %llu Maintenance\r\nConnection: close\r\nContent-Length: 0\r\n\r\n"
toolarge: .asciz "HTTP/1.1 431 Request Header Fields Too Large\r\nConnection: close\r\nContent-Length: 0\r\n\r\n"
dot: .asciz "."
dotdot: .asciz ".."
cacheend: .asciz "Accept-Ranges:"
.text
#define DECIMAL(slot,skip) L(R,slot) ; Z(skip) ; L(A,slot) ; P(B,digits) ; CALL(strspn) ; Z(invalidargs) ; L(B,slot) ; ADD(R,B) ; BYTEAT(R) ; EQ(0,slot##num) ; J(invalidargs) ; slot##num: ; L(A,slot) ; I(B,0) ; I(C,10) ; CALL(strtoull)
 DECIMAL(limitarg,timeoutconfig)
 Z(invalidargs)
 I(B,65536)
 LT(R,B,savelimit)
 J(invalidargs)
savelimit:
 S(maxheaders)
timeoutconfig:
 DECIMAL(idlearg,maintconfig)
 I(B,65536)
 LT(R,B,savetimeout)
 J(invalidargs)
savetimeout:
#ifdef _WIN32
 I(B,1000)
#if defined(__x86_64__) || defined(_M_X64)
 imul rax,rdx
#else
 mul x0,x0,x1
#endif
#endif
 S(timeoutval)
maintconfig:
 DECIMAL(statusarg,indexconfig)
 I(B,400)
 LT(R,B,invalidargs)
 I(B,600)
 LT(R,B,savestatus)
 J(invalidargs)
savestatus:
 S(maintcode)
indexconfig:
 L(R,indexarg)
 Z(defaultindex)
 BYTEAT(R)
 EQ(46,invalidargs)
 L(A,indexarg)
 CALL(strlen)
 Z(invalidargs)
 I(B,256)
 LT(R,B,indexlength)
 J(invalidargs)
indexlength:
 S(remaining)
 L(A,indexarg)
 P(B,allowed)
 CALL(strspn)
 L(B,remaining)
 SUB(R,B)
 Z(hostconfig)
 J(invalidargs)
defaultindex:
 P(R,indexname)
 S(indexarg)
hostconfig:
 L(R,hostarg)
 Z(limitsdone)
 I(A,2)
 L(B,hostarg)
 P(C,addr4+4)
#ifdef _WIN32
 CALL(inet_pton)
#else
 CALL(inet_pton)
#endif
 EQ(1,limitsdone)
 J(invalidargs)
limitsdone:
