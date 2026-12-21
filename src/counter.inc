/* A shared aligned counter outside the per-worker image. */
.bss
.balign 8
connections: .zero 8
.text
#if defined(__x86_64__) || defined(_M_X64)
 lock inc qword ptr [rip+connections]
#elif defined(__aarch64__) || defined(_M_ARM64)
 adrp x10,connections
 add x10,x10,:lo12:connections
increment:
 ldxr x11,[x10]
 add x11,x11,1
 stxr w12,x11,[x10]
 cbnz w12,increment
#else
 lla t0,connections
 li t1,1
 amoadd.d zero,t1,(t0)
#endif
