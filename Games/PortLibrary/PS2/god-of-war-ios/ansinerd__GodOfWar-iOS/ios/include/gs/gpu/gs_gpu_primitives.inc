// Shared primitive encoding and tile bins for the desktop and Metal rasterizers.
    uint32_t addState(const GSDrawState &state)
    {
        const GSContext &ctx = state.context;
        std::array<uint32_t, kStateWords> s{};
        s[SFbp] = ctx.frame.fbp << 5u;
        s[SFbw] = std::max<uint32_t>(ctx.frame.fbw, 1u);
        s[SFpsm] = ctx.frame.psm;
        s[SFbmsk] = ctx.frame.fbmsk;
        s[SZbp] = ctx.zbuf.zbp << 5u;
        s[SZpsm] = ctx.zbuf.psm;
        s[SZmask] = ctx.zbuf.zmask ? 1u : 0u;
        s[SScissorX] = static_cast<uint32_t>(ctx.scissor.x0) | (static_cast<uint32_t>(ctx.scissor.x1) << 16u);
        s[SScissorY] = static_cast<uint32_t>(ctx.scissor.y0) | (static_cast<uint32_t>(ctx.scissor.y1) << 16u);
        const uint32_t flags = (state.prim.iip ? FIip : 0u) | (state.prim.tme ? FTme : 0u) | (state.prim.fge ? FFge : 0u) |
                               (state.prim.abe ? FAbe : 0u) | (state.prim.fst ? FFst : 0u) | (state.pabe ? FPabe : 0u) |
                               (state.linearFilter ? FLinear : 0u) | ((state.colclamp & 1u) == 0u ? FWrap : 0u);
        s[SFlags] = flags;
        if (state.prim.tme)
        {
            s[STbp0] = ctx.tex0.tbp0;
            s[STbw] = ctx.tex0.tbw;
            s[STpsm] = ctx.tex0.psm;
            s[STexMode] = static_cast<uint32_t>(ctx.tex0.tcc) | (static_cast<uint32_t>(ctx.tex0.tfx) << 8u) |
                          (static_cast<uint32_t>(ctx.tex0.cpsm) << 16u) | (static_cast<uint32_t>(ctx.tex0.csm) << 24u);
            s[SCsa] = ctx.tex0.csa;
            s[STexSize] = static_cast<uint32_t>(state.textureWidth) | (static_cast<uint32_t>(state.textureHeight) << 16u);
            s[SClampLo] = static_cast<uint32_t>(ctx.clamp);
            s[SClampHi] = static_cast<uint32_t>(ctx.clamp >> 32u);
            s[STexa] = static_cast<uint32_t>(state.texa.ta0) | (state.texa.aem ? 0x100u : 0u) | (static_cast<uint32_t>(state.texa.ta1) << 16u);
            s[SClut] = clutSlot;
            s[SEpoch] = epoch;
        }
        s[SAlpha] = static_cast<uint32_t>(ctx.alpha);
        s[SAlphaFix] = static_cast<uint32_t>(ctx.alpha >> 32u);
        s[STest] = static_cast<uint32_t>(ctx.test);
        s[SFba] = static_cast<uint32_t>(ctx.fba);
        s[SFogCol] = static_cast<uint32_t>(state.fogR) | (static_cast<uint32_t>(state.fogG) << 8u) | (static_cast<uint32_t>(state.fogB) << 16u);
        if (stateCount != 0u && s == lastState)
            return stateCount - 1u;
        lastState = s;
        states.insert(states.end(), s.begin(), s.end());
        return stateCount++;
    }

    void binTriangle(uint32_t prim, const GSTriangleRaster &tri, int x0, int y0, int x1, int y1)
    {
        if (hwEnabled)
            return;
        const int tile = static_cast<int>(kTileSize);
        const int tx0 = x0 / tile;
        const int tx1 = x1 / tile;
        const int ty0 = y0 / tile;
        const int ty1 = y1 / tile;
        if ((tx1 - tx0) + (ty1 - ty0) < 2 || x0 < 0 || y0 < 0 || x1 > 2047 || y1 > 2047)
        {
            bin(prim, x0, y0, x1, y1);
            return;
        }
        for (int ty = ty0; ty <= ty1; ++ty)
        {
            const int64_t py0 = static_cast<int64_t>(std::max(y0, ty * tile)) * 16;
            const int64_t slack = scale > 1u ? 15 : 0; // samples up to 15/16 past the last pixel's corner
            const int64_t py1 = static_cast<int64_t>(std::min(y1, ty * tile + tile - 1)) * 16 + slack;
            for (int tx = tx0; tx <= tx1; ++tx)
            {
                const int64_t px0 = static_cast<int64_t>(std::max(x0, tx * tile)) * 16;
                const int64_t px1 = static_cast<int64_t>(std::min(x1, tx * tile + tile - 1)) * 16 + slack;
                bool outside = false;
                for (int i = 0; i < 3 && !outside; ++i)
                {
                    const int64_t e = tri.a[i] * (tri.a[i] > 0 ? px1 : px0) + tri.b[i] * (tri.b[i] > 0 ? py1 : py0) + tri.c[i];
                    outside = e + tri.bias[i] <= 0;
                }
                if (outside)
                    continue;
                const uint32_t index = static_cast<uint32_t>(ty) * kTileGrid + static_cast<uint32_t>(tx);
                std::vector<uint32_t> &b = bins[index];
                if (b.empty())
                    touched.push_back(index);
                b.push_back(prim);
            }
        }
    }

    void bin(uint32_t prim, int x0, int y0, int x1, int y1)
    {
        if (hwEnabled)
            return;
        binBox(prim, x0, y0, x1, y1);
    }

    void binBox(uint32_t prim, int x0, int y0, int x1, int y1)
    {
        const uint32_t tx0 = static_cast<uint32_t>(std::clamp(x0, 0, 2047)) / kTileSize;
        const uint32_t tx1 = static_cast<uint32_t>(std::clamp(x1, 0, 2047)) / kTileSize;
        const uint32_t ty0 = static_cast<uint32_t>(std::clamp(y0, 0, 2047)) / kTileSize;
        const uint32_t ty1 = static_cast<uint32_t>(std::clamp(y1, 0, 2047)) / kTileSize;
        for (uint32_t ty = ty0; ty <= ty1; ++ty)
            for (uint32_t tx = tx0; tx <= tx1; ++tx)
            {
                std::vector<uint32_t> &b = bins[ty * kTileGrid + tx];
                if (b.empty())
                    touched.push_back(ty * kTileGrid + tx);
                b.push_back(prim);
            }
    }

    uint32_t *newPrim(uint32_t type, uint32_t stateIndex)
    {
        const size_t offset = prims.size();
        prims.resize(offset + kPrimWords, 0u);
        prims[offset] = type | (stateIndex << 8u);
        ++primCount;
        return prims.data() + offset;
    }

    void addPoint(const GSDrawState &state, int x, int y, uint32_t z, const GSVertex &color, uint8_t fog)
    {
        const GSContext &ctx = state.context;
        if (x < ctx.scissor.x0 || x > ctx.scissor.x1 || y < ctx.scissor.y0 || y > ctx.scissor.y1)
            return;
        prepareTarget(state, x, y, x, y);
        const uint32_t s = addState(state);
        uint32_t *p = newPrim(PrimPoint, s);
        p[1] = static_cast<uint32_t>(x);
        p[2] = static_cast<uint32_t>(y);
        p[3] = z;
        p[4] = packColor(color);
        p[5] = fog;
        bin(primCount - 1u, x, y, x, y);
    }

    void addSprite(const GSPrimitiveBatch &batch)
    {
        const GSDrawState &state = batch.state;
        const GSVertex &v0 = batch.vertices[0];
        const GSVertex &v1 = batch.vertices[1];
        const auto &ctx = state.context;
        const GSSpriteAxis axisX = gsSpriteAxis(v0.x, v1.x, static_cast<float>(ctx.xyoffset.ofx) / 16.0f);
        const GSSpriteAxis axisY = gsSpriteAxis(v0.y, v1.y, static_cast<float>(ctx.xyoffset.ofy) / 16.0f);
        const int unclippedX0 = axisX.first;
        const int unclippedY0 = axisY.first;
        const int unclippedX1 = axisX.last;
        const int unclippedY1 = axisY.last;
        if (unclippedX1 < unclippedX0 || unclippedY1 < unclippedY0)
            return;
        if (unclippedX1 < ctx.scissor.x0 || unclippedX0 > ctx.scissor.x1 || unclippedY1 < ctx.scissor.y0 || unclippedY0 > ctx.scissor.y1)
            return;
        const int drawX0 = clampInt(unclippedX0, ctx.scissor.x0, ctx.scissor.x1);
        const int drawY0 = clampInt(unclippedY0, ctx.scissor.y0, ctx.scissor.y1);
        const int drawX1 = clampInt(unclippedX1, ctx.scissor.x0, ctx.scissor.x1);
        const int drawY1 = clampInt(unclippedY1, ctx.scissor.y0, ctx.scissor.y1);

        int texMinU = 0, texMinV = 0, texMaxU = -1, texMaxV = -1;
        if (state.prim.tme && state.prim.fst)
        {
            const float u0s = static_cast<float>(v0.u) / 16.0f;
            const float v0s = static_cast<float>(v0.v) / 16.0f;
            const float u1s = static_cast<float>(v1.u) / 16.0f;
            const float v1s = static_cast<float>(v1.v) / 16.0f;
            texMinU = static_cast<int>(std::floor(std::min(u0s, u1s))) - 1;
            texMaxU = static_cast<int>(std::ceil(std::max(u0s, u1s))) + 1;
            texMinV = static_cast<int>(std::floor(std::min(v0s, v1s))) - 1;
            texMaxV = static_cast<int>(std::ceil(std::max(v0s, v1s))) + 1;
        }
        prepareTarget(state, drawX0, drawY0, drawX1, drawY1, texMinU, texMinV, texMaxU, texMaxV);
        const uint32_t s = addState(state);
        uint32_t *p = newPrim(PrimSprite, s);
        p[1] = static_cast<uint32_t>(drawX0) | (static_cast<uint32_t>(drawX1) << 16u);
        p[2] = static_cast<uint32_t>(drawY0) | (static_cast<uint32_t>(drawY1) << 16u);
        p[3] = fbits(axisX.origin);
        p[4] = fbits(axisY.origin);
        p[5] = fbits(axisX.scale);
        p[6] = fbits(axisY.scale);
        if (state.prim.tme)
        {
            float u0f, v0f, u1f, v1f;
            if (state.prim.fst)
            {
                u0f = static_cast<float>(v0.u) / 16.0f;
                v0f = static_cast<float>(v0.v) / 16.0f;
                u1f = static_cast<float>(v1.u) / 16.0f;
                v1f = static_cast<float>(v1.v) / 16.0f;
            }
            else
            {
                const float q0 = fabsQ(v0.q);
                const float q1 = fabsQ(v1.q);
                u0f = (v0.s / q0) * static_cast<float>(state.textureWidth);
                v0f = (v0.t / q0) * static_cast<float>(state.textureHeight);
                u1f = (v1.s / q1) * static_cast<float>(state.textureWidth);
                v1f = (v1.t / q1) * static_cast<float>(state.textureHeight);
            }
            p[7] = fbits(u0f);
            p[8] = fbits(v0f);
            p[9] = fbits(u1f);
            p[10] = fbits(v1f);
        }
        p[13] = static_cast<uint32_t>(v1.z);
        p[14] = packColor(v1);
        p[15] = v1.fog;
        bin(primCount - 1u, drawX0, drawY0, drawX1, drawY1);
    }

    void addTriangle(const GSPrimitiveBatch &batch)
    {
        const GSDrawState &state = batch.state;
        const GSVertex &v0 = batch.vertices[0];
        const GSVertex &v1 = batch.vertices[1];
        const GSVertex &v2 = batch.vertices[2];
        const auto &ctx = state.context;
        GSTriangleRaster tri;
        if (!gsTriangleSetup(v0.x, v0.y, v1.x, v1.y, v2.x, v2.y, ctx.xyoffset.ofx, ctx.xyoffset.ofy, tri, fastTriangleSetup))
            return;
        const int grow = scale > 1u ? 1 : 0; // samples of the pixel before the first covered one
        const int minX = std::max(tri.minX - grow, static_cast<int>(ctx.scissor.x0));
        const int maxX = std::min(tri.maxX, static_cast<int>(ctx.scissor.x1));
        const int minY = std::max(tri.minY - grow, static_cast<int>(ctx.scissor.y0));
        const int maxY = std::min(tri.maxY, static_cast<int>(ctx.scissor.y1));
        if (minX > maxX || minY > maxY)
            return;

        prepareTarget(state, minX, minY, maxX, maxY);
        const uint32_t s = addState(state);
        uint32_t *p = newPrim(PrimTriangle, s);
        p[1] = static_cast<uint32_t>(minX) | (static_cast<uint32_t>(maxX) << 16u);
        p[2] = static_cast<uint32_t>(minY) | (static_cast<uint32_t>(maxY) << 16u);
        for (uint32_t i = 0; i < 3u; ++i)
        {
            p[3u + i * 2u] = static_cast<uint32_t>(static_cast<int32_t>(tri.x[i]));
            p[4u + i * 2u] = static_cast<uint32_t>(static_cast<int32_t>(tri.y[i]));
        }
        p[9] = static_cast<uint32_t>(tri.winding);
        p[10] = fbits(static_cast<float>(tri.invArea));
        std::memcpy(p + 11, &v0.z, 8u);
        std::memcpy(p + 13, &v1.z, 8u);
        std::memcpy(p + 15, &v2.z, 8u);
        if (useDepthOffsets()) // Z for the shaders above 1x: whole base + float offsets (no double math per sample)
        {
            p[33] = static_cast<uint32_t>(std::clamp(std::floor(v0.z + 0.5), 0.0, 4294967295.0));
            p[34] = fbits(static_cast<float>(v1.z - v0.z));
            p[35] = fbits(static_cast<float>(v2.z - v0.z));
        }
        p[17] = packColor(v0);
        p[18] = packColor(v1);
        p[19] = packColor(v2);
        const GSVertex *vs[3] = {&v0, &v1, &v2};
        for (uint32_t i = 0; i < 3u; ++i)
        {
            p[20u + i * 3u] = fbits(vs[i]->s);
            p[21u + i * 3u] = fbits(vs[i]->t);
            p[22u + i * 3u] = fbits(vs[i]->q);
            p[29u + i] = static_cast<uint32_t>(vs[i]->u) | (static_cast<uint32_t>(vs[i]->v) << 16u);
        }
        p[32] = static_cast<uint32_t>(v0.fog) | (static_cast<uint32_t>(v1.fog) << 8u) | (static_cast<uint32_t>(v2.fog) << 16u);
        binTriangle(primCount - 1u, tri, minX, minY, maxX, maxY);
    }

    void addLine(const GSPrimitiveBatch &batch)
    {
        const GSDrawState &state = batch.state;
        const GSVertex &v0 = batch.vertices[0];
        const GSVertex &v1 = batch.vertices[1];
        const auto &ctx = state.context;
        const int ofx = ctx.xyoffset.ofx >> 4;
        const int ofy = ctx.xyoffset.ofy >> 4;
        int x0 = static_cast<int>(v0.x) - ofx;
        int y0 = static_cast<int>(v0.y) - ofy;
        const int x1 = static_cast<int>(v1.x) - ofx;
        const int y1 = static_cast<int>(v1.y) - ofy;
        const int dx = std::abs(x1 - x0);
        const int dy = -std::abs(y1 - y0);
        const int sx = (x0 < x1) ? 1 : -1;
        const int sy = (y0 < y1) ? 1 : -1;
        int err = dx + dy;
        int totalSteps = std::max(std::abs(x1 - x0), std::abs(y1 - y0));
        if (totalSteps == 0)
            totalSteps = 1;
        int step = 0;
        for (;;)
        {
            const float t = static_cast<float>(step) / static_cast<float>(totalSteps);
            GSVertex color = v1;
            if (state.prim.iip)
            {
                color.r = clampU8(static_cast<int>(v0.r + (v1.r - v0.r) * t));
                color.g = clampU8(static_cast<int>(v0.g + (v1.g - v0.g) * t));
                color.b = clampU8(static_cast<int>(v0.b + (v1.b - v0.b) * t));
                color.a = clampU8(static_cast<int>(v0.a + (v1.a - v0.a) * t));
            }
            const double z = (v0.z + (v1.z - v0.z) * t);
            const uint8_t fog = clampU8(static_cast<int>(v0.fog + (v1.fog - v0.fog) * t));
            addPoint(state, x0, y0, static_cast<uint32_t>(z), color, fog);
            if (x0 == x1 && y0 == y1)
                break;
            const int e2 = 2 * err;
            if (e2 >= dy)
            {
                err += dy;
                x0 += sx;
            }
            if (e2 <= dx)
            {
                err += dx;
                y0 += sy;
            }
            ++step;
        }
    }

