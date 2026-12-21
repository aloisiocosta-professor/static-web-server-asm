/* One reusable workspace per worker. The maximum input and output
   sizes are both 1 MiB. Discard output that would grow the payload. */
.data
.balign 8
inputbuf: .quad 0
outputbuf: .quad 0
encoder: .quad 0
maxinput: .quad 1048576
.text
 L(R,dynamicenc)
 Z(full_response)
 L(R,encfield)
 P(B,plainfield)
 SUB(R,B)
 Z(textcheck)
 J(full_response)
textcheck:
#define TEXTTYPE(x) L(R,remaining) ; P(B,x) ; SUB(R,B) ; Z(compressible)
 TEXTTYPE(okhtml)
 TEXTTYPE(fmt_txt)
 TEXTTYPE(fmt_css)
 TEXTTYPE(fmt_js)
 TEXTTYPE(fmt_json)
 TEXTTYPE(fmt_svg)
 J(full_response)
compressible:
 L(R,fullsize)
 I(B,256)
 LT(R,B,full_response)
 L(B,maxinput)
 LT(B,R,full_response)
 L(R,inputbuf)
 Z(allocinput)
 J(checkoutput)
allocinput:
 L(A,maxinput)
 CALL(malloc)
 Z(full_response)
 S(inputbuf)
checkoutput:
 L(R,outputbuf)
 Z(allocoutput)
 J(checkencoder)
allocoutput:
 L(A,maxinput)
 CALL(malloc)
 Z(full_response)
 S(outputbuf)
checkencoder:
 L(R,encoder)
 Z(allocencoder)
 J(loadtext)
allocencoder:
 I(A,5)
 CALL(libdeflate_alloc_compressor)
 Z(full_response)
 S(encoder)
loadtext:
 L(A,inputbuf)
 I(B,1)
 L(C,fullsize)
 L(D,fileptr)
 CALL(fread)
 L(B,fullsize)
 SUB(R,B)
 Z(encode)
 J(rawtext)
encode:
 L(R,dynamicenc)
 EQ(2,deflatebody)
#define COMPRESS_ARGS L(A,encoder) ; L(B,inputbuf) ; L(C,fullsize) ; L(D,outputbuf) ; EXTRAS(maxinput,zeroarg)
 COMPRESS_ARGS
 CALL(libdeflate_gzip_compress)
 J(compressed)
deflatebody:
 COMPRESS_ARGS
 CALL(libdeflate_zlib_compress)
compressed:
 Z(rawtext)
 L(B,fullsize)
 LT(R,B,smaller)
rawtext:
 L(A,fileptr)
 CALL(rewind)
 J(full_response)
smaller:
 S(budget)
 I(R,1)
 S(encoded)
 L(R,dynamicenc)
 EQ(2,deflateheader)
 P(R,gzfield)
 J(selectfield)
deflateheader:
 P(R,deffield)
selectfield:
 S(encfield)
 J(full_response)
