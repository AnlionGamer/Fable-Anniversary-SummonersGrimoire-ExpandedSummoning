static const U8 digest[32] = {
 0x2a,0x95,0xee,0xa3,0xc2,0xcc,0xe9,0xb4,0x7c,0xa0,0xf4,0x54,0xa6,0x05,0xb6,0x95,
 0x22,0x16,0xf5,0xd2,0x51,0x58,0xef,0xd1,0x2b,0xa4,0x8b,0x70,0x13,0x09,0x89,0xf2
};
static WCHAR path[MAX_PATH];
static U8 buffer[65536];
static volatile LONG once;
static int equal(const U8 *a,const U8 *b,unsigned n){
 for(unsigned i=0;i<n;i++) if(a[i]!=b[i]) return 0;
 return 1;
}
static int supported(void){
 HCRYPTPROV provider=0;
 HCRYPTHASH hash=0;
 HANDLE f=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,NULL,OPEN_EXISTING,FILE_FLAG_SEQUENTIAL_SCAN,NULL);
 if(f==INVALID_HANDLE_VALUE)return 0;
 U8 result[32]; DWORD size=32,got; int ok=0;
 if(GetFileSize(f,NULL)!=54301696)goto done;
 if(!CryptAcquireContextW(&provider,NULL,NULL,PROV_RSA_AES,CRYPT_VERIFYCONTEXT))goto done;
 if(!CryptCreateHash(provider,CALG_SHA_256,0,0,&hash))goto done;
 for(;;){
  if(!ReadFile(f,buffer,sizeof(buffer),&got,NULL))goto done;
  if(!got)break;
  if(!CryptHashData(hash,buffer,got,0))goto done;
 }
 ok=CryptGetHashParam(hash,HP_HASHVAL,result,&size,0)&&size==32&&equal(result,digest,32);
done:
 if(hash)CryptDestroyHash(hash);
 if(provider)CryptReleaseContext(provider,0);
 CloseHandle(f);
 return ok;
}
