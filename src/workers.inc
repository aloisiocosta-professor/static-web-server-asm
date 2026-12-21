/* Keep the main thread on the original .data block. Each extra worker
   receives a private copy, indexed by a callee-saved relocation delta.
   Only the listening socket and immutable startup strings are shared. */
.data
.balign 8
workerptr: .quad 0
workerid: .quad 0
workersleft: .quad 3
zeroarg: .quad 0
#ifdef _WIN32
timeoutval: .quad 30000
.balign 8
timeoutsize: .quad 4
#define LEVEL 65535
#define RCV 4102
#define SND 4101
#else
timeoutval: .quad 30,0
timeoutsize: .quad 16
#define LEVEL 1
#define RCV 20
#define SND 21
#endif
.text
spawnworker:
 P(A,dataend)
 P(B,datastart)
 SUB(A,B)
 CALL(malloc)
 Z(fail)
 S(workerptr)
 L(A,workerptr)
 P(B,datastart)
 P(C,dataend)
 SUB(C,B)
 CALL(memcpy)
#ifdef _WIN32
 I(A,0)
 I(B,0)
 P(C,workerentry)
 L(D,workerptr)
 EXTRAS(zeroarg,zeroarg)
 CALL(CreateThread)
 Z(fail)
 MOVE(A,R)
 CALL(CloseHandle)
#else
 P(A,workerid)
 I(B,0)
 P(C,workerentry)
 L(D,workerptr)
 CALL(pthread_create)
 EQ(0,spawned)
 J(fail)
spawned:
 L(A,workerid)
 CALL(pthread_detach)
#endif
 L(R,workersleft)
 I(B,1)
 SUB(R,B)
 S(workersleft)
 Z(nextclient)
 J(spawnworker)
workerentry:
 ENTER
 I(DELTA,0)
 P(B,datastart)
 MOVE(DELTA,A)
 SUB(DELTA,B)
 J(nextclient)
#define TIMEOUT(which) L(A,client) ; I(B,LEVEL) ; I(C,which) ; P(D,timeoutval) ; EXTRAS(timeoutsize,zeroarg) ; CALL(setsockopt) ; EQ(-1,disconnect)
