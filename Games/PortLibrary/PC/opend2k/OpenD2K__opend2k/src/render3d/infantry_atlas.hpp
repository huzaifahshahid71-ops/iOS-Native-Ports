#pragma once

#include "render/infantry_sheet.hpp"
#include "render3d/models.hpp"

namespace d2k::render {
struct Camera;
struct ModArt;
struct SpriteShadowWarp;
}

namespace d2k::render3d {

// Enhanced 2D only. Render the visible rigs once into a transparent sheet on the
// existing GPU device. MapRenderer composites each square at its usual position
// in the display list, including between the back and front parts of a building.
class InfantryAtlas {
public:
    static std::unique_ptr<InfantryAtlas> create(SDL_Renderer* renderer, const formats::Templates& t,
                                                 const formats::HouseColours& colours, const render::ModArt& mod,
                                                 const std::string& pack, int samples);
    ~InfantryAtlas();
    const render::InfantrySheet* prepare(const game::World& world, const render::Camera& cam, int width, int height,
                                         int playerSide, float scale, float phase, float dt,
                                         const render::SpriteShadowWarp& shadows);
    const render::InfantrySheet* sources() const { return failed_ ? nullptr : &sheet_; }
    void reset() { models_.settle(); }

private:
    InfantryAtlas(SDL_Renderer* r, SDL_GPUDevice* dev, const formats::Templates& t, const formats::HouseColours& colours);
    bool init(const render::ModArt& mod, const std::string& pack, int samples);
    bool allocate(int size);
    void freeTargets();
    bool draw(const ModelFrame& f);
    bool gather(const ModelFrame& f, const render::Camera& cam, int width, int height);

    SDL_Renderer* renderer_;
    SDL_GPUDevice* dev_;
    render::InfantrySheet sheet_;
    ModelRenderer models_;
    struct Occupant { int side, index; render::InfantrySheet::Door door; };
    std::vector<Occupant> units_;
    SDL_Texture* texture_ = nullptr;
    SDL_GPUTexture* colour_ = nullptr;
    SDL_GPUTexture* depth_ = nullptr;
    SDL_GPUTexture* msaa_ = nullptr;
    SDL_GPUTexture* dummyShadow_ = nullptr;
    SDL_GPUSampler* comparison_ = nullptr;
    SDL_GPUTextureFormat depthFormat_ = SDL_GPU_TEXTUREFORMAT_INVALID;
    SDL_GPUSampleCount samples_ = SDL_GPU_SAMPLECOUNT_1;
    int allocated_ = 0, limit_ = 1024;
    bool failed_ = false;
};

}  // namespace d2k::render3d
