"""Run locally. Generated frames, saves, reference and generated code are private."""
import argparse,os,subprocess,datetime as dt,hashlib,json,sys,uuid,re
from pathlib import Path as P
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
parser=argparse.ArgumentParser()
parser.add_argument('rom',type=P)
parser.add_argument('route',choices=['exhibition','take','manual','intro'],default='exhibition',nargs='?')
parser.add_argument('--reference',action='store_true')
parser.add_argument('--view',action='store_true')
parser.add_argument('--end',type=int)
o=parser.parse_args()
rom=o.rom.resolve()
if sha(rom)!='a1bfce91126b3792567a1d1a66c40e08e7eabc3d0ccce2920253118d9ac0be8f':sys.exit('Select the original game 6 Japanese rev 0 big-endian image.')
root=P.cwd()
if o.reference and (o.view or o.route=='manual'):sys.exit('Use headless scripted reference input')
if o.route=='manual':o.view=True
end=o.end if o.end else {'manual':10000,'intro':32}.get(o.route,2440)
if end<1 or end>10000:sys.exit('Invalid graphics count')
env=os.environ.copy()
env.pop('PP6_VIEW',None)
if o.view:env['PP6_VIEW']='1'
env['PP6_END']=str(end)
env['PP6_INPUT']=P('kit',o.route+'.txt').read_text().strip() if o.route in ('exhibition','take') else ''
now=dt.datetime.now(dt.timezone.utc)
rid=now.strftime('RUN-%Y%m%dT%H%M%SZ-')+uuid.uuid4().hex[:8]
out=root/'private'/rid
out.mkdir(parents=True)
exe=root/('src/ref/projects/unix/libmupen64plus.so.2' if o.reference else 'test/native')
cmd=[sys.executable,root/'kit/capture.py',exe,root/'src/ref/data',rom] if o.reference else [exe,rom,'1']
print(rid,flush=True)
with (out/'stdout.log').open('wb') as log:
 try:code=subprocess.run(cmd,cwd=out,stdout=log,stderr=subprocess.STDOUT,timeout=max(90,120+end*0.30),env=env).returncode
 except subprocess.TimeoutExpired:code=124
log=(out/'stdout.log').read_text(errors='replace')
rdp=[int(i) for i in re.findall(r'^RDP (\d+) ',log,re.M)]
hashes={f.name:sha(f) for f in sorted(out.iterdir()) if f.is_file()}
complete=code==0 and rdp==list(range(1,end+1)) and f'render{end:03}.bin' in hashes
if not o.reference:complete=complete and 'DONE' in log and 'MASK 1' in log
if o.view:complete=complete and 'PRESENT ' in log
summary=dict(run=rid,utc=now.isoformat(),route=o.route,reference=o.reference,viewer=o.view,cutoff=end,rom_sha256=sha(rom),executable=sha(exe),inputs=env['PP6_INPUT'],raw_exit=code,completed=complete,rendered=len(rdp),artifacts=hashes)
(out/'run.json').write_text(json.dumps(summary,indent=2))
print('Completed',complete,'Raw exit',code,'Graphics submissions',len(rdp))
if code==0 and o.route=='manual' and 'CLOSED' in log:sys.exit(0)
if not complete:print(log[-500:]);sys.exit(1)
