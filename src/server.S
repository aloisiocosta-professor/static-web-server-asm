#include "abi.h"
#ifdef _WIN32
#define CLOSE closesocket
#define FLAGS 0
#else
#define CLOSE close
#define FLAGS 16384
#endif
.data
.balign 8
listener: .quad 0
client: .quad 0
fileptr: .quad 0
cursor: .quad 0
remaining: .quad 0
headonly: .quad 0
addr4: .byte 2,0,70,169,127,0,0,1
.zero 8
wsadata: .zero 512
request: .zero 8193
chunk: .zero 16384
get: .asciz "GET /"
head: .asciz "HEAD /"
endheaders: .asciz "\r\n\r\n"
allowed: .asciz "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-."
indexname: .asciz "index.html"
mode: .asciz "rb"
html: .asciz ".html"
okhtml: .asciz "HTTP/1.1 200 OK\r\nConnection: close\r\nContent-Type: text/html; charset=utf-8\r\n\r\n"
ok: .asciz "HTTP/1.1 200 OK\r\nConnection: close\r\nContent-Type: application/octet-stream\r\n\r\n"
missing: .asciz "HTTP/1.1 404 Not Found\r\nConnection: close\r\nContent-Length: 0\r\n\r\n"
invalid: .asciz "HTTP/1.1 400 Bad Request\r\nConnection: close\r\nContent-Length: 0\r\n\r\n"
.text
.globl main
main:
 ENTER
#ifdef _WIN32
 I(A,514)
 P(B,wsadata)
 CALL(WSAStartup)
 EQ(0,start)
 J(fail)
#endif
start:
 I(A,2)
 I(B,1)
 I(C,6)
 CALL(socket)
 EQ(-1,fail)
 S(listener)
 L(A,listener)
 P(B,addr4)
 I(C,16)
 CALL(bind)
 EQ(-1,fail)
 L(A,listener)
 I(B,32)
 CALL(listen)
 EQ(-1,fail)
nextclient:
 L(A,listener)
 I(B,0)
 I(C,0)
 CALL(accept)
 EQ(-1,fail)
 S(client)
 I(R,0)
 S(fileptr)
 S(headonly)
 S(remaining)
receive:
 L(A,client)
 P(B,request)
 L(C,remaining)
 ADD(B,C)
 I(D,8192)
 SUB(D,C)
 I(C,0)
 ADD(C,D)
 I(D,0)
 CALL(recv)
 BAD(done)
 L(B,remaining)
 ADD(R,B)
 S(remaining)
 P(B,request)
 ADD(B,R)
 ZERO(B)
 P(A,request)
 P(B,endheaders)
 CALL(strstr)
 Z(incomplete)
 P(A,request)
 P(B,get)
 I(C,5)
 CALL(strncmp)
 EQ(0,getpath)
 P(A,request)
 P(B,head)
 I(C,6)
 CALL(strncmp)
 EQ(0,headpath)
 J(badrequest)
incomplete:
 L(R,remaining)
 EQ(8192,badrequest)
 J(receive)
headpath:
 I(R,1)
 S(headonly)
 P(R,request+6)
 J(parse)
getpath:
 P(R,request+5)
parse:
 S(cursor)
 L(A,cursor)
 I(B,32)
 CALL(strchr)
 Z(badrequest)
 ZERO(R)
 L(A,cursor)
 I(B,63)
 CALL(strchr)
 Z(checkname)
 ZERO(R)
checkname:
 L(A,cursor)
 CALL(strlen)
 Z(home)
 S(remaining)
 L(A,cursor)
 P(B,allowed)
 CALL(strspn)
 L(B,remaining)
 SUB(R,B)
 Z(openfile)
 J(badrequest)
home:
 P(R,indexname)
 S(cursor)
openfile:
 L(A,cursor)
 I(B,46)
 CALL(strrchr)
 Z(binary)
#if defined(__x86_64__) || defined(_M_X64)
 mov A,R
#endif
 P(B,html)
 CALL(strcmp)
 EQ(0,web)
binary:
 P(R,ok)
 J(openread)
web:
 P(R,okhtml)
openread:
 S(remaining)
 L(A,cursor)
 P(B,mode)
 CALL(fopen)
 Z(notfound)
 S(fileptr)
 L(R,remaining)
 J(header)
notfound:
 P(R,missing)
 J(header)
badrequest:
 P(R,invalid)
header:
 S(cursor)
 L(A,cursor)
 CALL(strlen)
 J(writebuf)
readbuf:
 L(R,fileptr)
 Z(done)
 L(R,headonly)
 Z(readmore)
 J(done)
readmore:
 P(A,chunk)
 I(B,1)
 I(C,16384)
 L(D,fileptr)
 CALL(fread)
 Z(done)
 S(remaining)
 P(R,chunk)
 S(cursor)
 L(R,remaining)
writebuf:
 S(remaining)
 L(A,client)
 L(B,cursor)
 L(C,remaining)
 I(D,FLAGS)
 CALL(send)
 BAD(done)
 L(B,cursor)
 ADD(B,R)
 L(C,remaining)
 SUB(C,R)
 I(R,0)
 ADD(R,B)
 S(cursor)
 I(R,0)
 ADD(R,C)
 Z(readbuf)
 J(writebuf)
done:
 L(A,fileptr)
#if defined(__x86_64__) || defined(_M_X64)
 mov R,A
#endif
 Z(disconnect)
 CALL(fclose)
disconnect:
 L(A,client)
 CALL(CLOSE)
 J(nextclient)
fail:
 I(A,1)
 CALL(exit)
#ifndef _WIN32
.section .note.GNU-stack,"",@progbits
#endif
