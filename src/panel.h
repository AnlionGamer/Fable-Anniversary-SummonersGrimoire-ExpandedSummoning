#define GOLD 0xfff3cc82u
#define PALE 0xfffff4deu
#define DIM  0xffc3d1d6u
#define EDGE 0xff91754cu
#define INK  0xff111c25u
typedef struct {char count[32],info[56],toast[104];} Lines;
static Lines frames[2];
static U frame;
// Loader_DrawRect accepts the two corners in client coordinates.
static void rect(int x,int y,int width,int height,U color){
 rawRect(x,y,x+width,y+height,color);
}
static void controlPanel(int w,int h,Lines *l){
 int x=(w-536)/2,y=(h-300)/2;
 Binds b=settings==PREVIEW?pending:binds;
 describe(l->count,b.kb,0);describe(l->info,b.pad,1);
 rect(0,0,w,h,0x9506090c);
 rect(x-2,y-2,540,304,EDGE);rect(x,y,536,300,INK);
 rect(x+16,y+54+row*44,504,40,0xff304f59);
 rect(x+20,y+191,496,1,EDGE);
 label(x+28,y+16,GOLD,"GRIMOIRE    /    CONTROLS");
 label(x+28,y+64,PALE,"Keyboard");label(x+262,y+64,GOLD,l->count);
 label(x+28,y+108,PALE,"Controller");label(x+262,y+108,GOLD,l->info);
 label(x+28,y+152,PALE,"Restore defaults");
 const char *a=hint?hint:"Choose a shortcut to change.";
 const char *bline="Enter / A  Choose        Esc / B  Back";
 if(settings==LISTEN){
  a=row?"Press one or two buttons, then release.":"Press a letter, number or F2-F12.";
  bline=row?"L3   R3   LB   RB   X":"Optional modifiers   Ctrl   Shift   Alt";
 }else if(settings==PREVIEW){
  a="Check for conflicts with game controls.";
  bline="Enter / A  Save          Esc / B  Cancel";
 }
 label(x+28,y+204,PALE,a);label(x+28,y+235,DIM,bline);
 if(settings==LISTEN)label(x+28,y+266,GOLD,"Esc / B  Cancel");
}
static void panel(int w,int h){
 Lines *l=&frames[frame++&1];
 int x=(w-536)/2;
 if(!menu){
  if(until&&(int)(until-GetTickCount())>0){
   add(l->toast,message);
   rect(x,h-84,536,44,INK);rect(x,h-84,4,44,GOLD);
   label(x+18,h-73,PALE,l->toast);
  }else until=0;
  return;
 }
 if(settings){controlPanel(w,h,l);return;}
 List list;rowsFor(&list);
 U *ids=list.ids,count=list.count,index=list.index;
 U rows=count<7?count:7,start=index>3?index-3:0;
 if(start+rows>count)start=count-rows;
 int height=122+rows*44,y=(h-height)/2;
 int top=y+60+(index-start)*44;
 rect(0,0,w,h,0x9506090c);
 rect(x-2,y-2,540,height+4,EDGE);rect(x,y,536,height,INK);
 rect(x+20,y+49,496,1,EDGE);rect(x+20,y+height-53,496,1,EDGE);
 rect(x+14,top,508,40,0xff304f59);rect(x+14,top,4,40,GOLD);
 label(x+28,y+15,GOLD,"GRIMOIRE");
 number(add(number(l->count,index+1)," / "),count);
 label(x+420,y+15,DIM,l->count);
 selectionInfo(l->info,cursor);label(x+133,y+15,PALE,l->info);
 for(U j=0;j<rows;j++){
  U id=ids[start+j];int line=y+70+j*44;
  label(x+32,line,id==cursor?PALE:DIM,name(id));
  if(sameChoice(id,book.chosen))label(x+412,line,GOLD,"Equipped");
 }
 label(x+28,y+height-37,DIM,"Tab / Y  Controls");
 label(x+212,y+height-37,PALE,"Enter / A  Equip");
 label(x+390,y+height-37,DIM,"Esc / B  Back");
}
void LoaderMod_OnDrawUI(void){
 if(!active||(!menu&&!until))return;
 int bounds[4]={0,0,1280,720};
 if(!GetClientRect(GetForegroundWindow(),bounds)||bounds[2]<540||bounds[3]<434)return;
 panel(bounds[2],bounds[3]);
}
