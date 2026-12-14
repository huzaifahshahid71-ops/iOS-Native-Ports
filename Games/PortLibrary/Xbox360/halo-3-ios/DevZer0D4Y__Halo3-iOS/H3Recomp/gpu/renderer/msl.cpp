// Shaders on SDL_GPU's Metal backend (macOS, iOS). The renderer produces
// SPIR-V for SDL_GPU's Vulkan conventions; Metal takes MSL source, so each
// shader is translated with SPIRV-Cross on its way to SDL.
//
// Metal has no descriptor sets: SDL binds a stage's samplers to texture and
// sampler slots 0.., then its storage textures; its uniform buffers to buffer
// slots 0.., then its storage buffers (compute: read-only, then read-write).
// SPIR-V bindings are remapped to those slots, with the counts the caller
// declares in the create info (not the resources the shader actually uses:
// the translator numbers storage buffers after every declared texture).
//
// Metal also refuses a pipeline whose fragment shader writes depth when it
// has no depth target (Vulkan ignores the write). Fragment shaders that
// write depth keep their SPIR-V, and such pipelines get a variant without
// the depth output.

#include "config/env.h"
#include "internal.h"

#ifdef __APPLE__

#include <TargetConditionals.h>
#include <spirv_msl.hpp>

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <vector>

namespace h3::gpu::renderer::internal
{
    namespace
    {
        struct Counts
        {
            uint32_t samplers = 0;
            uint32_t storageTextures = 0;   // compute: read-only ones
            uint32_t readwriteTextures = 0; // compute only
            uint32_t storageBuffers = 0;    // compute: read-only ones
            uint32_t uniformBuffers = 0;
        };

        // Whether MSL is made for iOS (always on iOS; H3_MSL_IOS=1: the
        // iPhone's flavour of MSL on the Mac, to reproduce iPhone-only
        // rendering differences here and to make the iPhone's MSL cache).
        bool IosFlavour()
        {
#if TARGET_OS_IPHONE
            return true;
#else
            static const bool ios = EnvFlag("H3_MSL_IOS");
            return ios;
#endif
        }

        // What goes in front of every translated shader: the math mode
        // pragmas, and H3_MSL_NONCE=<text> as a comment (makes every source
        // new to Metal's shader cache, to time a cold compile).
        const std::string& MslPrefix(spv::ExecutionModel model)
        {
            // Pixel (and compute) shaders: H3_MSL_MATH=fast|relaxed|safe.
            // Metal's default fast math lets the compiler assume no INF or
            // NaN, so it may drop the checks that give Xenos results (0 *
            // INF = 0 in the translator's legacy multiply). Relaxed keeps
            // the fast optimisations with IEEE INF and NaN. Default: relaxed
            // for iPhone (and the iPhone MSL the Mac makes for precompiled
            // libraries), fast on the Mac.
            //
            // Vertex shaders: safe math, FMA contraction off
            // (H3_MSL_VS_MATH=safe; =same gives them the pixel shaders'
            // mode). Halo 3 draws characters in two passes with different
            // vertex shaders: the second only draws where its depth is
            // GEQUAL the first's. On the console both compute bit-identical
            // positions. Under fast math the compiler reordered and fused
            // each shader's arithmetic its own way, the second pass landed a
            // hair behind on some triangles, and the first pass's unlit
            // albedo stayed on screen as flat bright patches on faces (mouth
            // corners, eyelids, cheeks; the iPhone's orange eye corners).
            static const std::string nonce = [] {
                const char* text = EnvString("H3_MSL_NONCE");
                return text ? std::string("// ") + text + "\n" : std::string();
            }();
            static const std::string pixelMode = [] {
                const char* mode = EnvString("H3_MSL_MATH");
                std::string name = mode ? mode : IosFlavour() ? "relaxed" : "fast";
                if (name != "fast" && name != "relaxed" && name != "safe")
                    name = "fast";
                return name;
            }();
            static const std::string pixelPrefix = nonce + (pixelMode != "fast" ? "#pragma METAL fp math_mode(" + pixelMode + ")\n" : "");
            static const std::string vertexPrefix = [] {
                const char* mode = EnvString("H3_MSL_VS_MATH");
                bool same = mode && strcmp(mode, "same") == 0;
                fprintf(stderr, "[render] Metal math mode: %s (vertex shaders: %s)\n", pixelMode.c_str(),
                    same ? "the same" : "safe, no FMA contraction");
                return same ? pixelPrefix : nonce + "#pragma METAL fp math_mode(safe)\n#pragma METAL fp contract(off)\n";
            }();
            return model == spv::ExecutionModelVertex ? vertexPrefix : pixelPrefix;
        }

        // MSL source and its entry point name, or an empty string (logged).
        bool TranslateToMsl(const uint8_t* code, size_t size, spv::ExecutionModel model, const Counts& counts,
            std::string& source, std::string& entry, bool depthOutput = true, bool* writesDepth = nullptr)
        {
            if (size % 4 != 0)
                return false;
            try
            {
                SPIRV_CROSS_NAMESPACE::CompilerMSL compiler(reinterpret_cast<const uint32_t*>(code), size / 4);
                SPIRV_CROSS_NAMESPACE::CompilerMSL::Options options;
                options.platform = IosFlavour() ? SPIRV_CROSS_NAMESPACE::CompilerMSL::Options::iOS
                                                : SPIRV_CROSS_NAMESPACE::CompilerMSL::Options::macOS;
                options.set_msl_version(2, 3);
                options.enable_frag_depth_builtin = depthOutput;
                // Subpass inputs as framebuffer fetch ([[color(n)]]): the
                // gamma-blending pixel shader variants read their targets.
                options.use_framebuffer_fetch_subpasses = true;
                compiler.set_msl_options(options);

                bool compute = model == spv::ExecutionModelGLCompute;
                SPIRV_CROSS_NAMESPACE::ShaderResources resources = compiler.get_shader_resources();
                auto bind = [&](const SPIRV_CROSS_NAMESPACE::Resource& resource, bool texture) {
                    uint32_t set = compiler.get_decoration(resource.id, spv::DecorationDescriptorSet);
                    uint32_t binding = compiler.get_decoration(resource.id, spv::DecorationBinding);
                    SPIRV_CROSS_NAMESPACE::MSLResourceBinding msl;
                    msl.stage = model;
                    msl.desc_set = set;
                    msl.binding = binding;
                    msl.count = 1;
                    if (texture)
                    {
                        // Compute set 1 holds the read-write textures, after the read-only ones.
                        uint32_t slot = compute && set == 1 ? counts.samplers + counts.storageTextures + binding : binding;
                        msl.msl_texture = msl.msl_sampler = slot;
                    }
                    else if (compute)
                    {
                        if (set == 2)
                            msl.msl_buffer = binding;
                        else if (set == 0)
                            msl.msl_buffer = counts.uniformBuffers + binding - counts.samplers - counts.storageTextures;
                        else
                            msl.msl_buffer = counts.uniformBuffers + counts.storageBuffers + binding - counts.readwriteTextures;
                    }
                    else if (set == 1 || set == 3)
                        msl.msl_buffer = binding;
                    else
                        msl.msl_buffer = counts.uniformBuffers + binding - counts.samplers - counts.storageTextures;
                    compiler.add_msl_resource_binding(msl);
                };
                for (const auto& resource : resources.sampled_images)
                    bind(resource, true);
                for (const auto& resource : resources.storage_images)
                    bind(resource, true);
                for (const auto& resource : resources.uniform_buffers)
                    bind(resource, false);
                for (const auto& resource : resources.storage_buffers)
                    bind(resource, false);

                source = compiler.compile();
                source.insert(0, MslPrefix(model));
                entry = compiler.get_cleansed_entry_point_name("main", model);
                if (writesDepth)
                    *writesDepth = compiler.get_execution_mode_bitset().get(spv::ExecutionModeDepthReplacing);
                return true;
            }
            catch (const std::exception& error)
            {
                LogOnce(std::string("SPIR-V to MSL failed: ") + error.what());
                return false;
            }
        }

        // TranslateToMsl through a disk cache next to the SPIR-V cache
        // (<key>.msl: "H3MSL <writes depth> <entry>" line, then the source):
        // SPIRV-Cross was most of the warm-up (27 s of thread time on the
        // Mac for ~6400 shaders and pipelines), redone at every launch.
        // H3_MSL_CACHE=0 turns it off. Bump kMslCacheVersion when the
        // translation changes in a way the key doesn't cover.
        constexpr uint32_t kMslCacheVersion = 1;

        // Names a translation: its SPIR-V and everything else it depends on.
        uint64_t MslKey(const uint8_t* code, size_t size, spv::ExecutionModel model, const Counts& counts, bool depthOutput)
        {
            struct
            {
                uint32_t version, model, samplers, storageTextures, readwriteTextures, storageBuffers, uniformBuffers, depthOutput, ios;
            } params{ kMslCacheVersion, uint32_t(model), counts.samplers, counts.storageTextures, counts.readwriteTextures,
                counts.storageBuffers, counts.uniformBuffers, depthOutput, IosFlavour() };
            uint64_t key = Hash(code, size);
            key = Hash(&params, sizeof(params), key);
            return Hash(MslPrefix(model).data(), MslPrefix(model).size(), key);
        }

        // Whether SPIR-V declares the DepthReplacing execution mode (what
        // TranslateToMsl reports as writesDepth), without SPIRV-Cross.
        bool SpirvWritesDepth(const uint8_t* code, size_t size)
        {
            const uint32_t* words = reinterpret_cast<const uint32_t*>(code);
            size_t count = size / 4;
            for (size_t i = 5; i < count;)
            {
                uint32_t length = words[i] >> 16, opcode = words[i] & 0xFFFF;
                if (length == 0)
                    break;
                if (opcode == 16 && length >= 3 && i + 2 < count && words[i + 2] == 12)  // OpExecutionMode DepthReplacing
                    return true;
                if (opcode == 54)  // OpFunction: past the execution modes
                    break;
                i += length;
            }
            return false;
        }

        // A Metal library compiled ahead of time from the same MSL (iPhone:
        // tools/make_ios_metallibs.sh puts them in shadercache/metallib/),
        // so the phone doesn't compile MSL after iOS dropped its shader
        // cache (an update did: minutes). H3_METALLIB=0 ignores them.
        SDL_GPUShader* CreateFromMetallib(const SDL_GPUShaderCreateInfo& info, spv::ExecutionModel model, const Counts& counts,
            bool depthOutput, bool* writesDepth)
        {
            static const bool enabled = []
            {
                const char* setting = EnvString("H3_METALLIB");
                return !(setting && std::strcmp(setting, "0") == 0);
            }();
            if (!enabled || g_shaderCacheDirectory.empty())
                return nullptr;
            char name[40];
            snprintf(name, sizeof(name), "%016llx.metallib",
                (unsigned long long)MslKey(info.code, info.code_size, model, counts, depthOutput));
            std::ifstream in(g_shaderCacheDirectory / "metallib" / name, std::ios::binary);
            if (!in)
                return nullptr;
            std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
            SDL_GPUShaderCreateInfo library = info;
            library.code = bytes.data();
            library.code_size = bytes.size();
            library.entrypoint = "main0";  // SPIRV-Cross's name for "main"
            library.format = SDL_GPU_SHADERFORMAT_METALLIB;
            SDL_GPUShader* shader = SDL_CreateGPUShader(g_device, &library);
            if (shader && writesDepth)
                *writesDepth = model == spv::ExecutionModelFragment && SpirvWritesDepth(info.code, info.code_size);
            return shader;
        }

        bool TranslateToMslCached(const uint8_t* code, size_t size, spv::ExecutionModel model, const Counts& counts,
            std::string& source, std::string& entry, bool depthOutput = true, bool* writesDepth = nullptr)
        {
            static const bool enabled = []
            {
                const char* setting = EnvString("H3_MSL_CACHE");
                return !(setting && std::strcmp(setting, "0") == 0);
            }();
            if (!enabled || g_shaderCacheDirectory.empty())
                return TranslateToMsl(code, size, model, counts, source, entry, depthOutput, writesDepth);
            char name[32];
            snprintf(name, sizeof(name), "%016llx.msl", (unsigned long long)MslKey(code, size, model, counts, depthOutput));
            std::filesystem::path path = g_shaderCacheDirectory / name;
            if (std::ifstream in{ path, std::ios::binary })
            {
                std::string header;
                std::getline(in, header);
                int depth = 0;
                char function[256];
                if (std::sscanf(header.c_str(), "H3MSL %d %255s", &depth, function) == 2)
                {
                    source.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
                    if (!source.empty())
                    {
                        entry = function;
                        if (writesDepth)
                            *writesDepth = depth != 0;
                        return true;
                    }
                }
            }
            bool depth = false;
            if (!TranslateToMsl(code, size, model, counts, source, entry, depthOutput, &depth))
                return false;
            if (writesDepth)
                *writesDepth = depth;
            // Written under another name, then renamed: readers never see half a file.
            std::filesystem::path temporary = path;
            temporary += "." + std::to_string(std::hash<std::thread::id>{}(std::this_thread::get_id())) + ".tmp";
            {
                std::ofstream out(temporary, std::ios::binary);
                out << "H3MSL " << (depth ? 1 : 0) << ' ' << entry << '\n' << source;
            }
            std::error_code error;
            std::filesystem::rename(temporary, path, error);
            if (error)
                std::filesystem::remove(temporary, error);
            return true;
        }

        // A fragment shader that writes depth: what it was made from, and its
        // variant without the depth output once a pipeline needed it.
        struct DepthWriter
        {
            std::vector<uint8_t> spirv;
            SDL_GPUShaderCreateInfo info{};
            Counts counts;
            SDL_GPUShader* withoutDepth = nullptr;
        };
        std::mutex g_depthMutex;
        std::unordered_map<SDL_GPUShader*, DepthWriter> g_depthWriters;

        SDL_GPUShader* CreateMslShader(const SDL_GPUShaderCreateInfo& info, const Counts& counts, bool depthOutput,
            bool* writesDepth)
        {
            std::string source, entry;
            spv::ExecutionModel model = info.stage == SDL_GPU_SHADERSTAGE_VERTEX ? spv::ExecutionModelVertex : spv::ExecutionModelFragment;
            auto start = std::chrono::steady_clock::now();
            // H3_MSL_ONLY=1 (tools/make_ios_metallibs.sh): only write the MSL
            // cache, for both depth variants of a depth-writing pixel shader.
            static const bool mslOnly = EnvFlag("H3_MSL_ONLY");
            if (mslOnly)
            {
                bool depth = false;
                TranslateToMslCached(info.code, info.code_size, model, counts, source, entry, depthOutput, &depth);
                if (depth && depthOutput)
                    TranslateToMslCached(info.code, info.code_size, model, counts, source, entry, false);
                g_compileMicros[kCompileTranslate] +=
                    std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - start).count();
                return nullptr;
            }
            if (SDL_GPUShader* shader = CreateFromMetallib(info, model, counts, depthOutput, writesDepth))
            {
                g_shadersFromMetallib++;
                g_compileMicros[kCompileLibrary] +=
                    std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - start).count();
                return shader;
            }
            bool translated = TranslateToMslCached(info.code, info.code_size, model, counts, source, entry, depthOutput, writesDepth);
            auto translatedAt = std::chrono::steady_clock::now();
            g_compileMicros[kCompileTranslate] += std::chrono::duration_cast<std::chrono::microseconds>(translatedAt - start).count();
            if (!translated)
                return nullptr;
            SDL_GPUShaderCreateInfo msl = info;
            msl.code = reinterpret_cast<const Uint8*>(source.c_str());
            msl.code_size = source.size();
            msl.entrypoint = entry.c_str();
            msl.format = SDL_GPU_SHADERFORMAT_MSL;
            SDL_GPUShader* shader = SDL_CreateGPUShader(g_device, &msl);
            g_shadersFromSource++;
            g_compileMicros[kCompileLibrary] +=
                std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - translatedAt).count();
            return shader;
        }
    }

    bool UseMsl()
    {
        static const bool msl = !(SDL_GetGPUShaderFormats(g_device) & SDL_GPU_SHADERFORMAT_SPIRV) &&
            (SDL_GetGPUShaderFormats(g_device) & SDL_GPU_SHADERFORMAT_MSL);
        return msl;
    }

    SDL_GPUShader* CreateGpuShader(const SDL_GPUShaderCreateInfo& info)
    {
        if (!UseMsl())
            return SDL_CreateGPUShader(g_device, &info);
        Counts counts;
        counts.samplers = info.num_samplers;
        counts.storageTextures = info.num_storage_textures;
        counts.storageBuffers = info.num_storage_buffers;
        counts.uniformBuffers = info.num_uniform_buffers;
        bool writesDepth = false;
        SDL_GPUShader* shader = CreateMslShader(info, counts, true, &writesDepth);
        if (shader && writesDepth && info.stage == SDL_GPU_SHADERSTAGE_FRAGMENT)
        {
            std::lock_guard lock(g_depthMutex);
            DepthWriter& writer = g_depthWriters[shader];
            writer.spirv.assign(info.code, info.code + info.code_size);
            writer.info = info;
            writer.counts = counts;
        }
        return shader;
    }

    SDL_GPUShader* FragmentShaderFor(SDL_GPUShader* shader, bool depthTarget)
    {
        if (!UseMsl() || depthTarget || !shader)
            return shader;
        std::lock_guard lock(g_depthMutex);
        auto writer = g_depthWriters.find(shader);
        if (writer == g_depthWriters.end())
            return shader;
        if (!writer->second.withoutDepth)
        {
            SDL_GPUShaderCreateInfo info = writer->second.info;
            info.code = writer->second.spirv.data();
            info.code_size = writer->second.spirv.size();
            writer->second.withoutDepth = CreateMslShader(info, writer->second.counts, false, nullptr);
        }
        return writer->second.withoutDepth ? writer->second.withoutDepth : shader;
    }

    void ReleaseGpuShader(SDL_GPUShader* shader)
    {
        {
            std::lock_guard lock(g_depthMutex);
            auto writer = g_depthWriters.find(shader);
            if (writer != g_depthWriters.end())
            {
                if (writer->second.withoutDepth)
                    SDL_ReleaseGPUShader(g_device, writer->second.withoutDepth);
                g_depthWriters.erase(writer);
            }
        }
        SDL_ReleaseGPUShader(g_device, shader);
    }

    SDL_GPUComputePipeline* CreateGpuComputePipeline(const SDL_GPUComputePipelineCreateInfo& info)
    {
        if (!UseMsl())
            return SDL_CreateGPUComputePipeline(g_device, &info);
        Counts counts;
        counts.samplers = info.num_samplers;
        counts.storageTextures = info.num_readonly_storage_textures;
        counts.readwriteTextures = info.num_readwrite_storage_textures;
        counts.storageBuffers = info.num_readonly_storage_buffers;
        counts.uniformBuffers = info.num_uniform_buffers;
        std::string source, entry;
        if (!TranslateToMsl(info.code, info.code_size, spv::ExecutionModelGLCompute, counts, source, entry))
            return nullptr;
        SDL_GPUComputePipelineCreateInfo msl = info;
        msl.code = reinterpret_cast<const Uint8*>(source.c_str());
        msl.code_size = source.size();
        msl.entrypoint = entry.c_str();
        msl.format = SDL_GPU_SHADERFORMAT_MSL;
        return SDL_CreateGPUComputePipeline(g_device, &msl);
    }
}

#else

namespace h3::gpu::renderer::internal
{
    bool UseMsl()
    {
        return false;
    }

    SDL_GPUShader* CreateGpuShader(const SDL_GPUShaderCreateInfo& info)
    {
        return SDL_CreateGPUShader(g_device, &info);
    }

    SDL_GPUShader* FragmentShaderFor(SDL_GPUShader* shader, bool)
    {
        return shader;
    }

    void ReleaseGpuShader(SDL_GPUShader* shader)
    {
        SDL_ReleaseGPUShader(g_device, shader);
    }

    SDL_GPUComputePipeline* CreateGpuComputePipeline(const SDL_GPUComputePipelineCreateInfo& info)
    {
        return SDL_CreateGPUComputePipeline(g_device, &info);
    }
}

#endif
