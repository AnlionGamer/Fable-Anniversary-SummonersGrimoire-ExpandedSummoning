#include "core.h"
#include "api.h"
#include "check.h"
static U8 *base;
static volatile U *native;
static volatile U override, earned[CAP];
static Book book;
static U bound,active,folder,restored,menu,cursor,last,until;
static char message[100];
static void (*rawRect)(float,float,float,float,U);
static void (*label)(float,float,U,const char*);
typedef struct {U packet;unsigned short buttons; U8 rest[10];} Pad;
static U (W *pad)(U,Pad*);
static char *add(char *s,const char *t){while(*t)*s++=*t++;*s=0;return s;}
static char *number(char *s,U x){if(x>=10)s=number(s,x/10);*s++='0'+x%10;*s=0;return s;}
static void filename(WCHAR *out,const char *suffix,U n){
 U j=0;for(;j<folder;j++)out[j]=path[j];
 while(*suffix){out[j++]=*suffix=='#'?'0'+n:*suffix;suffix++;}
 out[j]=0;
}
static int writeFile(WCHAR *file,const void *v,U n){
 HANDLE h=CreateFileW(file,0x40000000,1,NULL,2,128,NULL);
 if(h==INVALID_HANDLE_VALUE)return 0;
 U count;int ok=WriteFile(h,v,n,&count,NULL)&&count==n;
 return CloseHandle(h)&&ok;
}
static void logStatus(const char *s){
 WCHAR file[260];filename(file,"DLLMods\\SummonersGrimoire.log",0);
 U n=0;while(s[n])n++;writeFile(file,s,n);
}
#include "names.h"
#include "variants.h"
static void notify(const char *s,U i){
 char *p=add(message,s);if(i)add(p,name(i));until=GetTickCount()+3500;
}
#include "lifetime.h"
// The legacy FSC1 mapping stays frozen. These exclusions affect new kills only.
static int capturable(U id){
 return legal(id)&&id!=1109&&id!=1110&&id!=1111&&tier(id)>=tier(WASP);
}
// Called after native actor and owner checks. The event only queues an ID.
static void W __attribute__((noinline,used)) capture(U id){
 if(capturable(id))earned[id-FIRST]=1;
}
// The original instruction only changes EAX. Preserve flags and all other registers.
__attribute__((naked,used)) static void spawn(void){
 __asm__("pushfl; pushl %ecx; pushl %edx; call _spawnForm; popl %edx; popl %ecx; popfl; ret");
}
#include "runtime.h"
#include "input.h"
static void put(U8 *p,U x){for(U i=0;i<4;i++)p[i]=x>>(8*i);}
#include "native.h"
static U8 original[11][18]={
 {0x8b,0x48,0x10,0xf3,0x0f,0x10,0x42,0x28,0x0f,0x2f,0x41,0x28,0x0f,0x82,0xf3,0,0,0},
 {0x8b,0x4b,0x6c,0x8b,0x11,0x8b,0x92,0x20,0x01,0,0},
 {0xa1},
 {0x8b,0x70,0x6c,0x3b,0xf3},
 {0x80,0x3d,0,0,0,0,0},
 {0xe8,0x39,0x44,0xff,0xff},
 {0xe8,0xfc,0x4d,0x77,0xff},
 {0xe8,0x33,0x92,0xff,0xff},
 {0xe8,0x7b,0x9e,0x02,0x00},
 {0xe8,0x10,0x19,0xe1,0},
 {0x85,0xff,0x0f,0x84,0xda,0x10,0,0}
};
static U8 replacement[11][18]={
 // Compare victim rank to zero, retaining the native negative-rank exclusion.
 {0xf3,0x0f,0x10,0x42,0x28,0x0f,0x57,0xc9,0x0f,0x2f,0xc1,0x90,0x0f,0x82,0xf3,0,0,0},
 {0x55,0xe8,0,0,0,0,0xe9,0x83,0,0,0},
 {0xe8},
 {0xe9},
 {0xe9,0,0,0,0,0x90,0x90},
 {0xe8},{0xe8},{0xe8},{0xe8},{0xe8},
 {0xe9,0,0,0,0,0x90,0x90,0x90}
};
static const U offsets[]={0x1ad1fb0,0x1ad2027,0x1ad2b4b,0x1ad39d9,0x5635f0,0x1baac62,0x1ba1d8f,0x1ba9968,0x1b71540,0x121f4d7,0x121f500}, widths[]={18,11,5,5,7,5,5,5,5,5,8};
static int patch(int install){
 enum {SITES=sizeof offsets/sizeof offsets[0]};
 U old[SITES],unused,j=0;
 for(;j<SITES;j++)if(!equal(base+offsets[j],install?original[j]:replacement[j],widths[j]))return 0;
 for(j=0;j<SITES;j++)if(!VirtualProtect(base+offsets[j],widths[j],0x40,&old[j]))break;
 if(j==SITES)for(U k=0;k<SITES;k++){
  U site=install?SITES-1-k:k;U8 *dest=base+offsets[site];
  for(U i=0;i<widths[site];i++)dest[i]=(install?replacement:original)[site][i];
  FlushInstructionCache((HANDLE)-1,dest,widths[site]);
 }
 for(U k=j;k;){--k;VirtualProtect(base+offsets[k],widths[k],old[k],&unused);}
 return j==SITES;
}
static int match(U8 *m,U time,U size){
 if(!m)return 0;
 U8 *pe=m+*(U*)(m+60);return *(U*)(pe+8)==time&&*(U*)(pe+80)==size;
}
void LoaderMod_Init(void){
 if(once)return;
 once=1;
 U n=GetModuleFileNameW(NULL,path,260);
 if(!n||n>=260)return;
 folder=n;while(folder&&path[folder-1]!='\\')folder--;
 if(!folder||folder>215)return;
 base=GetModuleHandleW(NULL);
 if(!match(base,0x545d058c,0x35d5000)||!supported()){logStatus("Inactive - game build mismatch");return;}
 HANDLE l=GetModuleHandleW(L"d3d9.dll");
 if(!match(l,0x6ad087d8,0xc9000)){logStatus("Inactive - loader build mismatch");return;}
 rawRect=GetProcAddress(l,"Loader_DrawRect");label=GetProcAddress(l,"Loader_DrawText");
 pushBlock=GetProcAddress(l,"Loader_PushInputBlock");
 popBlock=GetProcAddress(l,"Loader_PopInputBlock");
 if(!rawRect||!label||!pushBlock||!popBlock){logStatus("Inactive - drawing API unavailable");return;}
 HANDLE x=GetModuleHandleW(L"xinput1_3.dll");
 if(!x)x=GetModuleHandleW(L"xinput1_4.dll");
 if(x)pad=GetProcAddress(x,"XInputGetState");
 // Same physical keyboard source used by the matching loader's own UI.
 loaderOpen=GetProcAddress(l,"Loader_IsLoaderUIOpen");
 loaderBlocked=GetProcAddress(l,"Loader_IsInputBlocked");
 readBinds();
 physicalKey=(short (W **)(int))((U8*)l+0x767f4);
 loaderKey=GetProcAddress(l,"Loader_KeyDown");
 gameState=(void*)(base+0x2030dec);
 dispatchNext=(U)(base+0x121f508);dispatchSkip=(U)(base+0x12205e2);
 put(replacement[10]+1,(U)dispatchPad-(U)(base+offsets[10]+5));
 put(replacement[9]+1,(U)gamePad-(U)(base+offsets[9]+5));
 native=(volatile U*)(base+0x301fef0);
 pauseContinue=(U)(base+0x5635fc);loadingFlag=(U)(base+0x3227b28);
 recallContinue=(U)(base+0x1ad39de);recallDone=(U)(base+0x1ad3c04);
 retire=(U)(base+0x1b2e530);
 writeWord=(WriteWord)(base+0x12c7c50);
 closeChunk=(Operation)(base+0x1316b90);
 loadWorld=(Operation)(base+0x1ba2ba0);
 resetNext=(U)(base+0x1b9b3c0);
 put(replacement[6]+1,(U)finishHeader-(U)(base+offsets[6]+5));
 put(replacement[7]+1,(U)readWorld-(U)(base+offsets[7]+5));
 put(replacement[8]+1,(U)newGame-(U)(base+offsets[8]+5));
 simOriginal=(U)(base+0x1b9f0a0);
 put(replacement[5]+1,(U)simulationGate-(U)(base+offsets[5]+5));
 put(original[4]+2,loadingFlag);
 put(replacement[3]+1,(U)recall-(U)(base+offsets[3]+5));
 put(replacement[4]+1,(U)pauseQuery-(U)(base+offsets[4]+5));
 put(original[2]+1,(U)native);
 put(replacement[1]+2,(U)capture-(U)(base+offsets[1]+6));
 put(replacement[2]+1,(U)spawn-(U)(base+offsets[2]+5));
 fresh(&book,WASP);cursor=book.chosen;
 if(!patch(1)){logStatus("Inactive - spell code did not match");return;}
 active=1;logStatus("Active - Summoner's Grimoire - Expanded Summoning 0.15 private candidate.");

}

static U closing;
static void input(void){
 if(!focused()||(modal&&!playable())){cancelMenu();return;}
 Pad p;U btn=0,index=4;
 if(pad)for(U i=0;i<4;i++)if(!pad(i,&p)){btn=p.buttons;index=i;break;}
 primaryPad=index;
 U mainKey=key(binds.kb&255),down=(mainKey&&modifiers()==(binds.kb&~255u))||chord(btn);
 if(!mainKey&&!(btn&binds.pad))disarmed=0;
 U now=down|((key(9)||(btn&32768))<<7)|
 ((key(38)||key(87)|| (btn&1))<<1)|((key(40)||key(83)||(btn&2))<<2)|
 ((key(13)||(btn&4096))<<3)|((key(27)||(btn&8192))<<4)|
 ((key(37)||key(65)||(btn&4))<<5)|((key(39)||key(68)||(btn&8))<<6);
 U hit=now&~last;last=now;
 if(!menu&&blocked){
  if(!(now&closing)&&(closing!=1||(!mainKey&&!(btn&binds.pad))))modalState(0);
  return;
 }
 if(menu&&settings==LIST&&!waitUp&&(hit&1)){settings=menu=0;closing=disarmed=1;return;}
 if(menu&&(settings||waitUp)){controls(hit,now,btn,index);return;}
 if((hit&1)&&!disarmed){
  disarmed=1;
  if(menu){closing=1;menu=0;return;}
  const char *why=denyReason();
  if(why){logStatus(why);return;}
  menu=1;cursor=book.chosen;until=0;modalState(1);return;
 }
 if(!menu)return;
 if(hit&128){settings=LIST;row=0;hint=NULL;waitUp=1;return;}
 if(hit&16){closing=16;menu=0;return;}
 if(hit&2)moveCursor(1,-1);
 if(hit&4)moveCursor(1,1);
 if(hit&32)moveCursor(0,-1);
 if(hit&64)moveCursor(0,1);
 if((hit&8)&&choose(&book,cursor)){
  if(!sameChoice(cursor,override))override=cursor;
  closing=8;menu=0;notify("Next summon: ",cursor);
 }
}
void LoaderMod_OnFrame(void){
 if(!active)return;
 if(loading||base[0x3227b28]){cancelMenu();return;}
 U current=*native;
 if(current!=bound){
  if(menu||blocked)cancelMenu();
  attach(current);
 }
 collect();
 if(event){logStatus(event);event=NULL;}
 reportRenewal();observe();input();
}
#include "panel.h"
void LoaderMod_Shutdown(void){
 if(active){active=0;cancelMenu();patch(0);}
}
