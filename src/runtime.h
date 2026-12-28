// Steam 867695 x86. Branch targets are populated relative to the loaded image.
#define LIVE __attribute__((used))
static volatile U modal LIVE;
static U pauseContinue LIVE,loadingFlag LIVE,recallContinue LIVE,recallDone LIVE,retire LIVE;
static void (*pushBlock)(void),(*popBlock)(void);
static U blocked;
static U simOriginal LIVE;
static volatile U pausedTicks LIVE;
static U firstFrame,advanced,samples;
// Fable checks this before advancing its own simulation, separately
// from the Unreal world pause query. Leave ECX intact on the normal path.
__attribute__((naked,used)) static void simulationGate(void){
 __asm__("cmpl $0,_modal; je 1f; incl _pausedTicks; movl $1,%eax; ret; 1: jmp *_simOriginal");
}
static void observe(void){
 if(!modal)return;
 U frame=*(volatile U*)(base+0x322ff54);
 if(!samples)firstFrame=frame;
 else if(frame!=firstFrame)advanced=1;
 samples++;
}
static void modalState(int on){
 if(on&&!blocked){pausedTicks=samples=advanced=0;modal=1;pushBlock();blocked=1;}
 if(!on&&blocked){modal=0;popBlock();blocked=0;
  char line[160];char *p=number(add(line,"0.15 | Selected "),book.chosen);
  p=number(add(p," | Menu samples "),samples);
  p=number(add(p," | Gameplay updates skipped "),pausedTicks);
  add(p,samples<2?" | Too short":advanced?" | Frame counter advanced":" | Frame counter steady");
  logStatus(line);}
}
// Defer to the original world pause query when closed. Reproduce its
// loading-screen exception before resuming at the first untouched instruction.
__attribute__((naked,used)) static void pauseQuery(void){
 __asm__("movl _loadingFlag,%eax; cmpb $0,(%eax); jne 1f;"
         "cmpl $0,_modal; je 2f; movl $1,%eax; ret;"
         "1: xorl %eax,%eax; ret; 2: jmp *_pauseContinue");
}
// EDI = spell, EAX = live summon, EBX = zero. The caller already tested
// for a live entity. Reuse the old form's native retirement and the first
// spawn flag. Reset age only here, never in the continuous update loop.
__attribute__((naked,used)) static void recall(void){
 __asm__("movl _override,%edx; testl %edx,%edx; jz 1f;"
         "pushal; pushl %eax; pushl %edi; call _renew; popal;"
         "cmpw %dx,0x98(%eax); je 1f;"
         "movl %eax,%ecx; pushl $1; call *_retire;"
         "movb $1,0x10(%edi); jmp *_recallDone;"
         "1: movl 0x6c(%eax),%esi; cmpl %ebx,%esi; jmp *_recallContinue");
}
