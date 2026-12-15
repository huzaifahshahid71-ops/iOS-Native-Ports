"""Preserve the generated shader table while assembling the exact compressed bytes via .incbin."""
from pathlib import Path
import hashlib,re
root=Path(__file__).resolve().parent.parent
source=root/'generated/shader_cache.cpp'
out=root/'out/ios-shader-cache';out.mkdir(parents=True,exist_ok=True)
prefix=b'const uint8_t g_compressedSpirvCache[] = {'
with source.open('rb') as f,(out/'cache_table.cpp').open('wb') as cpp,(out/'spirv.bin').open('wb') as raw:
    found=False;count=0;digest=hashlib.sha256()
    while line:=f.readline(4096):
        if not line.startswith(prefix):
            cpp.write(line);continue
        assert not found;found=True
        data=line[len(prefix):]
        while True:
            end=data.find(b'}')
            if end>=0:
                values=data[:end].strip().rstrip(b',')
                if values:
                    chunk=bytes(map(int,values.split(b',')));raw.write(chunk);digest.update(chunk);count+=len(chunk)
                tail=data[end+1:];assert tail.startswith(b';');cpp.write(tail[1:])
                break
            sep=data.rfind(b',')
            if sep>=0:
                chunk=bytes(map(int,data[:sep].split(b',')));raw.write(chunk);digest.update(chunk);count+=len(chunk)
                data=data[sep+1:]
            more=f.read(4*1024*1024)
            if not more:raise ValueError('Unterminated shader cache')
            data+=more
    assert found
table=(out/'cache_table.cpp').read_text()
expected=int(re.search(r'g_spirvCacheCompressedSize = (\d+)',table).group(1))
assert count==expected
assert 'g_shaderCacheEntryCount = 14233;' in table
(out/'cache_blob.S').write_text('.section __DATA_CONST,__const\n.p2align 4\n.globl _g_compressedSpirvCache\n_g_compressedSpirvCache:\n.incbin "'+str(out/'spirv.bin')+'"\n')
print('Shader cache: exact bytes',count,'SHA256',digest.hexdigest())
