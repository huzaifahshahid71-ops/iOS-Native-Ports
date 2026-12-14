#!/usr/bin/env python3
"""Prepare indexed compressed SPIR-V blocks and precomputed canonical hashes.
Avoid retaining a 522 MiB decompression buffer on iOS.
"""
from pathlib import Path
import re,ctypes,subprocess,tempfile,mmap,hashlib,shutil
root=Path(__file__).resolve().parent.parent
out=root/'out/ios-shader-cache'
backup=root/'out/ios-shader-cache-prechunk'
if not backup.exists():shutil.copytree(out,backup)
s=(backup/'cache_table.cpp').read_text()
rows=[[int(v.strip(),0) for v in r.split(',')] for r in re.findall(r'^\s*\{([^{}]+)\},\s*$',s,re.M)]
total=int(re.search(r'g_spirvCacheDecompressedSize = (\d+)',s)[1])
assert len(rows)==14398 and all(len(r)==23 for r in rows)
z=ctypes.CDLL('/opt/homebrew/lib/libzstd.dylib')
z.ZSTD_compressBound.argtypes=[ctypes.c_size_t];z.ZSTD_compressBound.restype=ctypes.c_size_t
z.ZSTD_compress.argtypes=[ctypes.c_void_p,ctypes.c_size_t,ctypes.c_void_p,ctypes.c_size_t,ctypes.c_int];z.ZSTD_compress.restype=ctypes.c_size_t
z.ZSTD_decompress.argtypes=[ctypes.c_void_p,ctypes.c_size_t,ctypes.c_void_p,ctypes.c_size_t];z.ZSTD_decompress.restype=ctypes.c_size_t
z.ZSTD_isError.argtypes=[ctypes.c_size_t];z.ZSTD_isError.restype=ctypes.c_uint
x=ctypes.CDLL(str(root/'out/host-tools/libxxhash.dylib'))
x.XXH3_64bits.argtypes=[ctypes.c_void_p,ctypes.c_size_t];x.XXH3_64bits.restype=ctypes.c_uint64
block=256*1024
with tempfile.TemporaryDirectory(dir=root/'out') as d:
    raw=Path(d)/'raw'
    subprocess.run(['zstd','-q','-d',str(backup/'spirv.bin'),'-o',str(raw)],check=True)
    assert raw.stat().st_size==total
    offsets=[0];canons=[];seen={}
    packed=out/'spirv.chunked.tmp'
    with raw.open('rb') as f,mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as m,packed.open('wb') as dest:
        for offset in range(0,total,block):
            data=m[offset:offset+block]; buf=ctypes.create_string_buffer(z.ZSTD_compressBound(len(data)))
            size=z.ZSTD_compress(buf,len(buf),data,len(data),5)
            assert not z.ZSTD_isError(size)
            chk=ctypes.create_string_buffer(len(data))
            got=z.ZSTD_decompress(chk,len(data),buf,size)
            assert got==len(data) and chk.raw==data
            dest.write(buf.raw[:size]);offsets.append(offsets[-1]+size)
        for r in rows:
            offset,size=r[3:5]
            assert offset+size<=total
            for j in (13,17,21):assert r[j]+r[j+1]<=total
            h=x.XXH3_64bits(m[offset:offset+size],size) if size else r[0]
            canons.append(seen.setdefault(h,r[0]))
    assert offsets[-1]==packed.stat().st_size
    s=re.sub(r'g_spirvCacheCompressedSize = \d+',f'g_spirvCacheCompressedSize = {offsets[-1]}',s)
    s+='\nextern const uint32_t g_eotShaderChunkOffsets[];\nconst uint32_t g_eotShaderChunkOffsets[] = {'+','.join(map(str,offsets))+'};\n'
    s+='extern const uint64_t g_eotShaderCanonical[];\nconst uint64_t g_eotShaderCanonical[] = {'+','.join(str(c)+'ULL' for c in canons)+'};\n'
    s+='extern const size_t g_eotShaderChunkCount;\nconst size_t g_eotShaderChunkCount = '+str(len(offsets)-1)+';\n'
    (out/'cache_table.cpp').write_text(s)
    packed.replace(out/'spirv.bin')
print('Verified all blocks byte-for-byte:',len(offsets)-1,'blocks; raw',total,'compressed',offsets[-1],'canonical',len(seen))
