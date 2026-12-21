.data
.balign 8
metricspath: .asciz "metrics"
metricsfmt: .asciz "HTTP/1.1 200 OK\r\nConnection: close\r\nContent-Type: text/plain; version=0.0.4\r\n\r\n# TYPE sws_assembly_connections_total counter\nsws_assembly_connections_total %llu\n"
metricshead: .asciz "HTTP/1.1 200 OK\r\nConnection: close\r\nContent-Type: text/plain; version=0.0.4\r\n\r\n"
.text
 L(R,metricson)
 Z(maintenancecheck)
 L(A,cursor)
 P(B,metricspath)
 CALL(strcmp)
 EQ(0,reportmetrics)
maintenancecheck:
 L(R,maintenanceon)
 Z(servecontent)
 P(A,headerbuf)
 I(B,512)
 P(C,maintformat)
 L(D,maintcode)
 FORMAT
 P(R,headerbuf)
 J(header)
reportmetrics:
 L(R,headonly)
 Z(metricbody)
 P(R,metricshead)
 J(header)
metricbody:
#if defined(__x86_64__) || defined(_M_X64)
 mov D,qword ptr [rip+connections]
#elif defined(__aarch64__) || defined(_M_ARM64)
 adrp x10,connections
 add x10,x10,:lo12:connections
 ldr D,[x10]
#else
 lla t0,connections
 ld D,0(t0)
#endif
 P(A,headerbuf)
 I(B,512)
 P(C,metricsfmt)
 FORMAT
 P(R,headerbuf)
 J(header)
servecontent:
