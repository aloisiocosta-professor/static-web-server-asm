/* File timestamps. Linux stat.st_mtim starts at byte 88 on our 64-bit
   glibc targets. FILETIME counts 100 ns ticks since 1601. */
.data
.balign 8
statbuf: .zero 256
tmstorage: .zero 128
fileticks: .quad 0
epochdiff: .quad 116444736000000000
billion: .quad 1000000000
mtime: .quad 0
nanotime: .quad 0
ifnone: .quad 0
ifmatch: .quad 0
ifsince: .quad 0
ifrangeptr: .quad 0
tagptr: .quad 0
matchlen: .quad 0
tagbuf: .zero 80
datebuf: .zero 64
validatorbuf: .zero 192
tagfmt: .asciz "W/\"%llx-%llx\""
datefmt: .asciz "%a, %d %b %Y %H:%M:%S GMT"
valfmt: .asciz "ETag: %s\r\nLast-Modified: %s\r\n"
unchanged: .asciz "HTTP/1.1 304 Not Modified\r\nVary: Accept-Encoding\r\nConnection: close\r\n%s\r\n"
precondition: .asciz "HTTP/1.1 412 Precondition Failed\r\nConnection: close\r\nContent-Length: 0\r\n\r\n"
nonename: .asciz "If-None-Match:"
matchname: .asciz "If-Match:"
sincename: .asciz "If-Modified-Since:"
star: .asciz "*\r\n"
.text
 P(R,validatorbuf)
 ZERO(R)
 L(R,tagson)
 Z(checkifrange)
 L(A,fileptr)
#ifdef _WIN32
 CALL(_fileno)
 MOVE(A,R)
 CALL(_get_osfhandle)
 MOVE(A,R)
 I(B,0)
 I(C,0)
 P(D,fileticks)
 CALL(GetFileTime)
 EQ(0,skipvalidators)
 L(R,fileticks)
 L(B,epochdiff)
 LT(R,B,skipvalidators)
 SUB(R,B)
 I(B,100)
#if defined(__x86_64__) || defined(_M_X64)
 imul rax,rdx
 S(nanotime)
 xor edx,edx
 L(rcx,billion)
 div rcx
#else
 mul x0,x0,x1
 S(nanotime)
 L(B,billion)
 udiv x0,x0,x1
#endif
 S(mtime)
 P(A,mtime)
 CALL(_gmtime64)
#else
 CALL(fileno)
 MOVE(A,R)
 P(B,statbuf)
 CALL(fstat)
 EQ(0,statok)
 J(skipvalidators)
statok:
 L(R,statbuf+88)
 S(mtime)
 L(B,billion)
#if defined(__x86_64__)
 imul rax,rsi
#elif defined(__aarch64__)
 mul x0,x0,x1
#else
 mul a0,a0,a1
#endif
 L(B,statbuf+96)
 ADD(R,B)
 S(nanotime)
 P(A,mtime)
 P(B,tmstorage)
 CALL(gmtime_r)
#endif
 Z(skipvalidators)
 MOVE(D,R)
 P(A,datebuf)
 I(B,64)
 P(C,datefmt)
 CALL(strftime)
 Z(skipvalidators)
 L(R,nanotime)
 Z(skipvalidators)
 P(A,tagbuf)
 I(B,80)
 P(C,tagfmt)
 L(D,nanotime)
 EXTRAS(fullsize,fullsize)
 FORMAT
 P(R,datebuf)
 S(tagptr)
 P(A,validatorbuf)
 I(B,192)
 P(C,valfmt)
 P(D,tagbuf)
 EXTRAS(tagptr,tagptr)
 FORMAT
 L(R,ifmatch)
 Z(nonecheck)
 L(A,ifmatch)
 P(B,star)
 I(C,3)
 CALL(strncmp)
 EQ(0,nonecheck)
 I(R,1)
 S(headonly)
 P(R,precondition)
 J(header)
nonecheck:
 L(R,ifnone)
 Z(datecheck)
 L(A,ifnone)
 P(B,star)
 I(C,3)
 CALL(strncmp)
 EQ(0,cached)
 P(A,tagbuf+2)
 CALL(strlen)
 S(matchlen)
 L(R,ifnone)
tagitem:
 S(tagptr)
 L(A,tagptr)
 P(B,spaces)
 CALL(strspn)
 L(B,tagptr)
 ADD(R,B)
 S(tagptr)
 BYTEAT(R)
 EQ(87,weakprefix)
 J(comparetag)
weakprefix:
 L(R,tagptr)
 I(B,1)
 ADD(R,B)
 BYTEAT(R)
 EQ(47,skipweak)
 J(nexttag)
skipweak:
 L(R,tagptr)
 I(B,2)
 ADD(R,B)
 S(tagptr)
comparetag:
 L(A,tagptr)
 P(B,tagbuf+2)
 L(C,matchlen)
 CALL(strncmp)
 EQ(0,tagend)
 J(nexttag)
tagend:
 L(R,tagptr)
 L(B,matchlen)
 ADD(R,B)
 BYTEAT(R)
 EQ(13,cached)
 EQ(44,cached)
nexttag:
 L(A,tagptr)
 P(B,delims)
 CALL(strcspn)
 L(B,tagptr)
 ADD(R,B)
 S(tagptr)
 BYTEAT(R)
 EQ(44,moretags)
 J(checkifrange)
moretags:
 L(R,tagptr)
 I(B,1)
 ADD(R,B)
 J(tagitem)
datecheck:
 L(R,ifsince)
 Z(checkifrange)
 L(A,ifsince)
 P(B,datebuf)
 I(C,29)
 CALL(strncmp)
 EQ(0,cached)
checkifrange:
 L(R,ifrangeptr)
 Z(validated)
 L(A,ifrangeptr)
 P(B,datebuf)
 I(C,29)
 CALL(strncmp)
 EQ(0,validated)
skipvalidators:
 I(R,0)
 S(rangeval)
 J(validated)
cached:
 I(R,1)
 S(headonly)
 P(A,headerbuf)
 I(B,512)
 P(C,unchanged)
 P(D,validatorbuf)
 FORMAT
 J(ready)
validated:
