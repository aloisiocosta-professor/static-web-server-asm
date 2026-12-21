.data
.balign 8
routerow: .quad 0
routepass: .quad 0
routetarget: .quad 0
redirectfmt: .asciz "HTTP/1.1 %s Redirect\r\nLocation: %s\r\nConnection: close\r\nContent-Length: 0\r\n\r\n"
.text
/* cfgnext is a startup pointer. Match it against the original,
   immutable table and keep iteration state in the worker image. */
 I(R,0)
 S(routepass)
routestart:
 P(R,cfgtable)
 SUB(R,DELTA)
routeloop:
 L(B,cfgnext)
 LT(R,B,routecheck)
 L(R,routepass)
 Z(rewritepass)
 J(routesdone)
rewritepass:
 I(R,1)
 S(routepass)
 J(routestart)
routecheck:
 S(routerow)
 LOADPTR
 Z(isrewrite)
 L(R,routepass)
 Z(routematch)
 J(nextroute)
isrewrite:
 L(R,routepass)
 Z(nextroute)
routematch:
 L(R,routerow)
 I(B,8)
 ADD(R,B)
 LOADPTR
 I(B,1)
 ADD(R,B)
 MOVE(B,R)
 L(A,cursor)
 CALL(strcmp)
 EQ(0,routeselect)
nextroute:
 L(R,routerow)
 I(B,32)
 ADD(R,B)
 J(routeloop)
routeselect:
 L(R,routerow)
 I(B,16)
 ADD(R,B)
 LOADPTR
 S(routetarget)
 L(R,routepass)
 Z(sendredirect)
 L(R,routetarget)
 I(B,1)
 ADD(R,B)
 S(cursor)
 J(routesdone)
sendredirect:
 L(R,routerow)
 LOADPTR
 MOVE(D,R)
 P(A,redirectbuf)
 I(B,8448)
 P(C,redirectfmt)
 EXTRAS(routetarget,routetarget)
 FORMAT
 P(R,redirectbuf)
 J(header)
routesdone:
