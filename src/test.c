#include "core.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
 Book a,b;
 fresh(&a,WASP);
 assert(valid(&a)&&!choose(&a,1228));
 assert(sizeof(Book)==440);
 for(U i=0;i<COUNT;i++){
  U id=order[i];fresh(&a,id);
  for(U k=FIRST;k<LIMIT;k++)assert(a.known[k-FIRST]==(k==WASP||k==id));
  assert(a.chosen==id&&valid(&a));
  fresh(&b,WASP);grant(&b,1211);choose(&b,1211);b.check=sum(&b);
  assert(reconcile(&b,id,&a)&&b.chosen==1211&&b.known[id-FIRST]&&valid(&b));
  assert(!reconcile(&b,1215,NULL));
  for(U j=0;j<COUNT;j++)grant(&b,order[j]);
  assert(browse(&b,id,1)==order[(i+1)%COUNT]);
  assert(browse(&b,id,-1)==order[(i+COUNT-1)%COUNT]);
 }
 fresh(&a,1157);grant(&a,1228);grant(&a,1211);
 assert(browse(&a,1211,1)==1228&&browse(&a,1228,1)==1157&&browse(&a,1157,1)==WASP);
 // Existing Hero save, then a weaker capture, reload and manual switch.
 fresh(&a,1156);
 assert(valid(&a)&&a.chosen==1156&&browse(&a,1156,1)==WASP&&browse(&a,WASP,1)==1156);
 assert(grant(&a,1296)&&a.chosen==1156&&browse(&a,WASP,1)==1296);
 assert(choose(&a,WASP));a.check=sum(&a);
 memcpy(&b,&a,sizeof b);
 assert(reconcile(&b,1156,NULL)&&b.chosen==WASP&&b.known[1156-FIRST]);
 assert(!b.known[1228-FIRST]&&!b.known[1211-FIRST]);
 int n=0;
 for(U id=0;id<65536;id++)if(legal(id)){
  printf("%u\n",id);n++;
  fresh(&a,id);assert(valid(&a)&&a.chosen==id);
  for(U victim=FIRST;victim<LIMIT;victim++){
   int changed=grant(&a,victim);
   assert(changed==(legal(victim)&&victim!=WASP&&victim!=id));
   assert(!grant(&a,victim)&&a.chosen==id);
  }
  a.check=sum(&a);assert(valid(&a));
  memcpy(&b,&a,sizeof b);assert(valid(&b));
  assert(choose(&a,1228)&&choose(&a,1296)&&choose(&a,WASP));
  assert(!choose(&a,1215)&&!choose(&a,1196)&&!choose(&a,0xffffffff));
  b.check++;assert(!valid(&b));
 }
 fresh(&a,1228);fresh(&b,WASP);grant(&a,1211);
 assert(a.chosen==1228&&!choose(&b,1211)&&!choose(&b,1228));
 fprintf(stderr,"%d distinct records tested\n",n);
}
