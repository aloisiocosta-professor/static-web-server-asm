/* Calling convention adapters. Per-worker state lives in a private data image.
   main exits through exit(), so the link register need not be restored. */
#if defined(__x86_64__) || defined(_M_X64)
.intel_syntax noprefix
#ifdef _WIN32
#define A rcx
#define B rdx
#define C r8
#define D r9
#define ENTER sub rsp,40
#else
#define A rdi
#define B rsi
#define C rdx
#define D rcx
#define ENTER sub rsp,8
#endif
#define DELTA r12
#define P(r,x) lea r,[rip+x] ; add r,r12
#define I(r,x) mov r,x
#define L(r,x) P(r10,x) ; mov r,qword ptr [r10]
#define S(x) P(r10,x) ; mov qword ptr [r10],rax
#define CALL(x) call x
#define Z(x) test rax,rax ; je x
#define EQ(n,x) cmp eax,n ; je x
#define BAD(x) test eax,eax ; jle x
#define J(x) jmp x
#define ADD(r,t) add r,t
#define SUB(r,t) sub r,t
#define ZERO(r) mov byte ptr [r],0
#define R rax
#elif defined(__aarch64__) || defined(_M_ARM64)
#define A x0
#define B x1
#define C x2
#define D x3
#define R x0
#define ENTER nop
#define DELTA x19
#define P(r,x) adrp r,x ; add r,r,:lo12:x ; add r,r,x19
#define I(r,x) mov r,x
#define L(r,x) P(x9,x) ; ldr r,[x9]
#define S(x) P(x9,x) ; str x0,[x9]
#define CALL(x) bl x
#define Z(x) cbz x0,x
#define EQ(n,x) cmp w0,n ; b.eq x
#define BAD(x) cmp w0,0 ; b.le x
#define J(x) b x
#define ADD(r,t) add r,r,t
#define SUB(r,t) sub r,r,t
#define ZERO(r) strb wzr,[r]
#elif defined(__riscv) && __riscv_xlen == 64
#define A a0
#define B a1
#define C a2
#define D a3
#define R a0
#define ENTER nop
#define DELTA s1
#define P(r,x) lla r,x ; add r,r,s1
#define I(r,x) li r,x
#define L(r,x) P(t0,x) ; ld r,0(t0)
#define S(x) P(t0,x) ; sd a0,0(t0)
#define CALL(x) call x
#define Z(x) beqz a0,x
#define EQ(n,x) li t0,n ; beq a0,t0,x
#define BAD(x) blez a0,x
#define J(x) j x
#define ADD(r,t) add r,r,t
#define SUB(r,t) sub r,r,t
#define ZERO(r) sb zero,0(r)
#else
#error Unsupported architecture
#endif

/* Scalar helpers and the fifth/sixth integer arguments of snprintf. */
#if defined(__x86_64__) || defined(_M_X64)
#define BYTEAT(r) movzx eax,byte ptr [r]
#define LT(r,t,x) cmp r,t ; jb x
#define NEG(x) test rax,rax ; js x
#define MOVE(r,t) mov r,t
#ifdef _WIN32
#undef ENTER
#define ENTER sub rsp,56
#define EXTRAS(e,f) L(rax,e) ; mov [rsp+32],rax ; L(rax,f) ; mov [rsp+40],rax
#else
#define EXTRAS(e,f) L(r8,e) ; L(r9,f)
#endif
#elif defined(__aarch64__) || defined(_M_ARM64)
#define BYTEAT(r) ldrb w0,[r]
#define LT(r,t,x) cmp r,t ; b.lo x
#define NEG(x) tbnz x0,63,x
#define MOVE(r,t) mov r,t
#define EXTRAS(e,f) L(x4,e) ; L(x5,f)
#else
#define BYTEAT(r) lbu a0,0(r)
#define LT(r,t,x) bltu r,t,x
#define NEG(x) bltz a0,x
#define MOVE(r,t) mv r,t
#define EXTRAS(e,f) L(a4,e) ; L(a5,f)
#endif
#ifdef _WIN32
#define FORMAT CALL(_snprintf)
#define SEEK CALL(_fseeki64)
#define CASECMP CALL(_strnicmp)
#else
#if defined(__x86_64__)
#define FORMAT xor eax,eax ; CALL(snprintf)
#else
#define FORMAT CALL(snprintf)
#endif
#define SEEK CALL(fseek)
#define CASECMP CALL(strncasecmp)
#endif
#if defined(__x86_64__) || defined(_M_X64)
#define LOADPTR mov rax,[rax]
#define STOREPTR(r) mov [r],rax
#define PORTSTORE mov word ptr [rip+addr4+2],ax
#elif defined(__aarch64__) || defined(_M_ARM64)
#define LOADPTR ldr x0,[x0]
#define STOREPTR(r) str x0,[r]
#define PORTSTORE P(x9,addr4) ; strh w0,[x9,2]
#else
#define LOADPTR ld a0,0(a0)
#define STOREPTR(r) sd a0,0(r)
#define PORTSTORE P(t0,addr4) ; sh a0,2(t0)
#endif
