#include "render3d/infantry_atlas.hpp"

#include "game/world.hpp"
#include "render/frame_probe.hpp"
#include "render/lighting.hpp"
#include "render/map_renderer.hpp"
#include "render/mod_art.hpp"
#include "render/side_colour.hpp"
#include "render3d/gpu.hpp"
#include "render3d/lights.hpp"
#include "render3d/shader_blobs.hpp"

#include <algorithm>
#include <cmath>

namespace d2k::render3d {
namespace {
constexpr auto kColour = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
constexpr int kEmperorHouse = 3;  // Side::house of the Emperor (the lion barracks)

SDL_GPUTexture* target(SDL_GPUDevice* dev, int w, int h, SDL_GPUTextureFormat format, SDL_GPUTextureUsageFlags usage,
                       SDL_GPUSampleCount samples = SDL_GPU_SAMPLECOUNT_1) {
    SDL_GPUTextureCreateInfo ci{};
    ci.type = SDL_GPU_TEXTURETYPE_2D;
    ci.format = format;
    ci.usage = usage;
    ci.width = Uint32(w);
    ci.height = Uint32(h);
    ci.layer_count_or_depth = 1;
    ci.num_levels = 1;
    ci.sample_count = samples;
    return SDL_CreateGPUTexture(dev, &ci);
}
}  // namespace

std::unique_ptr<InfantryAtlas> InfantryAtlas::create(SDL_Renderer* renderer, const formats::Templates& t,
                                                     const formats::HouseColours& colours, const render::ModArt& mod,
                                                     const std::string& pack, int samples) {
    SDL_GPUDevice* dev = gpuDeviceOf(renderer);
    if (!dev || !deviceHasShaders(dev)) return {};
    std::unique_ptr<InfantryAtlas> p(new InfantryAtlas(renderer, dev, t, colours));
    if (!p->init(mod, pack, samples)) return {};
    return p;
}

InfantryAtlas::InfantryAtlas(SDL_Renderer* r, SDL_GPUDevice* dev, const formats::Templates& t,
                             const formats::HouseColours& colours)
    : renderer_(r), dev_(dev), models_(t, colours) {}

InfantryAtlas::~InfantryAtlas() {
    freeTargets();
    if (comparison_) SDL_ReleaseGPUSampler(dev_, comparison_);
    if (dummyShadow_) SDL_ReleaseGPUTexture(dev_, dummyShadow_);
}

bool InfantryAtlas::init(const render::ModArt& mod, const std::string& pack, int samples) {
    const auto usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
    for (auto format : {SDL_GPU_TEXTUREFORMAT_D32_FLOAT, SDL_GPU_TEXTUREFORMAT_D16_UNORM})
        if (SDL_GPUTextureSupportsFormat(dev_, format, SDL_GPU_TEXTURETYPE_2D, usage)) {
            depthFormat_ = format;
            break;
        }
    if (depthFormat_ == SDL_GPU_TEXTUREFORMAT_INVALID ||
        !SDL_GPUTextureSupportsFormat(dev_, kColour, SDL_GPU_TEXTURETYPE_2D,
                                      SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER)) return false;
#if defined(__ANDROID__) || defined(SDL_PLATFORM_IOS) || defined(SDL_PLATFORM_TVOS)
    (void)samples;
    limit_ = 512;
#else
    for (auto quality : {SDL_GPU_SAMPLECOUNT_4, SDL_GPU_SAMPLECOUNT_2})
        if (samples >= (1 << int(quality)) && SDL_GPUTextureSupportsSampleCount(dev_, kColour, quality) &&
            SDL_GPUTextureSupportsSampleCount(dev_, depthFormat_, quality)) {
            samples_ = quality;
            break;
        }
    if (samples <= 1) limit_ = 512;
#endif
    // model_fs binds a depth sampler even when its shadow-map branch is disabled.
    dummyShadow_ = target(dev_, 1, 1, depthFormat_, usage);
    SDL_GPUSamplerCreateInfo si{};
    si.min_filter = si.mag_filter = SDL_GPU_FILTER_NEAREST;
    si.address_mode_u = si.address_mode_v = si.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    si.enable_compare = true;
    si.compare_op = SDL_GPU_COMPAREOP_LESS_OR_EQUAL;
    comparison_ = SDL_CreateGPUSampler(dev_, &si);
    if (!dummyShadow_ || !comparison_) return false;
    ModelRenderer::Wanted wanted;
    const auto& t = models_.t_.bin;
    wanted.units.resize(t.unitCount);
    for (int i = 0; i < t.unitCount; ++i) wanted.units[i] = t.units[i].isInfantry != 0;
    models_.sheet_ = &sheet_;
    models_.setWanted(std::move(wanted));
    models_.setModelKeys(mod.unitKeyName, mod.unitKeyGroup, {}, {});
    models_.setTextureCaps(modelTextureCaps(dev_));
    if (!models_.load(ModelRenderer::Source::Pack, {}, pack)) return false;
    sheet_.rigged.reserve(models_.unitModel_.size());
    for (int mi : models_.unitModel_)
        sheet_.rigged.push_back(std::size_t(mi) < models_.anim_.size() && models_.anim_[std::size_t(mi)].rig);
    int rigs = 0;
    for (const auto& anim : models_.anim_) rigs += bool(anim.rig);
    if (!rigs) return false;
    SDL_Log("Enhanced infantry atlas: %d rigs, %dx MSAA, maximum %dx%d", rigs, 1 << int(samples_), 2 * limit_, limit_);
    return true;
}

void InfantryAtlas::freeTargets() {
    if (texture_) SDL_DestroyTexture(texture_);
    texture_ = nullptr;
    for (auto* tex : {msaa_, depth_, colour_})
        if (tex) SDL_ReleaseGPUTexture(dev_, tex);
    msaa_ = depth_ = colour_ = nullptr;
    allocated_ = 0;
}

bool InfantryAtlas::allocate(int size) {
    if (size <= allocated_) return true;
    freeTargets();
    // Keep an atlas across frames and grow it in small increments as more soldiers enter view.
    const int h = ((size + 127) / 128) * 128, w = 2 * h;
    colour_ = target(dev_, w, h, kColour, SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET);
    depth_ = target(dev_, w, h, depthFormat_, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET, samples_);
    if (!colour_ || !depth_) return false;
    if (samples_ != SDL_GPU_SAMPLECOUNT_1) {
        msaa_ = target(dev_, w, h, kColour, SDL_GPU_TEXTUREUSAGE_COLOR_TARGET, samples_);
        if (!msaa_) return false;
    }
    const SDL_PropertiesID props = SDL_CreateProperties();
    SDL_SetPointerProperty(props, SDL_PROP_TEXTURE_CREATE_GPU_TEXTURE_POINTER, colour_);
    SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_FORMAT_NUMBER, SDL_PIXELFORMAT_ABGR8888);
    SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_ACCESS_NUMBER, SDL_TEXTUREACCESS_STATIC);
    SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_WIDTH_NUMBER, w);
    SDL_SetNumberProperty(props, SDL_PROP_TEXTURE_CREATE_HEIGHT_NUMBER, h);
    texture_ = SDL_CreateTextureWithProperties(renderer_, props);
    SDL_DestroyProperties(props);
    // Resolving multisampled coverage against transparent black premultiplies the edges.
    if (!texture_ || !SDL_SetTextureBlendMode(texture_, SDL_BLENDMODE_BLEND_PREMULTIPLIED) ||
        !SDL_SetTextureScaleMode(texture_, SDL_SCALEMODE_LINEAR)) return false;
    allocated_ = h;
    return true;
}

bool InfantryAtlas::gather(const ModelFrame& f, const render::Camera& cam, int width, int height) {
    auto& m = models_;
    const auto& w = *f.world;
    m.ageFacings();
    m.draws_.clear();
    m.paletteData_.clear();
    m.frameSlots_.clear();
    constexpr float span = render::InfantrySheet::span;
    const float margin = span * m.infantryScale_;
    const float farX = cam.x + width / cam.zoom + margin, farY = cam.y + height / cam.zoom + margin;
    for (const auto& side : w.sides())
        for (int i = side.firstUnit; i >= 0; i = side.nextObject(i)) {
            const auto& u = side.units[i];
            // Match the normal ground pass. The separate pass under vehicles keeps the
            // pack's flattened frames. Fidgets and falls use the same rig as the walk.
            if (int(m.draws_.size()) >= render::InfantrySheet::capacity(limit_)) break;
            if (!u.alive || (u.flags & 0x1200140) || !sheet_.supports(u.type, u.animType) ||
                ((u.flags & 4) && u.side != f.playerSide)) continue;
            const int mi = m.unitModel_[std::size_t(u.type)];
            if (std::size_t(mi) >= m.gpu_.size() || !m.gpu_[std::size_t(mi)].body.count) continue;
            const float x = float(u.posX) / 65536.f, y = float(u.posY - u.posZ) / 65536.f;
            if (x < cam.x - margin || x > farX || y < cam.y - margin || y > farY) continue;
            const auto pose = m.unitPose(u, u.type, mi);
            if (!pose.framed || pose.anim < 0 || !std::isfinite(pose.alpha)) continue;
            const auto& map = m.anim_[std::size_t(mi)].frameMap;
            if (!(std::abs(map.anchorX) < span / 2 && std::abs(map.anchorY) < span / 2)) continue;
            // A newly trained unit appears at the middle of the exit square. Only a
            // walk out of a friendly, south-facing Emperor barracks (the lion gate) starts
            // behind its facade; the other houses' barracks keep their current art and exit.
            // Check the source tile, since the renderer interpolates posY between ticks.
            render::InfantrySheet::Door door{};
            if (u.state == game::UnitState::LeavingBuilding && u.animType <= 1 && !u.posZ &&
                u.targetX == u.blockFromX && u.targetY == u.blockFromY + 1) {
                const auto step = render::InfantrySheet::leaving(w.gameTicks() - u.bornTick, m.tickPhase_);
                if (step.remaining > 0) {
                    int owner = -1, index = -1;
                    const auto* b = w.buildingAt(u.blockFromX, u.blockFromY, owner, index);
                    if (b && owner == u.side && m.isBarracksType(b->type) &&
                        w.sides()[std::size_t(owner)].house == kEmperorHouse)
                        door = step;
                }
            }
            // Drive the planted feet by the very same distance as the sheet. No
            // movement is written to the world, even during interpolation or replay.
            auto* motion = [&] {
                if (door.remaining <= 0) return m.easeInfantryYaw(f, u, u.type, mi, pose);
                auto walker = u;
                walker.posY -= int(std::round(door.inset() * 65536.f));
                walker.animType = 1;
                return m.easeInfantryYaw(f, walker, u.type, mi, pose);
            }();
            if (!motion) continue;
            ModelRenderer::Draw d;
            d.model = mi;
            d.tile = int(m.draws_.size());
            // Keep the frame-map hotspot while growing about MapRenderer's foot pivot.
            const Vec3 origin{-map.anchorX, 0, -sheet_.groundZ(map.anchorY + render::MapRenderer::kInfantryFootY)};
            d.bodyM = m.framedPlacement(u, u.type, pose, origin);
            m.poseUnit(d, mi, pose, motion, [](float, float) { return 0.f; });
            const int house = std::clamp(render::sideColour(w, u.side), 0, formats::kColourRows - 1);
            const auto paint = m.colours_[std::size_t(house)][8];
            for (int ch = 0; ch < 3; ++ch) d.house[ch] = float((paint >> (8 * ch)) & 255) / 255;
            // Help the small patches of house paint survive the final filter.
            const float avg = .299f * d.house[0] + .587f * d.house[1] + .114f * d.house[2];
            for (float& channel : d.house) channel = std::clamp(1.13f * (avg + 1.36f * (channel - avg)), .018f, 1.f);
            d.flash = (u.flicker & 2) ? .43f : 0.f;
            m.draws_.push_back(d);
            units_.push_back({u.side, u.index, door});
        }
    if (!sheet_.layout(int(m.draws_.size()), cam.zoom * m.infantryScale_, limit_)) return false;
    for (auto& d : m.draws_) {
        const auto id = units_[std::size_t(d.tile)];
        // Composite fades once in MapRenderer, including the ground shadow.
        sheet_.assign(id.side, id.index, d.tile, std::clamp(d.alpha, 0.f, 1.f), id.door);
        d.alpha = 1;
        d.bodyM.m[12] += (float(d.tile % sheet_.grid) + .5f) * span;
        d.bodyM.m[14] += (float(d.tile / sheet_.grid) + render::InfantrySheet::foot) * span / sheet_.sine;
        d.turretM = d.bodyM;
    }
    m.sortDraws();
    return true;
}

bool InfantryAtlas::draw(const ModelFrame& f) {
    if (!allocate(sheet_.edge)) return false;
    SDL_GPUCommandBuffer* cmd = gpuAcquire(dev_, "Enhanced infantry");
    if (!cmd) return false;
    if (!models_.uploadPalette(cmd)) {
        SDL_CancelGPUCommandBuffer(cmd);
        return false;
    }
    SDL_GPUColorTargetInfo colour{};
    colour.texture = msaa_ ? msaa_ : colour_;
    colour.load_op = SDL_GPU_LOADOP_CLEAR;
    colour.store_op = msaa_ ? SDL_GPU_STOREOP_RESOLVE : SDL_GPU_STOREOP_STORE;
    colour.resolve_texture = msaa_ ? colour_ : nullptr;
    SDL_GPUDepthStencilTargetInfo depth{};
    depth.texture = depth_;
    depth.clear_depth = 1;
    depth.load_op = SDL_GPU_LOADOP_CLEAR;
    depth.store_op = SDL_GPU_STOREOP_DONT_CARE;
    depth.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
    depth.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
    SDL_GPURenderPass* pass = SDL_BeginGPURenderPass(cmd, &colour, 1, &depth);
    if (!pass) {
        SDL_CancelGPUCommandBuffer(cmd);
        return false;
    }
    const SDL_GPUViewport vp{0, 0, 2.f * sheet_.edge, float(sheet_.edge), 0, 1};
    SDL_SetGPUViewport(pass, &vp);
    const int calls = models_.draw(pass, cmd, f);
    SDL_EndGPURenderPass(pass);
    if (gpuSync3dFence()) {
        auto* fence = gpuSubmitWithFence(cmd, "Enhanced infantry");
        if (!fence) return false;
        const bool ok = SDL_WaitForGPUFences(dev_, true, &fence, 1);
        SDL_ReleaseGPUFence(dev_, fence);
        return ok && calls > 0;
    }
    return gpuSubmit(cmd, "Enhanced infantry") && calls > 0;
}

const render::InfantrySheet* InfantryAtlas::prepare(const game::World& world, const render::Camera& cam, int width,
                                                     int height, int playerSide, float scale, float phase, float dt,
                                                     const render::SpriteShadowWarp& shadows) {
    if (failed_ || cam.zoom <= 0 || width <= 0 || height <= 0) return nullptr;
    render::FrameProbe::Scope timer("infantry2d");
    ModelFrame f;
    f.world = &world;
    f.time = double(world.gameTicks()) / 20.0;
    f.frameDt = dt;
    f.playerSide = playerSide;
    f.colorFormat = kColour;
    f.depthFormat = depthFormat_;
    f.samples = samples_;
    f.shadowMap = dummyShadow_;
    f.shadowSampler = comparison_;
    PointLightsU lights;
    const float warm[] = {1.36f, 1.32f, 1.23f};
    const float shade[] = {.90f, .96f, 1.02f};
    lights.setScene(warm, shade, warm, 1.16f);
    f.lights = &lights;
    f.ambient = .43f;
    f.diffuse = .77f;
    f.eye = {0, 100000.f * sheet_.sine, 100000.f * sheet_.cosine};
    f.sun = normalize(Vec3{-.67f, .78f, .29f});
    f.fogStart = 500000.f;
    f.fogEnd = 600000.f;
    f.shroudOn = false;
    models_.setTickPhase(phase);
    models_.setInfantryScale(scale);
    if (gpuDeviceLost() || !models_.ensurePipelines(dev_, f) || !models_.upload(dev_)) {
        SDL_Log("Enhanced infantry: model upload unavailable, using pack frames");
        failed_ = true;
        return nullptr;
    }
    units_.clear();
    if (!gather(f, cam, width, height)) return nullptr;
    sheet_.castX = shadows.active ? shadows.sx * shadows.cast : .585f;
    sheet_.castY = shadows.active ? shadows.sy * shadows.cast : .151f;
    // Fixed orthographic view, north at the top. Slots are laid out on the
    // ground plane. The right half is reserved for the silhouettes, drawn first.
    const float inv = 1.f / (sheet_.grid * render::InfantrySheet::span);
    f.viewProj.m[0] = inv;
    f.viewProj.m[5] = 2 * inv * sheet_.cosine;
    f.viewProj.m[9] = -2 * inv * sheet_.sine;
    f.viewProj.m[6] = -.37f * inv * sheet_.sine;
    f.viewProj.m[10] = -.37f * inv * sheet_.cosine;
    f.viewProj.m[12] = -1;
    f.viewProj.m[13] = 1;
    f.viewProj.m[14] = .8f;
    f.mapW = f.mapH = 2.f / inv;
    if (!draw(f)) {
        failed_ = true;
        SDL_Log("Enhanced infantry: using the pack frames after a GPU failure: %s", SDL_GetError());
        return nullptr;
    }
    sheet_.texture = texture_;
    return &sheet_;
}

}  // namespace d2k::render3d
