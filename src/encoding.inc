/* Try explicitly accepted sidecars in wire order. Only unweighted
   tokens are eligible. Keep the MIME type of the original file. */
.data
.balign 8
dynamicenc: .quad 0
encoded: .quad 0
defname: .asciz "deflate"
deffield: .asciz "Vary: Accept-Encoding\r\nContent-Encoding: deflate\r\n"
.balign 8
acceptenc: .quad 0
encptr: .quad 0
encend: .quad 0
encsize: .quad 0
encfield: .quad 0
candidate: .quad 0
sidepath: .zero 66048
encname: .asciz "Accept-Encoding:"
encsep: .asciz " \t,;\r\n"
gzname: .asciz "gzip"
brname: .asciz "br"
zstname: .asciz "zstd"
gzext: .asciz ".gz"
brext: .asciz ".br"
zstext: .asciz ".zst"
plainfield: .asciz "Vary: Accept-Encoding\r\n"
gzfield: .asciz "Vary: Accept-Encoding\r\nContent-Encoding: gzip\r\n"
brfield: .asciz "Vary: Accept-Encoding\r\nContent-Encoding: br\r\n"
zstfield: .asciz "Vary: Accept-Encoding\r\nContent-Encoding: zstd\r\n"
.text
 I(R,0)
 S(dynamicenc)
 S(encoded)
 P(R,plainfield)
 S(encfield)
 L(R,retrykind)
 EQ(2,identityfile)
 L(R,acceptenc)
 Z(identityfile)
encitem:
 S(encptr)
 L(A,encptr)
 P(B,spaces)
 CALL(strspn)
 L(B,encptr)
 ADD(R,B)
 S(encptr)
 L(A,encptr)
 P(B,encsep)
 CALL(strcspn)
 S(encsize)
 L(B,encptr)
 ADD(R,B)
 S(encend)
 L(A,encend)
 P(B,spaces)
 CALL(strspn)
 L(B,encend)
 ADD(R,B)
 BYTEAT(R)
 EQ(44,tokenok)
 EQ(13,tokenok)
 J(nextencoding)
tokenok:
 L(R,encsize)
 EQ(7,testdeflate)
 EQ(2,testbr)
 EQ(4,testfour)
 J(nextencoding)
testdeflate:
 L(A,encptr)
 P(B,defname)
 I(C,7)
 CASECMP
 EQ(0,usedeflate)
 J(nextencoding)
usedeflate:
 L(R,dynamicenc)
 Z(wantdeflate)
 J(nextencoding)
wantdeflate:
 I(R,2)
 S(dynamicenc)
 J(nextencoding)
testbr:
 L(A,encptr)
 P(B,brname)
 I(C,2)
 CASECMP
 EQ(0,usebr)
 J(nextencoding)
testfour:
 L(A,encptr)
 P(B,gzname)
 I(C,4)
 CASECMP
 EQ(0,usegz)
 L(A,encptr)
 P(B,zstname)
 I(C,4)
 CASECMP
 EQ(0,usezst)
 J(nextencoding)
usegz:
 L(R,dynamicenc)
 Z(wantgzip)
 J(gzipfile)
wantgzip:
 I(R,1)
 S(dynamicenc)
gzipfile:
 P(R,gzfield)
 S(candidate)
 P(R,gzext)
 J(tryside)
usebr:
 P(R,brfield)
 S(candidate)
 P(R,brext)
 J(tryside)
usezst:
 P(R,zstfield)
 S(candidate)
 P(R,zstext)
tryside:
 S(encend)
 L(R,sidecaron)
 Z(nextencoding)
 P(A,sidepath)
 P(B,pathbuf)
 CALL(strcpy)
 P(A,sidepath)
 L(B,encend)
 CALL(strcat)
 P(A,sidepath)
#ifdef _WIN32
 CALL(GetFileAttributesA)
 EQ(-1,nextencoding)
#if defined(__x86_64__) || defined(_M_X64)
 and eax,1040
#else
 I(B,1040)
 and w0,w0,w1
#endif
 EQ(0,readside)
#else
 P(B,statbuf)
 CALL(lstat)
 EQ(0,sideattr)
 J(nextencoding)
sideattr:
#if defined(__x86_64__)
 P(B,statbuf)
 mov eax,dword ptr [B+24]
 shr eax,12
 and eax,15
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
 EQ(8,readside)
#endif
 J(nextencoding)
readside:
 P(A,sidepath)
 P(B,mode)
 CALL(fopen)
 Z(nextencoding)
 S(fileptr)
 L(R,candidate)
 S(encfield)
 J(fileopened)
nextencoding:
 L(A,encptr)
 P(B,delims)
 CALL(strcspn)
 L(B,encptr)
 ADD(R,B)
 S(encend)
 BYTEAT(R)
 EQ(44,encadvance)
 J(identityfile)
encadvance:
 L(R,encend)
 I(B,1)
 ADD(R,B)
 J(encitem)
identityfile:
