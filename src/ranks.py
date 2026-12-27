"""Reproduce the frozen FSC1 save bit order. Use audit.py for eligibility."""
import struct, sys, zlib
from pathlib import Path
data=Path(sys.argv[1]).read_bytes()
records=[]
for pos in range(185885,len(data)):
    if data[pos]!=120: continue
    try: block=zlib.decompress(data[pos:])
    except zlib.error: continue
    offsets=struct.unpack_from('<%dH'%(int.from_bytes(block[:2],'little')//2),block)
    records.extend(block[a:b] for a,b in zip(offsets,offsets[1:]+(len(block),)))
assert len(records)==15328
def name(i):return struct.unpack_from('<I',data,17+12*i)[0]
assert name(1285)==struct.unpack_from('<I',records[7485],45)[0]
ranks=[]
# Scan every entry of the same native type as the starting summon.
# Five out-of-catalog base definitions never had FSC1 bits.
legacy_excluded={263,276,280,281,282}
for i in range(len(records)):
    if data[13+i*12:17+i*12]!=data[13+1285*12:17+1285*12]: continue
    v=records[i]
    for key,ref,_ in struct.iter_unpack('<III',v[5:5+12*v[3]]):
        if key!=0x35818be1:continue
        assert records[ref][3:7]==bytes.fromhex('c7980f09')
        rank=struct.unpack_from('<f',records[ref],7)[0]
        if rank>=0:
            if i in legacy_excluded:
                assert v[1]==1
                continue
            ranks.append((-rank,i))
assert len(ranks)==130
print('/* Ordered by descending native summon rank. Equal ranks use record ID. */')
print('static const unsigned short order[] = {')
for neg,i in sorted(ranks):print('  %d, /* %g */'%(i,-neg))
print('};')
print('enum { COUNT=sizeof(order)/sizeof(*order) };')
# Pair every eligible ID with the offset of its names.bin entry and the
# next entry. Entries contain a four-byte prefix and a terminated name.
if len(sys.argv)>2:
    with open(sys.argv[2],"w") as f:
        print('static const struct {U at,next;} offsetsByID[CAP]={',file=f)
        for _,i in ranks:
            assert 9<name(i+1)-name(i)-5<50
            print(' [%d-FIRST]={%d,%d},'%(i,name(i),name(i+1)),file=f)
        print('};',file=f)
