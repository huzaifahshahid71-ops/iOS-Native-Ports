# PCSX2 texture packs: how the format was worked out

This is the working notes for the PCSX2 pack reader in the runtime. The user-facing summary is in
the runtime's `README.md`; this file records what was measured, because the rule is unusual and
hard to rediscover.

## The filename

```
<TEX0Hash>-<CLUTHash>-r<region>-<bits>.dds      current
<TEX0Hash>-<CLUTHash>-<bits>.dds                older, no region
<TEX0Hash>-<bits>.dds                           older still, no palette
```

`<bits>` is PCSX2's packed `TextureName.bits`, low bits first:

```
PSM:6 | TW:4 | TH:4 | unused:1 | TA0:8 | AEM:1 | TA1:8
```

It is **not** TEX0's own layout: TW/TH sit six bits lower than in the register. Getting this wrong
makes every declared size wrong by a factor of two.

A region entry (`-r<hex>-`) is sized by the region, not by `1<<TW`. The packed value is four signed
16-bit bounds (minX, maxX, minY, maxY); the replacement is a whole multiple of the region's size.

## The hashes

Both are XXH3-64.

- `TEX0Hash` is taken over the texture's 256-byte GS blocks, visited in **block-coordinate
  row-major order**, each block's address coming from the GS swizzle.

  From PCSX2's `GSOffset::BNHelper`:

  ```
  m_baseBP  = bp + ((y >> (pageShiftY - 5)) & ~0x1f) * bwPg + ((x >> (pageShiftX - 5)) & ~0x1f)
  nextBlockX: m_bp += 32 for each page of blocks crossed in x
  nextBlockY: m_baseBP += 32 * bwPg for each page crossed in y
  value     = (m_bp + blockSwizzle(blkX, blkY)) % GS_MAX_BLOCKS
  ```

  So a page is 32 blocks, pages run row-major at the buffer width, and the block's place inside its
  page comes from the format's block table. That table is 8 wide x 4 tall for PSMCT32/PSMT8 and
  4 wide x 8 tall for PSMCT16/PSMT4.

  `bwPg` is the buffer width **in pages**: `tbw >> (pageShiftX - 6)`, so the shift is 1 when a page is
  128 pixels wide (PSMT8, PSMT4) and 0 when it is 64.

- `CLUTHash` is XXH3-64 over the palette's raw u32 entries straight out of memory: 64 bytes for a
  16-entry palette, 1024 for 256.

Block geometry, which is what makes the block walk meaningful:

| format | page px | block px | bits/px |
|---|---|---|---|
| PSMCT32 | 64x32 | 8x8 | 32 |
| PSMCT16 | 64x64 | 16x8 | 16 |
| PSMT8 | 128x64 | 16x16 | 8 |
| PSMT4 | 128x128 | 32x16 | 4 |

A block is always 256 bytes.

## Evidence

Checked against a real 50,461-file pack (4.67 GB, PSMT8 and PSMT4 only):

- every filename parses, every `.dds` decodes, every size is a whole multiple of its declared size
- in game, all 10 textures that had real content matched their pack entry, at the correct scale,
  and loaded as live replacements

## Things that cost time

- **Degenerate buffers look like matches.** XXH3 of an all-zero buffer of the right length appears
  in this pack as a legitimate filename. Every "match" has to be checked for real content. This
  produced several false confirmations before it was noticed.
- **A 32-bit variable silently truncates the hash.** The first runs compared half a hash and could
  never have matched.
- **`bp` is already a block index**, not a page index. Multiplying it by 32 pointed every read at
  the wrong memory.
- **`download()` writes at `memory + offset`**, so it needs the whole 4 MB buffer, not a slice.
- **Lookups keyed by address alone are wrong**: several textures take turns at one address, so the
  key has to include the format and size the setup carries.
- **A texture is drawn in the frame it is uploaded**, but the memory read happens at that frame's
  end, so a miss must not be cached until the lookup has actually run.

## Not handled

Multi-page textures (`dbw` wider than the texture needs) and PSMT4 palette variants. Both were
empty in every capture available, so they are untested rather than known-broken.
