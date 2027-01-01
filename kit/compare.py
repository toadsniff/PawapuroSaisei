"""Compare private captures by graphics task. Every sample covers all three buffers."""
import argparse,hashlib,json
from pathlib import Path
def compare(lhs,rhs):
 def snapshots(d):
  a={int(p.stem[6:]):p for p in d.glob("render*.bin")}
  if not a: raise ValueError('No samples in '+str(d))
  return a
 a=snapshots(lhs);b=snapshots(rhs)
 rows=[]
 for n in sorted(a.keys()|b.keys()):
  if n not in a or n not in b:raise ValueError('Missing sample '+str(n))
  x=a[n].read_bytes();y=b[n].read_bytes()
  if len(x)!=460800 or len(y)!=460800:raise ValueError('Bad sample length')
  rows.append(dict(frame=n,equal=x==y,left=hashlib.sha256(x).hexdigest(),right=hashlib.sha256(y).hexdigest()))
 return dict(left=lhs.name,right=rhs.name,total=len(rows),equal=sum(r['equal'] for r in rows),samples=rows)
if __name__=='__main__':
 parser=argparse.ArgumentParser()
 parser.add_argument('first',type=Path);parser.add_argument('second',type=Path)
 parser.add_argument('--require',type=int,nargs='*',default=[])
 args=parser.parse_args()
 result=compare(args.first,args.second)
 print(json.dumps(result,indent=1))
 if not set(args.require)<={r['frame'] for r in result['samples'] if r['equal']}:raise SystemExit(1)
