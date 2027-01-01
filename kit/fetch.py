"""Fetch only the pinned toolchain inputs. The cartridge is never an argument."""
from pathlib import Path
import hashlib,subprocess,os,json
cache=Path(os.environ.get('PP6_CACHE','cache')).resolve()
cache.mkdir(parents=True,exist_ok=True)
for pin in json.loads(Path('kit/pins.json').read_text()):
 dest=Path("src")/pin["dest"];dest.mkdir(exist_ok=True,parents=True)
 if any(dest.iterdir()):raise RuntimeError('Use a clean destination: '+str(dest))
 name=dest.name if dest.name!='ref' else 'mupen'
 file=cache/(name+'.tgz')
 if not file.exists():
  url="https://codeload.github.com/{repo}/tar.gz/{commit}".format(**pin)
  subprocess.run(['curl','-fsSL','--retry','2','--max-time','120',url,'-o',str(file)],check=True)
 if hashlib.sha256(file.read_bytes()).hexdigest()!=pin['tar_sha256']:raise RuntimeError('Archive mismatch '+name)
 subprocess.run(['tar','xzf',str(file),'--strip-components=1','-C',str(dest)],check=True)
 print('VERIFIED',name,pin['commit'],flush=True)
