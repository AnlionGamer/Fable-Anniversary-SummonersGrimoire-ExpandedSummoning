from pathlib import Path
import re
from decimal import Decimal
p=Path(__file__).parent
pairs=re.findall(r'(\d+), /\* ([\d.]+) \*/',(p/'order.h').read_text())
assert len(pairs)==130
(p/'tiers.h').write_text('static const unsigned short rank100[CAP]={\n'+''.join(' [%s-FIRST]=%d,\n'%(i,Decimal(v)*100) for i,v in pairs)+'};\n')
