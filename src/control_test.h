// Same graph and offsets as control.h, using fixture addresses only.
static U guiData[256],manager[16],player[160],players[1],headNode[3],modeNode[3];
static U worldData[64],serviceData[24],travelData[32],pauseData[4],letterData[16];
static U busy,unplug,failSave,extraKey;
static char ini[128];static U iniLen;
static int busyNow(void){return busy;}
int ReadProcessMemory(HANDLE h,const void *a,void *d,U n,U *read){
 memcpy(d,a,n);*read=n;return 1;
}
int MoveFileExW(const WCHAR*a,const WCHAR*b,U flags){return !failSave;}
int ReadFile(HANDLE h,void *p,U n,U*k,void*a){
 assert(n>=iniLen);memcpy(p,ini,iniLen);*k=iniLen;return 1;
}
static void setupControl(void){
 *(U*)(memory+0x3232760)=(U)serviceData;
 serviceData[5]=(U)travelData;serviceData[16]=(U)pauseData;
 *(U*)(memory+0x322b3cc)=(U)guiData;
 guiData[1]=(U)worldData;guiData[2]=(U)manager;guiData[0x240/4]=(U)letterData;
 manager[3]=(U)players;manager[4]=(U)(players+1);players[0]=(U)player;
 player[12]=(U)players;player[0x210/4]=(U)headNode;headNode[1]=(U)modeNode;modeNode[2]=1;
}
