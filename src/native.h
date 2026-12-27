#include "snapshot.h"
static volatile U loading;
static const char *event;
static void clearSession(void){
 override=bound=menu=until=restored=0;
 for(U i=0;i<CAP;i++)earned[i]=0;
 fresh(&book,WASP);cursor=WASP;
}
static void attach(U current){
 if(!legal(current)){override=bound=0;return;}
 if(!bound&&!restored)fresh(&book,current);
 grant(&book,current);bound=current;
 override=cursor=book.chosen;restored=1;
}
static void collect(void){
 for(U i=0;i<CAP;i++)if(earned[i]){
  earned[i]=0;
  if(bound&&grant(&book,i+FIRST))notify("Captured   /   ",i+FIRST);
 }
}
static void restore(const Book *saved,int state){
 clearSession();
 if(state==1){book=*saved;restored=1;}
 attach(*native);
 event=state==1?"Loaded embedded collection":state<0?"Invalid collection, native fallback":"No embedded collection, native fallback";
 if(state<0)notify("Invalid collection. Using saved summon.",0);
}
#define GAME __attribute__((thiscall))
typedef void (GAME *Operation)(U*,U*);
typedef void (GAME *WriteWord)(U*,U);
// The native chunk closer backfills its length after our append.
// Fable subsequently compresses and finalizes the save itself.
static WriteWord writeWord;
static Operation closeChunk,loadWorld;
static void GAME finishHeader(U *archive,U *chunk){
 if(archive[6]==3&&archive[10]&&!loading&&legal(*native)){
  if(bound!=*native)attach(*native);
  collect();
  U8 data[RECORD];encode(data,&book);
  event="Embedded collection in header buffer";
  for(U i=0;i<RECORD;i+=4)writeWord((U*)archive[10],unpack(data+i));
 }
 closeChunk(archive,chunk);
}
// Only the gameplay loader calls here. Previewing save thumbnails must
// never replace the live collection. Parent cursor is past HEADER.
static void GAME readWorld(U *world,U *archive){
 Book saved;int state=0;
 if(archive[6]==2&&archive[9]){
  U *reader=(U*)archive[9];U n=reader[1];
  if(n<=reader[2])state=decode(&saved,(const U8*)reader[6],n);
 }
 loading=1;override=0;
 loadWorld(world,archive);
 restore(&saved,state);loading=0;
}
#ifndef OFFLINE
static U resetNext LIVE;
static void LIVE __attribute__((noinline)) resetSession(void){
 clearSession();restored=0;
}
__attribute__((naked,used)) static void newGame(void){
 __asm__("pushfl; pushal; call _resetSession; popal; popfl; jmp *_resetNext");
}
#endif
