"""Decode raw 16-bit N64 color buffers. No game data in this utility."""
import struct,zlib,sys
from pathlib import Path
def chunk(k,b):
 return struct.pack('>I',len(b))+k+b+struct.pack('>I',zlib.crc32(k+b))
def decode(data,slot=0):
 if len(data)!=460800 or slot not in range(3):raise ValueError('Expected a triple buffer')
 buf=data[slot*153600:(slot+1)*153600]
 rows=bytearray()
 for y in range(240):
  rows.append(0)
  for x in range(320):
   c=struct.unpack_from('<H',buf,(y*640+x*2)^2)[0]
   rows.extend(((c>>b)&31)*255//31 for b in (11,6,1))
 return bytes.fromhex('89504e470d0a1a0a')+chunk(b'IHDR',struct.pack('>IIBBBBB',320,240,8,2,0,0,0))+chunk(b'IDAT',zlib.compress(rows,9))+chunk(b'IEND',b'')
if __name__=='__main__':
 for name in sys.argv[1:]:
  p=Path(name);p.with_suffix('.png').write_bytes(decode(p.read_bytes()))
