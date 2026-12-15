"""Synthetic test archives: no game code or assets."""
from pathlib import Path
import struct, subprocess, tempfile, hashlib
exe=Path(__file__).resolve().parents[2]/'build/wua-check'
def make(path,base='000500001010f800_v16',bad=False,missing=False,version=16,wrongmeta=False):
    names=bytearray(b'\0')
    def nm(s):
        off=len(names); data=s.encode();names.append(len(data));names.extend(data);return off
    def d(s,start,count):return struct.pack('>IIII',nm(s) if s else 0x7fffffff,start,count,0)
    def f(s,at,size):return struct.pack('>IIII',nm(s)|0x80000000,at,size,0)
    payload=b'SYNTHETIC_RPX'
    title='000500001010F700' if wrongmeta else '000500001010F800'
    meta=f'<menu><title_id>{title}</title_id><title_version>{version}</title_version><product_code>WUP-P-AKNP</product_code><region>00000004</region></menu>'.encode()
    app=f'<app><title_id>{title}</title_id><title_version>{version:04x}</title_version></app>'.encode()
    data=(payload+app+meta).ljust(65536,b'\0')
    offsets=struct.pack('>Q16H',0,65535,*([0]*15))
    nodes=b''.join([d('',1,1),d(base,2,3),d('code',5,2),d('content',7,1),d('meta',8,0 if missing else 1),f('Tekken.rpx',0,len(payload)),f('app.xml',len(payload),len(app)),d('hdd',9,0),f('meta.xml',len(payload)+len(app),len(meta))])
    sections=[data,offsets,bytes(names),nodes,b'',b'']
    pos=0;pairs=[]
    for section in sections:pairs.append((pos,len(section)));pos+=len(section)
    if bad:pairs[1]=(pos+100,40)
    footer=b''.join(struct.pack('>QQ',a,b) for a,b in pairs)+bytes(32)+struct.pack('>QII',pos+144,0x61bf3a01,0x169f52d6)
    path.write_bytes(b''.join(sections)+footer)
def check(path, expected):
    p=subprocess.run([str(exe),str(path)],capture_output=True,text=True)
    print(path.name,p.returncode,p.stdout.strip())
    assert p.returncode==1 and expected in p.stdout,(expected,p.stdout,p.stderr)
with tempfile.TemporaryDirectory() as tmp:
    root=Path(tmp)
    for name,kwargs,expected in [
        ('correct-region.wua',{},'Executable revision mismatch'),
        ('merged.wua',{'base':'0000000000000000_v0'},'Executable revision mismatch'),
        ('wrong-region.wua',{'base':'000500001010F700_v16'},'Not the required European title ID'),
        ('wrong-version.wua',{'version':0},'Embedded metadata does not match update v16'),
        ('wrong-metadata.wua',{'base':'0000000000000000_v0','wrongmeta':True},'Embedded metadata does not match Tekken Europe'),
        ('corrupt.wua',{'bad':True},'Archive section outside file'),
        ('missing-meta.wua',{'missing':True},'Required game content/meta missing'),
    ]:
        p=root/name;make(p,**kwargs);check(p,expected)
print('PASS: 7 synthetic WUA rejection tests')
