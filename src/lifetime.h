// Steam 867695. Called only from the active recast branch.
// Match 01ED328C..01ED32A9, using the actual level and native tick rate.
static volatile U timerEvent;
static U elapsedBefore,remainingBefore,fullTicks;
static void W __attribute__((used,noinline)) renew(U *spell,U *actor){
 elapsedBefore=spell[10];remainingBefore=fullTicks=0;
 if(*(unsigned short*)((U8*)actor+0x98)!=override){
  // The replacement's native initialization subtracts elapsed spell time.
  spell[10]=0;timerEvent=1;return;
 }
 timerEvent=3;
 // Recall moves an existing entity. Validate CTCEffectOnDie in its live
 // component map, including type, owner, and active state. Cache no pointers.
 U start=actor[17],end=actor[18];
 if(!start||end<=start||end-start>8192||(end-start)%8)return;
 U *def=(U*)spell[3];U level=spell[9];
 if(!def||level>=4||!def[16])return;
 int rate=*(int*)(base+0x3015b50);
 float seconds=((float*)def[16])[level];
 if(rate<1||rate>1000||!(seconds>0&&seconds<=3600))return;
 volatile float ticks=seconds*rate;
 fullTicks=(U)ticks;
 if(!fullTicks)return;
 for(U k=0;k<(end-start)/4;k+=2){
  U *entry=(U*)start+k;
  if(entry[0]!=0x9b||!entry[1])continue;
  U *effect=(U*)entry[1];
  if(effect[0]!=(U)(base+0x2af431c)||effect[1]!=(U)actor||
     ((U8*)effect)[0x21]||(int)effect[5]<=0)return;
  remainingBefore=effect[5];
  if(effect[5]<=effect[6])spell[8]=spell[7];
  effect[5]=fullTicks;spell[10]=0;timerEvent=2;return;
 }
}
static void reportRenewal(void){
 U kind=timerEvent;if(!kind)return;
 timerEvent=0;
 char msg[192];char *p=add(msg,kind==1?"Switch, elapsed reset":kind==2?"Recall refreshed":"Recall kept native timer");
 p=number(add(p," | elapsed ticks "),elapsedBefore);
 if(kind==2){p=number(add(p," | previous ticks "),remainingBefore);number(add(p," | renewed ticks "),fullTicks);}
 WCHAR file[260];filename(file,"DLLMods\\SummonDuration.log",0);
 U n=0;while(msg[n])n++;writeFile(file,msg,n);
}
