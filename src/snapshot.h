// FSC1 uses the frozen v1 order.h table. Changing that mapping requires
// a new version and retaining a decoder for v1.
enum { RECORD=28 };
_Static_assert(COUNT==130,"version the record before changing the table");
static U unpack(const U8 *p){
 return (U)p[0]|((U)p[1]<<8)|((U)p[2]<<16)|((U)p[3]<<24);
}
static void encode(U8 *out,const Book *b){
 for(U i=0;i<RECORD;i++)out[i]=0;
 out[0]='F';out[1]='S';out[2]='C';out[3]='1';
 out[4]=b->chosen;out[5]=b->chosen>>8;
 for(U i=0;i<COUNT;i++)if(b->known[order[i]-FIRST])out[6+i/8]|=1u<<(i%8);
 U check=sum(b);
 for(U i=0;i<4;i++)out[24+i]=check>>(8*i);
}
// Input is the entire decompressed buffer up through the HEADER chunk.
// No scanning into the following world stream or modification to the reader.
static int decode(Book *out,const U8 *h,U n){
 if(!h||n<11+RECORD||n>0x10000||unpack(h)!=0x44414548||
    h[4]!='E'||h[5]!='R'||h[6]||unpack(h+7)!=n-11)return 0;
 const U8 *p=h+n-RECORD;
 if(unpack(p)!=0x31435346)return 0;
 if(p[23]||(p[22]&0xfc))return -1;
 Book b={0};b.version=unpack(p);b.chosen=p[4]+256u*p[5];
 for(U i=0;i<COUNT;i++)b.known[order[i]-FIRST]=(p[6+i/8]>>(i%8))&1;
 b.check=unpack(p+24);
 if(!valid(&b))return -1;
 *out=b;return 1;
}
