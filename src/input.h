// Fable's XInput call uses the original import thunk. Menu polling uses
// the loader-independent state function, so the game only sees neutral.
static U (W *gameState)(U,Pad*);
static short (W **physicalKey)(int);
static int (*loaderKey)(int);
static int key(int k){
 if(physicalKey&&*physicalKey)return (*physicalKey)(k)<0;
 return (loaderKey&&loaderKey(k))||GetAsyncKeyState(k)<0;
}
static volatile U loading;
#include "control.h"
#include "bindings.h"
static U held[4],primaryPad=4;
static U W gamePad(U i,Pad *p){
 U result=gameState(i,p);
 if(i>=4)return result;
 if(result||!p){held[i]=0;return result;}
 int opening=i==primaryPad&&!modal&&!disarmed&&chord(p->buttons)&&playable();
 if(modal||opening){
  held[i]=p->buttons;
  p->buttons=0;
  for(U k=0;k<10;k++)p->rest[k]=0;
 }else{
  held[i]&=p->buttons;
  p->buttons&=~held[i];
 }
 return result;
}
#ifndef OFFLINE
// The legacy joystick path does not poll XInput. Skip its dispatch only
// while modal. XInput still delivers neutral releases to clear held actions.
static U dispatchNext LIVE,dispatchSkip LIVE;
__attribute__((naked,used)) static void dispatchPad(void){
 __asm__("testl %edi,%edi; jz 2f; cmpl $0,_modal; je 1f;"
         "cmpl $0,(%esi); jne 2f; 1: testl %edi,%edi; jmp *_dispatchNext;"
         "2: jmp *_dispatchSkip");
}
#endif
