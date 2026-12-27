"""python3 src/audit.py game.bin names.bin 'Fable Anniversary.exe'"""
from pathlib import Path
import re,sys,struct,zlib,csv,hashlib,collections
p=Path(__file__).parent
game,names,exe=[Path(a).read_bytes() for a in sys.argv[1:]]
assert hashlib.sha256(exe).hexdigest()=='2a95eea3c2cce9b47ca0f454a605b6952216f5d25158efd12ba48b70130989f2'
assert game[5:9]==names[4:8]
def u(b,i):return struct.unpack_from('<I',b,i)[0]
def text(x):return names[x+20:names.index(0,x+20)].decode('ascii')
def typ(i):return text(u(game,13+i*12))
def label(i):return text(u(game,17+i*12))
def code(va,hexbytes):
 v=bytes.fromhex(hexbytes);off=va-0x400c00
 assert exe[off:off+len(v)]==v,hex(va)
code(0x1ed1fb0,'8b4810 f30f104228 0f2f4128 0f82f3000000')
code(0x1e9054c,'8d4628 50 e81bd8d6ff')
code(0x1ed32a9,'2b4528')
code(0x1ed3cc2,'ff4728')
code(0x1d85a21,'48 894614')
code(0x1d85900,'b89b000000')
assert u(exe,0x2ef431c-0x401000)==0x1d85960
src=(p/'mod.c').read_text()
a=src.split('static U8 original')[1].split('};')[0]
entries=[bytes(int(x,0) for x in l.split(',')) for l in re.findall(r'\{([0-9a-fx,]+)\}',a)]
rvas=[int(k,16) for k in src.split('offsets[]={')[1].split('}')[0].split(',')]
entries[2]+=struct.pack('<I',0x341fef0)
entries[4]=b'\x80\x3d'+struct.pack('<I',0x3627b28)+bytes(1)
assert len(entries)==len(rvas)==11
for offset,e in zip(rvas,entries):code(offset+0x400000,e.hex())
records=[]
for pos in range(185885,len(game)):
 if game[pos]!=120:continue
 try: block=zlib.decompress(game[pos:])
 except zlib.error:continue
 count=struct.unpack_from('<H',block)[0]//2
 offsets=struct.unpack_from('<%dH'%count,block)+(len(block),)
 assert offsets[0]==2*count and list(offsets)==sorted(offsets)
 records.extend(block[a:b] for a,b in zip(offsets,offsets[1:]))
assert len(records)==u(game,9)==15328
assert label(7485)=='SPECIAL_ABILITIES_SUMMON_SPELL_DEF_INSTANCE'
assert struct.unpack_from('<4f',records[7485],25)==(25,40,60,90)
assert u(records[7485],45)==u(game,17+12*1285)
order=[int(x) for x in re.findall(r'^  (\d+),',(p/'order.h').read_text(),re.M)]
tiers={int(i):int(t) for i,t in re.findall(r'\[(\d+)-FIRST\]=(\d+)',(p/'tiers.h').read_text())}
rows=[];eligible={};flags=collections.Counter()
for i,v in enumerate(records):
 if typ(i)!='CREATURE':
  assert b'\xe1\x8b\x81\x35' not in v
  continue
 refs=[r for k,r,_ in struct.iter_unpack('<III',v[5:5+12*v[3]]) if k==0x35818be1]
 assert len(refs)<=1
 rank=ref=None
 if refs:
  ref=refs[0];r=records[ref]
  assert typ(ref)=='CSummonableCreatureDef' and u(r,3)==0x090f98c7
  rank=struct.unpack_from('<f',r,7)[0]
 if i in tiers:assert struct.pack('<f',tiers[i]/100)==struct.pack('<f',rank)
 if rank is None:reason='No summon component'
 elif rank<0:reason='Negative rank'
 elif v[1]:reason='Base definition'
 elif rank<1:reason='Below starting rank'
 else:
  reason='Starter' if i==1285 else 'Candidate'
  eligible[i]=rank
 flags[reason]+=1
 rows.append([i,label(i),ref,None if rank is None else format(rank,'.6g'),v[1],tiers[i]/100 if i in tiers else '',reason])
assert len(rows)==517 and len(order)==len(tiers)==130
assert order==sorted(tiers,key=lambda i:(-tiers[i],i))
assert set(eligible)==set(order)-{1109,1110,1111,1296,1297,1298,1299}
assert len(eligible)==123
with open('CreatureAudit.csv','w',newline='') as f:
 w=csv.writer(f);w.writerow(['ID','Internal name','Summon def ID','Native rank','Base flag','0.9 rank','0.10 classification'])
 w.writerows(sorted(rows,key=lambda r:(-float(r[3] or '-999'),r[0])))
print('11 original sites verified, 130/130 ranks and order match, all candidates covered',flags)
