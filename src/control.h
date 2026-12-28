// Read the game's published state only when a toggle is requested or active.
// Steam 867695 addresses below are relative to the executable, not absolute.
// Use a checked local copy for game-owned objects that can disappear on travel.
static int (*loaderOpen)(void),(*loaderBlocked)(void);
static U field(U obj,U off,U bytes,U fallback){
 U v=0,n=0;
 if(obj<65536||off>~obj)return fallback;
 if(!ReadProcessMemory((HANDLE)-1,(void*)(obj+off),&v,bytes,&n)||n!=bytes)return fallback;
 return v;
}
#define REF(o,x) field(o,x,4,0)
#define CLEAR(o,x) (field(o,x,1,1)==0)
static int focused(void){
 U pid=0;GetWindowThreadProcessId(GetForegroundWindow(),&pid);
 return pid==GetCurrentProcessId();
}
static const char *denyReason(void){
 if(!active||loading||!bound||!focused()||*native!=bound||
    base[0x3227b28]||*(volatile U*)(base+0x3231558)||
    (loaderOpen&&loaderOpen())||(!blocked&&loaderBlocked&&loaderBlocked()))return "Closed - Focus, loader or Hero unavailable";
 // HUD_Common.IsLoadingScreenOn and the native simulation pause checks.
 U services=*(volatile U*)(base+0x3232760);
 U travel=REF(services,0x14),pause=REF(services,0x40);
 if(field(travel,0x58,4,1)||field(travel,0x3c,4,1)||field(pause,4,4,1))return "Closed - Travel or native pause";
 // IsInCutscene, IsLetterBoxMode and the source before HUD buffer swap.
 U gui=*(volatile U*)(base+0x322b3cc),world=REF(gui,4);
 U slot=field(gui,0x3d8,4,2);
 if(slot>1||!CLEAR(world,0xa4)||!CLEAR(world,0xa5)||!CLEAR(gui,0xfe)||
    !CLEAR(gui,0x38f+slot)||!CLEAR(REF(gui,0x240),0x2c+slot))return "Closed - Cutscene, letterbox or world pause";
 // Mirror main player lookup (1cfd7d0) without falling back to another player.
 U mgr=REF(gui,8),id=field(mgr,0x20,4,~0u),a=REF(mgr,12),end=REF(mgr,16);
 if((int)id<0||!a||end<=a||end-a>64||(end-a)%4)return "Closed - Player list unavailable";
 for(;a<end;a+=4){
  U hero=REF(a,0);
  if(field(hero,0x28,4,~0u)!=id)continue;
  if(!REF(REF(hero,0x30),0)||!CLEAR(hero,0x21c)||!CLEAR(hero,0x21d))return "Closed - Hero unavailable or changing mode";
  // PlayerModes top (1cff470). 1 is the inferred ordinary play mode
  // installed after Hero setup at 1ce3ef3. Reject empty and transient modes.
  U head=REF(hero,0x210),top=REF(head,4);
  if(!top||top==head)return "Closed - no player mode";
  U mode=REF(top,8);
  if(mode==1)return NULL;
  static char reason[64];
  number(add(reason,"Closed - player mode "),mode);
  return reason;
 }
 return "Closed - no matching Hero";
}
static int playable(void){return !denyReason();}
#undef REF
#undef CLEAR
