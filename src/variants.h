// Only byte-identical full normal-mode definitions can share a random pool.
// Keep individual IDs in FSC1, including the selected variant.
static U twin(U id){
 switch(id){
 case 1112:return 1113;case 1113:return 1112;
 case 1211:return 1212;case 1212:return 1211;
 case 1213:return 1214;case 1214:return 1213;
 case 1231:return 1237;case 1237:return 1231;
 default:return 0;
 }
}
static int pooled(U id){U t=twin(id);return t&&book.known[t-FIRST];}
static U rng;
static U __attribute__((used,noinline)) spawnForm(void){
 U id=override;
 if(!id)return *native;
 if(pooled(id)){
  if(!rng)rng=GetTickCount()|1;
  rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;
  if(rng&1)id=twin(id);
  override=id;
 }
 return id;
}
#include "tiers.h"
static U tier(U id){return rank100[id-FIRST];}
static U group(U id){return creatures[id-FIRST].family;}
static int sameRow(U a,U b){return group(a)==group(b);}
static int sameChoice(U a,U b){return a==b||(b&&twin(a)==b);}
static int listed(U id){return book.known[id-FIRST]&&(!pooled(id)||id<twin(id));}
typedef struct {U ids[COUNT],count,index;} List;
static void rowsFor(List *l){
 l->count=l->index=0;
 for(U j=0;j<COUNT;j++){
  U id=order[j];if(!listed(id))continue;
  // The first known member encountered in order[] sets the row's position.
  // Showing a weaker form never moves its row or changes the equipped form.
  U k=0;
  while(k<l->count&&!sameRow(id,l->ids[k]))k++;
  if(k<l->count)continue;
  U display=sameRow(id,cursor)?cursor:sameRow(id,book.chosen)?book.chosen:id;
  if(display==cursor)l->index=l->count;
  l->ids[l->count++]=display;
 }
}
static U options(U id,U *ids,U *index){
 U n=0;*index=0;
 for(U j=0;j<COUNT;j++){
  U v=order[j];if(!listed(v)||!sameRow(id,v))continue;
  if(sameChoice(id,v))*index=n;
  ids[n++]=v;
 }
 return n;
}
static void moveCursor(int vertical,int step){
 List l;
 if(vertical)rowsFor(&l);
 else l.count=options(cursor,l.ids,&l.index);
 if(l.count<2)return;
 if(!vertical){
  if(step<0&&l.index)cursor=l.ids[l.index-1];
  if(step>0&&l.index+1<l.count)cursor=l.ids[l.index+1];
 }else cursor=l.ids[(l.index+(step>0?1:l.count-1))%l.count];
}
static void selectionInfo(char *out,U id){
 U ids[COUNT],idx,n=options(id,ids,&idx);
 char *p=out;
 if(pooled(id))p=add(p,"Random   ");
 U v=tier(id);p=number(add(p,"Rank "),v/100);
 if(v%100){p=number(add(p,"."),v/10%10);if(v%10)p=number(p,v%10);}
 if(n>1){
  p=number(add(p,idx?"  < ":"    "),idx+1);p=number(add(p,"/"),n);if(idx+1<n)add(p," >");
 }
}
