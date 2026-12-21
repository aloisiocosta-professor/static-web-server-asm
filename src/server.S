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
datastart:
listener: .quad 0
client: .quad 0
fileptr: .quad 0
cursor: .quad 0
remaining: .quad 0
headonly: .quad 0
addr4: .byte 2,0,70,169,127,0,0,1
.zero 8
wsadata: .zero 512
request: .zero 65536
chunk: .zero 16384
get: .asciz "GET /"
head: .asciz "HEAD /"
endheaders: .asciz "\r\n\r\n"
allowed: .asciz "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-."
indexname: .asciz "index.html"
mode: .asciz "rb"
headerbuf: .zero 1024
#include "range_data.inc"
.balign 8
extptr: .quad 0
html: .asciz ".html"
okhtml: .asciz "Cache-Control: no-cache\r\nAccept-Ranges: bytes\r\nConnection: close\r\nContent-Type: text/html; charset=utf-8\r\nContent-Length: %lld\r\n%s\r\n"
ok: .asciz "Cache-Control: no-cache\r\nAccept-Ranges: bytes\r\nConnection: close\r\nContent-Type: application/octet-stream\r\nContent-Length: %lld\r\n%s\r\n"
ext_css: .asciz ".css"
fmt_css: .asciz "Cache-Control: max-age=31536000\r\nAccept-Ranges: bytes\r\nConnection: close\r\nContent-Type: text/css\r\nContent-Length: %lld\r\n%s\r\n"
ext_js: .asciz ".js"
fmt_js: .asciz "Cache-Control: max-age=31536000\r\nAccept-Ranges: bytes\r\nConnection: close\r\nContent-Type: text/javascript\r\nContent-Length: %lld\r\n%s\r\n"
ext_json: .asciz ".json"
fmt_json: .asciz "Cache-Control: no-cache\r\nAccept-Ranges: bytes\r\nConnection: close\r\nContent-Type: application/json\r\nContent-Length: %lld\r\n%s\r\n"
ext_txt: .asciz ".txt"
fmt_txt: .asciz "Cache-Control: no-cache\r\nAccept-Ranges: bytes\r\nConnection: close\r\nContent-Type: text/plain\r\nContent-Length: %lld\r\n%s\r\n"
ext_svg: .asciz ".svg"
fmt_svg: .asciz "Cache-Control: no-cache\r\nAccept-Ranges: bytes\r\nConnection: close\r\nContent-Type: image/svg+xml\r\nContent-Length: %lld\r\n%s\r\n"
ext_png: .asciz ".png"
fmt_png: .asciz "Cache-Control: max-age=31536000\r\nAccept-Ranges: bytes\r\nConnection: close\r\nContent-Type: image/png\r\nContent-Length: %lld\r\n%s\r\n"
ext_jpg: .asciz ".jpg"
fmt_jpg: .asciz "Cache-Control: max-age=31536000\r\nAccept-Ranges: bytes\r\nConnection: close\r\nContent-Type: image/jpeg\r\nContent-Length: %lld\r\n%s\r\n"
ext_jpeg: .asciz ".jpeg"
fmt_jpeg: .asciz "Cache-Control: max-age=31536000\r\nAccept-Ranges: bytes\r\nConnection: close\r\nContent-Type: image/jpeg\r\nContent-Length: %lld\r\n%s\r\n"
ext_webp: .asciz ".webp"
fmt_webp: .asciz "Cache-Control: max-age=31536000\r\nAccept-Ranges: bytes\r\nConnection: close\r\nContent-Type: image/webp\r\nContent-Length: %lld\r\n%s\r\n"
ext_ico: .asciz ".ico"
fmt_ico: .asciz "Cache-Control: max-age=31536000\r\nAccept-Ranges: bytes\r\nConnection: close\r\nContent-Type: image/x-icon\r\nContent-Length: %lld\r\n%s\r\n"
ext_wasm: .asciz ".wasm"
fmt_wasm: .asciz "Cache-Control: no-cache\r\nAccept-Ranges: bytes\r\nConnection: close\r\nContent-Type: application/wasm\r\nContent-Length: %lld\r\n%s\r\n"
ext_pdf: .asciz ".pdf"
fmt_pdf: .asciz "Cache-Control: max-age=31536000\r\nAccept-Ranges: bytes\r\nConnection: close\r\nContent-Type: application/pdf\r\nContent-Length: %lld\r\n%s\r\n"
missing: .asciz "HTTP/1.1 404 Not Found\r\nConnection: close\r\nContent-Length: 0\r\n\r\n"
invalid: .asciz "HTTP/1.1 400 Bad Request\r\nConnection: close\r\nContent-Length: 0\r\n\r\n"
.text
.globl main
main:
 ENTER
 I(DELTA,0)
#include "config.inc"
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
#ifdef WITH_TLS
#include "tls.inc"
#else
 L(R,tlsarg)
 Z(spawnworker)
 J(invalidargs)
#endif
#include "workers.inc"
nextclient:
 L(A,listener)
 I(B,0)
 I(C,0)
 CALL(accept)
 EQ(-1,fail)
 S(client)
#include "counter.inc"
 I(R,0)
 S(fileptr)
 TIMEOUT(RCV)
 TIMEOUT(SND)
#ifdef WITH_TLS
 L(R,tlson)
 Z(connected)
 P(A,tlssession)
 CALL(mbedtls_ssl_session_reset)
 EQ(0,setbio)
 J(disconnect)
setbio:
 P(A,tlssession)
 P(B,client)
 P(C,mbedtls_net_send)
 P(D,mbedtls_net_recv)
 EXTRAS(zeroarg,zeroarg)
 CALL(mbedtls_ssl_set_bio)
 P(A,tlssession)
 CALL(mbedtls_ssl_handshake)
 EQ(0,connected)
 J(disconnect)
connected:
#endif
 I(R,0)
 S(headonly)
 S(remaining)
receive:
 L(A,client)
 P(B,request)
 L(C,remaining)
 ADD(B,C)
 L(D,maxheaders)
 SUB(D,C)
 I(C,0)
 ADD(C,D)
 I(D,0)
#ifdef WITH_TLS
 L(R,tlson)
 Z(plainrecv)
 P(A,tlssession)
 CALL(mbedtls_ssl_read)
 J(received)
plainrecv:
 L(A,client)
#endif
 CALL(recv)
received:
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
#include "headers.inc"
method:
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
 L(R,corsarg)
 Z(badrequest)
 P(A,request)
 P(B,optionsmethod)
 I(C,9)
 CALL(strncmp)
 EQ(0,optionsreply)
 J(badrequest)
optionsreply:
 P(R,preflight)
 J(header)
incomplete:
 L(R,remaining)
 L(B,maxheaders)
 LT(R,B,receive)
 P(R,toolarge)
 J(header)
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
#include "health.inc"
#include "routes.inc"
#include "paths.inc"
openfile:
 L(A,cursor)
 I(B,46)
 CALL(strrchr)
 Z(binary)
 S(extptr)
#if defined(__x86_64__) || defined(_M_X64)
 mov A,R
#endif
 P(B,html)
 CALL(strcmp)
 EQ(0,web)
 L(A,extptr)
 P(B,ext_css)
 CALL(strcmp)
 EQ(0,type_css)
 L(A,extptr)
 P(B,ext_js)
 CALL(strcmp)
 EQ(0,type_js)
 L(A,extptr)
 P(B,ext_json)
 CALL(strcmp)
 EQ(0,type_json)
 L(A,extptr)
 P(B,ext_txt)
 CALL(strcmp)
 EQ(0,type_txt)
 L(A,extptr)
 P(B,ext_svg)
 CALL(strcmp)
 EQ(0,type_svg)
 L(A,extptr)
 P(B,ext_png)
 CALL(strcmp)
 EQ(0,type_png)
 L(A,extptr)
 P(B,ext_jpg)
 CALL(strcmp)
 EQ(0,type_jpg)
 L(A,extptr)
 P(B,ext_jpeg)
 CALL(strcmp)
 EQ(0,type_jpeg)
 L(A,extptr)
 P(B,ext_webp)
 CALL(strcmp)
 EQ(0,type_webp)
 L(A,extptr)
 P(B,ext_ico)
 CALL(strcmp)
 EQ(0,type_ico)
 L(A,extptr)
 P(B,ext_wasm)
 CALL(strcmp)
 EQ(0,type_wasm)
 L(A,extptr)
 P(B,ext_pdf)
 CALL(strcmp)
 EQ(0,type_pdf)
binary:
 P(R,ok)
 J(openread)
type_css:
 P(R,fmt_css)
 J(openread)
type_js:
 P(R,fmt_js)
 J(openread)
type_json:
 P(R,fmt_json)
 J(openread)
type_txt:
 P(R,fmt_txt)
 J(openread)
type_svg:
 P(R,fmt_svg)
 J(openread)
type_png:
 P(R,fmt_png)
 J(openread)
type_jpg:
 P(R,fmt_jpg)
 J(openread)
type_jpeg:
 P(R,fmt_jpeg)
 J(openread)
type_webp:
 P(R,fmt_webp)
 J(openread)
type_ico:
 P(R,fmt_ico)
 J(openread)
type_wasm:
 P(R,fmt_wasm)
 J(openread)
type_pdf:
 P(R,fmt_pdf)
 J(openread)
web:
 P(R,okhtml)
openread:
 S(remaining)
 L(R,cacheon)
 Z(skipcache)
 J(startfile)
skipcache:
 L(A,remaining)
 P(B,cacheend)
 CALL(strstr)
 Z(done)
 S(remaining)
startfile:
#include "encoding.inc"
 L(A,cursor)
 P(B,mode)
 CALL(fopen)
 Z(notfound)
 S(fileptr)
fileopened:
 L(A,fileptr)
 I(B,0)
 I(C,2)
#ifdef _WIN32
 CALL(_fseeki64)
#else
 CALL(fseek)
#endif
 EQ(0,measure)
 J(notfound)
measure:
 L(A,fileptr)
#ifdef _WIN32
 CALL(_ftelli64)
#else
 CALL(ftell)
#endif
#include "range.inc"
notfound:
#include "error.inc"
 I(R,1)
 S(headonly)
 P(R,missing)
 J(header)
badrequest:
 P(R,invalid)
header:
 S(cursor)
#include "response_fields.inc"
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
#ifdef WITH_COMPRESSION
 L(R,encoded)
 Z(streamfile)
 I(R,1)
 S(headonly)
 L(R,outputbuf)
 S(cursor)
 L(R,budget)
 J(writebuf)
streamfile:
#endif
 L(R,budget)
 Z(done)
 I(B,16384)
 LT(R,B,smallread)
 MOVE(R,B)
smallread:
 MOVE(C,R)
 P(A,chunk)
 I(B,1)

 L(D,fileptr)
 CALL(fread)
 Z(done)
 S(remaining)
 L(B,budget)
 SUB(B,R)
 MOVE(R,B)
 S(budget)
 P(R,chunk)
 S(cursor)
 L(R,remaining)
writebuf:
 S(remaining)
 L(A,client)
 L(B,cursor)
 L(C,remaining)
 I(D,FLAGS)
#ifdef WITH_TLS
 L(R,tlson)
 Z(plainsend)
 P(A,tlssession)
 CALL(mbedtls_ssl_write)
 J(sent)
plainsend:
 L(A,client)
#endif
 CALL(send)
sent:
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
#ifdef WITH_TLS
 L(R,tlson)
 Z(finished)
 P(A,tlssession)
 CALL(mbedtls_ssl_close_notify)
finished:
#endif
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
.data
.balign 8
dataend:
#ifndef _WIN32
.section .note.GNU-stack,"",@progbits
#endif
