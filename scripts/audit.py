"""Offline integrity and evidence checks. Does not execute the game."""
from pathlib import Path
import hashlib, json,csv
root=Path(__file__).resolve().parents[1]
def check(ok,msg):
 if not ok:raise SystemExit('Check failed: '+msg)
def read(p):return json.loads(p.read_text())
count=0
for line in (root/'FILE_MANIFEST.sha256').read_text().splitlines():
 h,path=line.split('  ',1)
 f=(root/path).resolve()
 check(f.is_relative_to(root) and f.is_file() and hashlib.sha256(f.read_bytes()).hexdigest()==h,path)
 count+=1
out=root/'reports/testing'
rows=list(csv.DictReader((out/'Run_Ledger.csv').read_text().splitlines()))
check(len(set(r['ID'] for r in rows))==len(rows),'unique runs')
for row in rows:
 data=read(out/row['Evidence'])
 check(int(row['Raw_exit'])==data.get('raw_exit',data.get('exit')),'exit '+row['ID'])
for name in ['final-vs-reference','swing-vs-take','same-binary-controls','native-rebuild']:
 c=read(out/(name+'.json'))
 check(len(c['samples'])==c['total']==84,name)
 check(len(set(r['frame'] for r in c['samples']))==84,'indices')
 check(sum(r['equal'] for r in c['samples'])==c['equal'],'summary')
 for side in ['left','right']:
  run=c[side]
  record=read(out/('reference.json' if run=='local9' else run+'.json'))
  actual=record.get('artifacts',record.get('hashes',record.get('files')))
  for r in c['samples']:
   check((r['left']==r['right'])==r['equal'],'comparison')
   check(r[side]==actual['render%03d.bin'%r['frame']],run)
 if name=='final-vs-reference':
  check({32,840,900,1440}<={r['frame'] for r in c['samples'] if r['equal']},'visual anchors')
 if name=='swing-vs-take':
  check([r['frame'] for r in c['samples'] if not r['equal']]==[1920,1950,1980,2040,2070],'control pair')
for item in read(out/'captures.json').values():
 check(item['triple_sha256']==read(out/(item['run']+'.json'))['hashes']['render1950.bin'],'capture')
print('Verified',count,'files,',len(rows),'ledger entries and 4 comparisons of 84 samples.')
