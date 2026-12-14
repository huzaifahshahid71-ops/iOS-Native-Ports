"""Merge a separately compiled local SPIR-V cache into the existing cache.
All offsets are adjusted; ZSTD supports concatenated independent frames.
"""
from pathlib import Path
import re,sys,subprocess,shutil
root=Path(__file__).resolve().parent.parent
out=root/'out/ios-shader-cache'
extra=Path(sys.argv[1]).read_text()
def parse(s):
    rows=[[int(v.strip(),0) for v in m.split(',')] for m in re.findall(r'^\s*\{([^{}]+)\},\s*$',s,re.M)]
    layout=[int(x,0) for x in re.search(r'g_shaderVertexLayouts\[\]\s*=\s*\{([^}]+)\}',s).group(1).split(',') if x.strip()]
    vals={key:int(value) for key,value in re.findall(r'const size_t (\w+) = (\d+);',s)}
    assert len(rows)==vals['g_shaderCacheEntryCount']
    assert all(len(r)==23 for r in rows)
    return rows,layout,vals
table=(out/'cache_table.cpp').read_text()
rows,layout,vals=parse(table)
new,nlayout,nvals=parse(extra)
blob=bytes(int(x) for x in re.search(r'g_compressedSpirvCache\[\]\s*=\s*\{([^}]+)\}',extra).group(1).split(',') if x.strip())
assert len(blob)==nvals['g_spirvCacheCompressedSize']
assert len(set(r[0] for r in rows))==len(rows)
assert not set(r[0] for r in rows)&set(r[0] for r in new)
base=vals['g_spirvCacheDecompressedSize']
for r in new:
    for j in (3,13,17,21):r[j]+=base
    r[6]+=len(layout)
rows+=new;layout+=nlayout;rows.sort(key=lambda r:r[0])
compressed=(out/'spirv.bin').read_bytes()+blob
total=base+nvals['g_spirvCacheDecompressedSize']
for r in rows:
    for j in (3,13,17,21):assert r[j]+r[j+1]<=total
    assert r[6]+2*r[7]<=len(layout)
backup=root/'out/ios-shader-cache-initial'
if not backup.exists():shutil.copytree(out,backup)
tmp=out/'spirv.tmp';tmp.write_bytes(compressed)
subprocess.run(['zstd','-q','-t',str(tmp)],check=True)
p=subprocess.Popen(['zstd','-q','-d','-c',str(tmp)],stdout=subprocess.PIPE)
length=0
while b:=p.stdout.read(2**20):length+=len(b)
assert p.wait()==0 and length==total
newtable='#include "shader_cache.h"\nShaderCacheEntry g_shaderCacheEntries[] = {\n'+''.join('  { '+', '.join(map(str,r))+' },\n' for r in rows)+'};\nconst uint32_t g_shaderVertexLayouts[] = {'+','.join(map(str,layout))+'};\n'
newtable+=f'const size_t g_spirvCacheCompressedSize = {len(compressed)};\nconst size_t g_spirvCacheDecompressedSize = {total};\nconst size_t g_shaderCacheEntryCount = {len(rows)};\n'
(out/'cache_table.cpp').write_text(newtable);tmp.replace(out/'spirv.bin')
print('PASS: merged',len(new),'new shaders; total',len(rows),'decompressed bytes',total,'compressed bytes',len(compressed))
