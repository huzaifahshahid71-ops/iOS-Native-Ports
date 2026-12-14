from pathlib import Path
import ctypes,struct,subprocess,tempfile,re
root=Path(__file__).resolve().parent.parent
lib=ctypes.CDLL(str(root/'out/host-tools/libxxhash.dylib'));lib.XXH3_64bits.argtypes=[ctypes.c_void_p,ctypes.c_size_t];lib.XXH3_64bits.restype=ctypes.c_uint64
logs=Path.home()/'Library/Containers/com.portlibrary.edgeoftime/Data/Library/Application Support/EdgeOfTime/logs'
missing=set()
for log in logs.glob('*.log'):
    missing.update(int(x,16) for x in re.findall(r'hash ([a-f0-9]{16}) is not in the shader cache',log.read_text(errors='replace')))
print('Missing shader hashes',len(missing),flush=True)
out=root/'out/missing-shaders-from-disc';out.mkdir(exist_ok=True)
found=set()
paths=list((root/'game-local').rglob('*.pkz'))
for i,p in enumerate(paths):
    with tempfile.TemporaryDirectory(dir=root/'out') as t:
        q=Path(t)/'unpacked.pak'
        subprocess.run([str(root/'out/pkz-host/pkztool'),'unpack',str(p),str(q)],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,check=True)
        raw=q.read_bytes()
    pos=0
    while True:
        off=raw.find(b'\x10\x2a\x11',pos)
        if off<0:break
        pos=off+1
        if off+36>len(raw):continue
        flags,vs,ps,fc,ct,dt,sh,r1,r2=struct.unpack_from('>9I',raw,off)
        if vs<36 or vs+ps>min(len(raw)-off,4*1024*1024) or sh>=vs:continue
        b=raw[off:off+vs+ps];h=lib.XXH3_64bits(b,len(b))
        if h in missing and h not in found:
            found.add(h);(out/f'{h:016x}.bin').write_bytes(b);print('MATCH',f'{h:016x}',p.name,'offset',off,'reserved',r1,r2,flush=True)
    if i%40==0: print('Scanned',i,'/',len(paths), 'matches',len(found),flush=True)
print('RESULT',len(found),'of',len(missing),flush=True)
