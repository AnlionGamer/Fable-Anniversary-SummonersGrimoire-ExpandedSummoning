typedef unsigned int U;
enum { WASP=1285, LIMIT=1537, FIRST=1109, CAP=LIMIT-FIRST };
#include "order.h"
static int legal(U id){
 if(id<FIRST||id>=LIMIT)return 0;
 for(U i=0;i<COUNT;i++)if(order[i]==id)return 1;
 return 0;
}
typedef struct { U version,chosen; unsigned char known[CAP]; U check; } Book;
static int grant(Book *b,U id){
 if(!legal(id)||b->known[id-FIRST])return 0;
 b->known[id-FIRST]=1;return 1;
}
static int choose(Book *b,U id){
 if(!legal(id)||!b->known[id-FIRST])return 0;
 b->chosen=id;return 1;
}
static U sum(const Book *b){
 U s=b->version^b->chosen;
 for(U i=0;i<CAP;i++)s=s*16777619u^b->known[i];
 return s;
}
static int valid(const Book *b){
 if(b->version!=0x31435346||!legal(b->chosen)||!b->known[b->chosen-FIRST]||
 !b->known[WASP-FIRST]||sum(b)!=b->check)return 0;
 for(U i=0;i<CAP;i++)if(b->known[i]>1||(b->known[i]&&!legal(i+FIRST)))return 0;
 return 1;
}
static void fresh(Book *b,U native){
 for(U i=0;i<CAP;i++)b->known[i]=0;
 b->version=0x31435346;grant(b,WASP);grant(b,native);
 b->chosen=legal(native)?native:WASP;
 b->check=sum(b);
}

// Keep the stored selection on an existing collection. Only new books
// default to the native summon. Do not infer an unlock from rank alone.
static inline int reconcile(Book *b,U current,const Book *pending){
 if(!legal(current)||!valid(b))return 0;
 grant(b,current);
 if(pending)for(U j=0;j<CAP;j++)if(pending->known[j])grant(b,j+FIRST);
 b->check=sum(b);
 return 1;
}
static inline U browse(const Book *b,U id,int step){
 U i=0;
 while(i<COUNT&&order[i]!=id)i++;
 if(i==COUNT)return b->chosen;
 for(U k=0;k<COUNT;k++){
  i=(i+(step>0?1:COUNT-1))%COUNT;
  if(b->known[order[i]-FIRST])return order[i];
 }
 return b->chosen;
}
