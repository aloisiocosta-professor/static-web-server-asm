/* Walk prefixes before opening. The document tree must not be mutable
   by untrusted writers between the metadata check and fopen. */
.data
.balign 8
originalpath: .quad 0
segment: .quad 0
slashptr: .quad 0
pathbuf: .zero 65792
redirectbuf: .zero 66048
redirectsize: .quad 66048
slashstr: .asciz "/"
dirredirect: .asciz "HTTP/1.1 308 Permanent Redirect\r\nLocation: /%s/\r\nConnection: close\r\nContent-Length: 0\r\n\r\n"
.text
 L(R,cursor)
 S(originalpath)
copyname:
 P(A,pathbuf)
 L(B,cursor)
 CALL(strcpy)
 P(R,pathbuf)
 S(cursor)
 S(segment)
 BYTEAT(R)
 Z(addindex)
component:
 L(R,segment)
 BYTEAT(R)
 EQ(46,checkhidden)
 EQ(47,badrequest)
 J(findslash)
checkhidden:
 L(R,hiddenon)
 Z(notfound)
findslash:
 L(A,segment)
 I(B,47)
 CALL(strchr)
 S(slashptr)
 Z(checksegment)
 ZERO(R)
checksegment:
 L(A,segment)
 CALL(strlen)
 Z(badrequest)
 S(remaining)
 L(B,segment)
 ADD(R,B)
 I(B,1)
 SUB(R,B)
 BYTEAT(R)
 EQ(46,badrequest)
 L(A,segment)
 P(B,allowed)
 CALL(strspn)
 L(B,remaining)
 SUB(R,B)
 Z(attributes)
 J(badrequest)
attributes:
 P(A,pathbuf)
#ifdef _WIN32
 CALL(GetFileAttributesA)
 EQ(-1,notfound)
#if defined(__x86_64__) || defined(_M_X64)
 and eax,1040
#else
 I(B,1040)
 and w0,w0,w1
#endif
 EQ(16,directory)
 EQ(0,regular)
#else
 P(B,statbuf)
 CALL(lstat)
 EQ(0,attr_ok)
 J(notfound)
attr_ok:
#if defined(__x86_64__)
 P(B,statbuf)
 mov eax,dword ptr [B+24]
 and eax,61440
#elif defined(__aarch64__)
 P(B,statbuf)
 ldr w0,[x1,16]
 lsr w0,w0,12
 and w0,w0,15
#else
 P(B,statbuf)
 lw a0,16(a1)
 srli a0,a0,12
 andi a0,a0,15
#endif
#if defined(__x86_64__)
 shr eax,12
#endif
 EQ(4,directory)
 EQ(8,regular)
#endif
 J(notfound)
regular:
 L(R,slashptr)
 Z(openfile)
 J(notfound)
directory:
 L(R,slashptr)
 Z(redirectdir)
 MOVE(A,R)
 P(B,slashstr)
 I(C,1)
 CALL(memcpy)
 L(R,slashptr)
 I(B,1)
 ADD(R,B)
 S(segment)
 BYTEAT(R)
 Z(addindex)
 J(component)
addindex:
 P(A,pathbuf)
 L(B,indexarg)
 CALL(strcat)
 I(R,0)
 S(slashptr)
 J(attributes)
redirectdir:
 L(R,retrykind)
 Z(regular_redirect)
 J(notfound)
regular_redirect:
 L(A,segment)
 L(B,indexarg)
 CALL(strcmp)
 EQ(0,notfound)
 L(R,slashedon)
 Z(appendindex)
 J(locationreply)
appendindex:
 P(A,pathbuf)
 P(B,slashstr)
 CALL(strcat)
 P(A,pathbuf)
 CALL(strlen)
 L(B,cursor)
 ADD(R,B)
 S(segment)
 J(addindex)
locationreply:
 P(A,redirectbuf)
 L(B,redirectsize)
 P(C,dirredirect)
 P(D,pathbuf)
 FORMAT
 P(R,redirectbuf)
 J(header)
