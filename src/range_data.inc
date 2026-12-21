.balign 8
headerend: .quad 0
lineptr: .quad 0
rangeval: .quad 0
fullsize: .quad 0
budget: .quad 0
firstbyte: .quad 0
lastbyte: .quad 0
dashptr: .quad 0
issuffix: .quad 0
prefixlen: .quad 0
normal: .asciz "HTTP/1.1 200 OK\r\n"
partialfmt: .asciz "HTTP/1.1 206 Partial Content\r\nContent-Range: bytes %lld-%lld/%lld\r\n"
unsatfmt: .asciz "HTTP/1.1 416 Range Not Satisfiable\r\nContent-Range: bytes */%lld\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"
digits: .asciz "0123456789"
spaces: .asciz " \t"
crlf: .asciz "\r\n"
ifrange: .asciz "If-Range:"
rangekey: .asciz "Range:"
unitbytes: .asciz "bytes="
delims: .asciz ",\r\n"
