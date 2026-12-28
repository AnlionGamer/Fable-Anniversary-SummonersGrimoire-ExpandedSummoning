# Linux x86-64 offline menu/collection regression. No game process involved.
from pathlib import Path
import tempfile,subprocess,re,os
os.chdir(Path(__file__).resolve().parent)
s=Path('mod.c').read_text()
r=Path('runtime.h').read_text()
r=r[:r.index('// Defer')].replace('jmp *_simOriginal','jmp *_simOriginal(%rip)').replace('static U simOriginal','static unsigned long simOriginal')
r=re.sub(r"_(modal|pausedTicks|simOriginal)",r"\1",r)
code='''
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "core.h"
#undef NULL
#include "api.h"
static WCHAR path[260];
static U tick=1000,focus=1,buttons,keycode,depth,width=1280,height=720;
static U8 memory[0x3240000];
static char status[160];
#include "control_test.h"
short GetAsyncKeyState(int k){return (keycode==(U)k||extraKey==(U)k)?-1:0;}
HANDLE GetForegroundWindow(void){return (HANDLE)(long)focus;}
U GetWindowThreadProcessId(HANDLE h,U *pid){*pid=focus;return 1;}
U GetCurrentProcessId(void){return 1;}
U GetTickCount(void){return tick;}
int GetClientRect(HANDLE w,int *r){r[2]=width;r[3]=height;return 1;}
HANDLE CreateFileW(const WCHAR*p,U mode,U a,void*b,U c,U d,HANDLE e){return (HANDLE)1;}
int WriteFile(HANDLE h,const void*b,U n,U*k,void*p){
 if(n&&*(char*)b=='['){memcpy(ini,b,n);iniLen=n;}
 if(n>160){*k=n;return 1;}assert(n<160);memcpy(status,b,n);status[n]=0;
 *k=n;return 1;
}
int CloseHandle(HANDLE h){return 1;}
static void push(void){assert(!depth++);}
static void pop(void){assert(depth--==1);}
''' +s[s.index('static U8 *base'):s.index('// The original instruction')]+r+'''
#define OFFLINE
#include "input.h"
#include "native.h"
static U8 header[2048],early[2048];static U len,reader[8],archive[12],closes,loads;
static void word(U*w,U v){assert(len+4<=2048);memcpy(header+len,&v,4);len+=4;}
static void closeMock(U*a,U*c){U size=len-11;memcpy(header+7,&size,4);closes++;}
static void loadMock(U*a,U*c){assert(loading&&!override);loads++;}
static void saveMock(void){
 archive[6]=3;archive[10]=1;finishHeader(archive,0);
}
static void loadMockHeader(void){
 archive[6]=2;archive[9]=(U)reader;reader[6]=(U)header;reader[1]=len;reader[2]=len+20;
 readWorld(NULL,archive);
}
static U poll(U i,Pad*p){if(unplug)return 1;p->buttons=buttons;return 0;}
static short physical(int k){return (keycode==(U)k||extraKey==(U)k)?-1:0;}
static short (*hardware)(int)=physical;
static U rawPad(U i,Pad*p){p->packet=24;p->buttons=buttons;memset(p->rest,42,10);return 0;}
static const char *raw[40];static char copy[40][106];static U rows;
static int xx[40],yy[40],right[40];
static void draw(float x,float y,float a,float b,U c){
 assert(!rows&&x>=0&&y>=0&&a>x&&b>y&&a<=width&&b<=height);
}
static void text(float x,float y,U c,const char *p){
 int end=x+strlen(p)*10;
 assert(x>=0&&y>=0&&end<=width&&y+24<=height);
 for(U i=0;i<rows;i++)assert(y>=yy[i]+24||y+24<=yy[i]||x>=right[i]||end<=xx[i]);
 xx[rows]=x;yy[rows]=y;right[rows]=end;
 assert(rows<40&&strlen(p)<106);
 raw[rows]=p;strcpy(copy[rows++],p);
}
''' +s[s.index('static U closing;'):s.index('void LoaderMod_Shutdown')]+'''
static __attribute__((used)) U normal(void){return 7;}
static void step(U k,U b){
 buttons=b;keycode=k;LoaderMod_OnFrame();rows=0;LoaderMod_OnDrawUI();
 for(U j=0;j<rows;j++)assert(!strcmp(raw[j],copy[j]));
 assert(depth==modal);
 U answer;
 __asm__ volatile("call simulationGate":"=a"(answer)::"memory","cc");
 assert(answer==(modal?1:7));
}
int main(int argc,char **argv){
 writeWord=word;closeChunk=closeMock;loadWorld=loadMock;
 base=memory;active=1;U id=1156;native=&id;fresh(&book,WASP);
 static U spell[16],actor[60],effect[12],def[28],entries[4];
 static float durations[]={25,40,60,90};
 *(int*)(base+0x3015b50)=30;
 spell[3]=(U)def;def[16]=(U)durations;spell[7]=120;
 actor[17]=(U)entries;actor[18]=(U)(entries+4);entries[2]=0x9b;entries[3]=(U)effect;
 effect[0]=(U)(base+0x2af431c);effect[1]=(U)actor;effect[6]=30;
 *(unsigned short*)((U8*)actor+0x98)=1156;
 for(U lev=0;lev<4;lev++){
  spell[9]=lev;U total=30*durations[lev];override=1156;
  for(U age=0;age<total;age++){
   spell[10]=age;effect[5]=total-age;renew(spell,actor);
   assert(!spell[10]&&effect[5]==total&&timerEvent==2&&remainingBefore==total-age);
  }
  override=WASP;effect[5]=1;spell[10]=total-1;renew(spell,actor);
  assert(timerEvent==1&&!spell[10]&&effect[5]==1);
 }
 override=1156;effect[1]=0;spell[10]=300;renew(spell,actor);
 assert(timerEvent==3&&spell[10]==300&&effect[5]==1);timerEvent=0;override=0;
 U eligible=0;for(U i=0;i<65536;i++)eligible+=capturable(i);
 assert(eligible==123&&!capturable(1109)&&!capturable(1299)&&capturable(1284));
 puts("Four duration levels, active recalls, replacement, owner guard and capture filter passed");
 simOriginal=(unsigned long)normal;
 pushBlock=push;popBlock=pop;gameState=rawPad;pad=poll;rawRect=draw;label=text;
 physicalKey=&hardware;setupControl();
 step(0,0);Pad sample;
#include "actions_test.h"
 buttons=0x1000;gamePad(0,&sample);assert(sample.buttons==4096&&sample.rest[0]==42);
 buttons=192;gamePad(0,&sample);assert(!sample.buttons);
 step(0x76,0);assert(menu&&modal&&bound==id);
 buttons=0xffff;gamePad(0,&sample);assert(!sample.buttons&&sample.packet==24);
 for(int k=0;k<10;k++)assert(sample.rest[k]==0);
 assert(!strcmp(copy[3],"Twinblade Bandit Lieutenant")&&!strcmp(copy[5],"Wasp"));
 step(0,0);step(0,2);assert(cursor==WASP);step(0,0);
 step(0,4096);assert(modal&&!menu&&override==WASP);step(0,0);assert(!modal);
 buttons=4096;gamePad(0,&sample);assert(!sample.buttons);
 buttons=0;gamePad(0,&sample);buttons=4096;gamePad(0,&sample);assert(sample.buttons==4096);
 puts(status);assert(strstr(status,"steady"));
 for(int i=1;i<argc;i++){
  FILE *f=fopen(argv[i],"rb");assert(f);len=fread(header,1,sizeof header,f);fclose(f);
  U n=len;loadMockHeader();assert(override==1156&&!book.known[1228-FIRST]);
  saveMock();assert(len==n+RECORD);memcpy(early,header,len);
  capture(1228);step(0,0);assert(choose(&book,WASP));len=n;saveMock();
  capture(1211);step(0,0);loadMockHeader();
  assert(book.known[1228-FIRST]&&!book.known[1211-FIRST]&&override==WASP);
  for(U j=0;j<RECORD;j++){header[n+j]^=1;loadMockHeader();assert(override==1156&&!book.known[1228-FIRST]);header[n+j]^=1;}
  memcpy(header,early,len);loadMockHeader();assert(override==1156&&!book.known[1228-FIRST]);
  for(U j=0;j<COUNT;j++)grant(&book,order[j]);
  for(U j=0;j<COUNT;j++){
   assert(choose(&book,order[j]));len=n;saveMock();loadMockHeader();
   assert(override==order[j]&&valid(&book));
   for(U k=0;k<COUNT;k++)assert(book.known[order[k]-FIRST]);
  }
 }
 assert(closes&&loads);clearSession();id=WASP;step(0,0);
 assert(override==WASP&&!book.known[1156-FIRST]);
 step(0,192);step(0,0);assert(menu&&modal);
 step(0,32768);step(0,0);assert(menu&&bound==WASP&&settings);step(27,0);step(0,0);
 grant(&book,1156);grant(&book,1155);grant(&book,1149);
 assert(!strcmp(name(1283),"Green Wasp")&&tier(1283)==200);
 assert(!strcmp(name(1286),"Red Wasp") && tier(1286)==300);
 assert(!strcmp(name(1287),"Black Wasp") && tier(1287)==400);
 assert(!strcmp(name(1284),"Picnic Wasp") && !strcmp(name(1285),"Wasp"));
 assert(!strcmp(name(1228),"White Balverine")&&!strcmp(name(1229),"Frost Balverine"));
 assert(!strcmp(name(1278),"Wraith")&&!strcmp(name(1279),"Wraith (Chains)"));
 assert(!sameChoice(1278,1279)&&listed(1278)==listed(1279));
 cursor=1156;List partial;rowsFor(&partial);assert(partial.count==3&&partial.ids[0]==1156);
 moveCursor(0,-1);assert(cursor==1156);
 moveCursor(0,1);assert(cursor==1155);moveCursor(0,1);assert(cursor==1155);
 rowsFor(&partial);assert(partial.index==0&&book.chosen==WASP);
 grant(&book,1157);moveCursor(0,-1);assert(cursor==1156);moveCursor(0,-1);assert(cursor==1157);
 for(U j=0;j<COUNT;j++)grant(&book,order[j]);
 List l;rowsFor(&l);printf("%u rows for %u records\\n",l.count,COUNT);
 for(U j=0;j<COUNT;j++){
  cursor=order[j];step(0,0);rowsFor(&l);assert(l.ids[l.index]==cursor);
  U set[COUNT],k,n=options(cursor,set,&k);assert(n&&sameChoice(cursor,set[k]));
  char line[80];selectionInfo(line,cursor);assert(strlen(line)<=28&&strlen(name(cursor))<=30);
  U old=cursor;
  for(U a=1;a<n;a++)assert(tier(set[a-1])>=tier(set[a]));
  moveCursor(0,1);assert(sameChoice(cursor,set[k+1<n?k+1:k]));
  cursor=old;moveCursor(0,-1);assert(sameChoice(cursor,set[k?k-1:0]));
  cursor=old;
  U lastRank=~0u;
  for(U a=0;a<l.count;a++){
   U v[COUNT],pos;assert(options(l.ids[a],v,&pos));
   assert(tier(v[0])<=lastRank);lastRank=tier(v[0]);
   for(U b=0;b<a;b++)assert(!sameRow(l.ids[a],l.ids[b]));
  }
  if(twin(old)){
   override=old;U a=0,b=0;
   for(U q=0;q<80;q++){U x=spawnForm();a+=x==old;b+=x==twin(old);}
   assert(a&&b&&a+b==80);
   book.known[twin(old)-FIRST]=0;override=old;assert(spawnForm()==old);
   book.known[twin(old)-FIRST]=1;
  }
 }
 cursor=1157;step(39,0);assert(cursor==1160);step(0,0);
 step(0,4);assert(cursor==1157);step(0,0);
 cursor=WASP;
 for(width=640;width<=1920;width+=640){
 height=width==640?480:width*9/16;
 for(U j=0;j<l.count;j++){step(40,0);step(0,0);}
 assert(cursor==WASP);}
 memory[0x322ff54]++;step(0,8192);step(0,0);assert(!menu&&!modal&&strstr(status,"advanced"));
 step(0x76,0);focus=0;step(0,0);assert(!menu&&!modal);
 puts("Menu, save rollback, capture, persistence, pause branch and drawing checks passed");
}
'''
with tempfile.TemporaryDirectory() as d:
 subprocess.run(['gcc','-I.','-O2','-fshort-wchar','-fno-strict-aliasing','-no-pie','-fno-pie','-Wno-attributes','-Wno-pointer-to-int-cast','-Wno-int-to-pointer-cast','-x','c','-','-o',d+'/check'],input=code.encode(),check=True)
 import sys,zlib,struct
 fixtures=[b'HEADER'+bytes(1)+struct.pack('<I',64)+bytes(64)]
 for f in sys.argv[1:]:
  v=Path(f).read_bytes()
  h=zlib.decompress(v[60:])
  assert h[:7]==b'HEADER'+bytes(1) and len(h)==struct.unpack_from('<I',h,7)[0]+11
  fixtures.append(h)
 paths=[]
 for i,h in enumerate(fixtures):
  path=Path(d)/str(i);path.write_bytes(h);paths.append(str(path))
 subprocess.run([d+'/check',*paths],check=True)
 print(len(paths)-1,'real headers plus synthetic fixture')
