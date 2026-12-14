// shaderc/shaderc.h on glslang: GLSL to SPIR-V for Vulkan 1.1, the way the
// renderer calls shaderc. Safe from several threads at once (each call has
// its own glslang shader and program).

#include "shaderc/shaderc.h"

#include <SPIRV/GlslangToSpv.h>
#include <glslang/Public/ShaderLang.h>

#include <cstring>
#include <mutex>
#include <string>
#include <vector>

struct shaderc_compiler {};
struct shaderc_compile_options {};
struct shaderc_compilation_result
{
    std::vector<unsigned int> spirv;
    std::string error;
    bool success = false;
};

namespace
{
    // glslang's own defaults are in a library of their own; every limit
    // generous, every feature on.
    TBuiltInResource DefaultResources()
    {
        TBuiltInResource resources;
        int* limits = reinterpret_cast<int*>(&resources);
        size_t count = offsetof(TBuiltInResource, limits) / sizeof(int);
        for (size_t i = 0; i < count; i++)
            limits[i] = 4096;
        resources.maxDrawBuffers = 8;
        resources.maxClipDistances = resources.maxCullDistances = resources.maxCombinedClipAndCullDistances = 8;
        resources.maxSamples = 4;
        memset(&resources.limits, 1, sizeof(resources.limits));
        return resources;
    }
}

extern "C"
{
    shaderc_compiler_t shaderc_compiler_initialize(void)
    {
        static std::once_flag once;
        std::call_once(once, [] { glslang::InitializeProcess(); });
        return new shaderc_compiler;
    }

    void shaderc_compiler_release(shaderc_compiler_t compiler)
    {
        delete compiler;
    }

    shaderc_compile_options_t shaderc_compile_options_initialize(void)
    {
        return new shaderc_compile_options;
    }

    void shaderc_compile_options_release(shaderc_compile_options_t options)
    {
        delete options;
    }

    // Always Vulkan 1.1 / SPIR-V 1.3, with no optimizer.
    void shaderc_compile_options_set_target_env(shaderc_compile_options_t, shaderc_target_env, unsigned int) {}
    void shaderc_compile_options_set_optimization_level(shaderc_compile_options_t, shaderc_optimization_level) {}

    shaderc_compilation_result_t shaderc_compile_into_spv(shaderc_compiler_t, const char* source, size_t size,
        shaderc_shader_kind kind, const char* name, const char* entry, const shaderc_compile_options_t)
    {
        static const TBuiltInResource resources = DefaultResources();
        auto* result = new shaderc_compilation_result;
        EShLanguage stage = kind == shaderc_vertex_shader ? EShLangVertex
            : kind == shaderc_fragment_shader             ? EShLangFragment
                                                          : EShLangCompute;
        glslang::TShader shader(stage);
        const char* sources[] = { source };
        const int lengths[] = { int(size) };
        const char* names[] = { name };
        shader.setStringsWithLengthsAndNames(sources, lengths, names, 1);
        shader.setEntryPoint(entry);
        shader.setEnvInput(glslang::EShSourceGlsl, stage, glslang::EShClientVulkan, 100);
        shader.setEnvClient(glslang::EShClientVulkan, glslang::EShTargetVulkan_1_1);
        shader.setEnvTarget(glslang::EShTargetSpv, glslang::EShTargetSpv_1_3);
        EShMessages messages = EShMessages(EShMsgSpvRules | EShMsgVulkanRules);
        if (!shader.parse(&resources, 450, false, messages))
        {
            result->error = shader.getInfoLog();
            return result;
        }
        glslang::TProgram program;
        program.addShader(&shader);
        if (!program.link(messages))
        {
            result->error = program.getInfoLog();
            return result;
        }
        glslang::SpvOptions options;
        options.disableOptimizer = true;
        glslang::GlslangToSpv(*program.getIntermediate(stage), result->spirv, &options);
        result->success = true;
        return result;
    }

    void shaderc_result_release(shaderc_compilation_result_t result)
    {
        delete result;
    }

    size_t shaderc_result_get_length(const shaderc_compilation_result_t result)
    {
        return result->spirv.size() * sizeof(unsigned int);
    }

    const char* shaderc_result_get_bytes(const shaderc_compilation_result_t result)
    {
        return reinterpret_cast<const char*>(result->spirv.data());
    }

    shaderc_compilation_status shaderc_result_get_compilation_status(const shaderc_compilation_result_t result)
    {
        return result->success ? shaderc_compilation_status_success : shaderc_compilation_status_compilation_error;
    }

    const char* shaderc_result_get_error_message(const shaderc_compilation_result_t result)
    {
        return result->error.c_str();
    }
}
