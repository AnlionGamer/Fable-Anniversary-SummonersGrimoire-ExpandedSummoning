 loaderOpen=busyNow;
 buttons=192;gamePad(1,&sample);assert(sample.buttons==192);
 for(U v=0;v<65536;v++){
  if(validPad(v))assert(!(v&~0x43c0u)&&__builtin_popcount(v)<=2);
 }
 assert(!validKey(112)&&!validKey(1024+'P')&&!validKey(1024+115));
 assert(validKey(118)&&validKey(256+'K')&&!validPad(4096)&&!validPad(1));

 U8 *stops[]={memory+0x3227b28,memory+0x3231558,(U8*)worldData+0xa4,(U8*)worldData+0xa5,
  (U8*)travelData+0x58,(U8*)travelData+0x3c,(U8*)pauseData+4,(U8*)guiData+0xfe,
  (U8*)guiData+0x38f,(U8*)letterData+0x2c,(U8*)&busy,(U8*)&loading};
 for(U i=0;i<sizeof stops/sizeof *stops;i++){
  step(0,0);*stops[i]=1;buttons=192;gamePad(0,&sample);assert(sample.buttons==192);
  step(118,192);assert(!menu&&!modal);
  *stops[i]=0;step(118,192);assert(!menu);step(0,0);
  step(118,0);assert(menu&&modal);*stops[i]=1;step(0,0);assert(!menu&&!modal);*stops[i]=0;
 }
 for(U i=0;i<48;i++){modeNode[2]=i;assert(playable()==(i==1));}modeNode[2]=1;
 step(0,0);step(118,0);step(0,0);step(9,0);step(0,0);assert(settings==LIST);
 step(13,0);step(0,0);step(112,0);step(0,0);assert(settings==LIST);
 step(13,0);step(0,0);extraKey=17;step('K',0);extraKey=0;step(0,0);step(0,0);
 assert(settings==PREVIEW);step(13,0);step(0,0);assert(binds.kb==331);
 step(40,0);step(0,0);step(13,0);step(0,0);unplug=1;step(0,0);unplug=0;step(0,0);assert(settings==LIST);
 step(13,0);step(0,0);step(0,256);step(0,768);step(0,512);step(0,0);step(0,0);
 assert(settings==PREVIEW);step(0,4096);step(0,0);assert(binds.pad==768);
 binds=(Binds){118,192};readBinds();assert(binds.kb==331&&binds.pad==768);
 step(40,0);step(0,0);step(13,0);step(0,0);failSave=1;step(13,0);step(0,0);
 assert(binds.pad==768&&binds.kb==331);failSave=0;
 step(27,0);step(0,0);step(0,768);step(0,0);assert(!modal);
 step(118,192);assert(!menu);step(0,0);step('K',0);assert(!menu);step(0,0);
 extraKey=17;step('K',0);extraKey=0;step(0,0);assert(menu);
 step(9,0);step(0,0);step(13,0);step(0,0);tick+=13000;step(0,0);assert(settings==LIST);
 step(0,0);step(40,0);step(0,0);step(40,0);step(0,0);step(13,0);step(0,0);
 step(13,0);step(0,0);assert(binds.kb==118&&binds.pad==192);
 step(118,0);step(0,0);assert(!menu&&!modal);
 cancelMenu();binds=(Binds){118,192};step(0,0);
 puts("Native state fixtures, release lockout, remapping, timeout, disconnect and save failure passed");
