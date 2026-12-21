/* Calling convention adapters. All persistent state lives in .data.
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
#define P(r,x) lea r,[rip+x]
#define I(r,x) mov r,x
#define L(r,x) mov r,qword ptr [rip+x]
#define S(x) mov qword ptr [rip+x],rax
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
#define P(r,x) adrp r,x ; add r,r,:lo12:x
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
#define P(r,x) lla r,x
#define I(r,x) li r,x
#define L(r,x) lla t0,x ; ld r,0(t0)
#define S(x) lla t0,x ; sd a0,0(t0)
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
