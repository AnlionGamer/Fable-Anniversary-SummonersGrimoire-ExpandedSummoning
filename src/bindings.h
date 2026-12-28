typedef struct {U kb,pad;} Binds;
static Binds binds={0x76,0xc0},pending;
static U settings,row,disarmed=1,deadline,captured,device,waitUp;
static const char *hint;
enum {LIST=1,LISTEN,PREVIEW};
static void cancelMenu(void){
 menu=settings=waitUp=0;last=~0u;disarmed=1;modalState(0);
}
static int chord(U b){return (b&binds.pad)==binds.pad;}
static U modifiers(void){return key(17)*256+key(16)*512+key(18)*1024;}
static int validKey(U v){
 U k=v&255;
 if(v>2047||((v&1024)&&(k==0x73||k=='P')))return 0;
 if(k=='W'||k=='A'||k=='S'||k=='D')return 0;
 return (k>='A'&&k<='Z')||(k>='0'&&k<='9')||(k>=113&&k<=123);
}
static int validPad(U v){
 // Keep navigation, Start/Back, A, B and Y available in all screens.
 U rest=v&(v-1);
 return v&&!(v&~0x43c0u)&&!(rest&(rest-1));
}
static void describe(char *s,U v,int controller){
 if(!controller){
  if(v&256)s=add(s,"Ctrl+");
  if(v&512)s=add(s,"Shift+");
  if(v&1024)s=add(s,"Alt+");
  v&=255;
  if(v>=112)number(add(s,"F"),v-111);
  else {*s++=v;*s=0;}
 }else{
  static const char *names[]={"L3","R3","LB","RB","X"};
  for(U i=0;i<5;i++)if(v&(i==4?16384:64<<i)){
   s=add(s,names[i]);v&=v-1;if(v)s=add(s," + ");
  }
 }
}
static void readBinds(void){
 WCHAR file[260];filename(file,"DLLMods\\SummonersGrimoire.ini",0);
 HANDLE h=CreateFileW(file,GENERIC_READ,1,NULL,3,128,NULL);
 if(h==INVALID_HANDLE_VALUE)return;
 char buf[128];U n=0;int ok=ReadFile(h,buf,sizeof buf,&n,NULL);CloseHandle(h);
 if(!ok||n>=sizeof buf)return;
 for(U i=0;i<n;){
  U start=i,v=0;while(i<n&&buf[i]!='\n')i++;
  U end=i++;if(end>start&&buf[end-1]=='\r')end--;
  const char *keys[]={"Keyboard=","Controller="};
  for(U j=0;j<2;j++){
   U a=start,k=0;
   while(a<end&&keys[j][k]&&buf[a]==keys[j][k]){a++;k++;}
   if(keys[j][k]||a==end)continue;
   while(a<end&&buf[a]>='0'&&buf[a]<='9'&&v<65536)v=v*10+buf[a++]-48;
   if(a!=end)continue;
   if(!j&&validKey(v))binds.kb=v;
   if(j&&validPad(v))binds.pad=v;
  }
 }
}
static int saveBinds(void){
 WCHAR file[260],tmp[260];char data[80];
 filename(file,"DLLMods\\SummonersGrimoire.ini",0);
 filename(tmp,"DLLMods\\SummonersGrimoire.ini.tmp",0);
 char *s=number(add(data,"[Controls]\r\nKeyboard="),pending.kb);
 s=add(number(add(s,"\r\nController="),pending.pad),"\r\n");
 if(!writeFile(tmp,data,s-data)||!MoveFileExW(tmp,file,9))return 0;
 binds=pending;return 1;
}
static U scanKeys(void){
 U v=0;
 for(U k=48;k<=123;k++)if((k<=57||(k>=65&&k<=90)||k>=112)&&key(k)){
  if(v)return ~0u;
  v=k;
 }
 return v;
}
static void controls(U hit,U now,U btn,U index){
 U k=scanKeys(),mods=modifiers();
 if(waitUp){
  if(settings==LISTEN&&((int)(GetTickCount()-deadline)>=0||(row&&index!=device))){
   settings=LIST;hint="Binding cancelled.";
  }
  if(!k&&!mods&&!btn&&!now)waitUp=0;
  return;
 }
 if(hit&16){settings=settings==LIST?0:LIST;hint=NULL;waitUp=1;return;}
 if(settings==LIST){
  if(hit&6){row=(row+((hit&2)?2:1))%3;hint=NULL;}
  if(!(hit&8))return;
  pending=binds;waitUp=1;hint=NULL;captured=0;device=index;
  if(row==2){pending=(Binds){118,192};settings=PREVIEW;return;}
  if(row&&index>=4){hint="Connect a controller first.";return;}
  settings=LISTEN;deadline=GetTickCount()+12000;return;
 }
 if(settings==PREVIEW){
  if(hit&8){hint=saveBinds()?"Saved.":"Save failed. Previous controls kept.";settings=LIST;waitUp=1;}
  return;
 }
 if((int)(GetTickCount()-deadline)>=0||(row&&index!=device)){
  settings=LIST;hint="Binding cancelled.";waitUp=1;return;
 }
 U v=row?btn:k?(k|mods):0;
 if(v){
  if(!row&&captured&&(captured&255)==k&&!(mods&~captured))return;
  if(!(row?validPad(v):validKey(v))||(!row&&captured&&v!=captured)||
     (row&&captured&&(v&captured)!=v&&(v&captured)!=captured)){
   settings=LIST;hint="Reserved or unsupported shortcut.";waitUp=1;return;
  }
  if(!row||!captured||(v&captured)==captured)captured=v;
 }else if(captured){
  if(row)pending.pad=captured;else pending.kb=captured;
  settings=PREVIEW;waitUp=1;
 }
}
