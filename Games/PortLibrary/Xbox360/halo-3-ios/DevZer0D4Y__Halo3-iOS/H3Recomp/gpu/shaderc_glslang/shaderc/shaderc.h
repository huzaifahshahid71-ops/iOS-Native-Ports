// The part of shaderc's C API the renderer uses, implemented on glslang
// (shaderc_glslang.cpp) for platforms without a shaderc build (iOS). No
// optimizer: the SPIR-V is translated to MSL anyway (gpu/renderer/msl.cpp).

#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    shaderc_vertex_shader,
    shaderc_fragment_shader,
    shaderc_compute_shader,
} shaderc_shader_kind;

typedef enum
{
    shaderc_compilation_status_success = 0,
    shaderc_compilation_status_compilation_error = 2,
} shaderc_compilation_status;

typedef enum { shaderc_target_env_vulkan } shaderc_target_env;
typedef enum { shaderc_env_version_vulkan_1_1 = (1u << 22) | (1 << 12) } shaderc_env_version;
typedef enum
{
    shaderc_optimization_level_zero,
    shaderc_optimization_level_size,
    shaderc_optimization_level_performance,
} shaderc_optimization_level;

typedef struct shaderc_compiler* shaderc_compiler_t;
typedef struct shaderc_compile_options* shaderc_compile_options_t;
typedef struct shaderc_compilation_result* shaderc_compilation_result_t;

shaderc_compiler_t shaderc_compiler_initialize(void);
void shaderc_compiler_release(shaderc_compiler_t compiler);

shaderc_compile_options_t shaderc_compile_options_initialize(void);
void shaderc_compile_options_release(shaderc_compile_options_t options);
void shaderc_compile_options_set_target_env(shaderc_compile_options_t options, shaderc_target_env target, unsigned int version);
void shaderc_compile_options_set_optimization_level(shaderc_compile_options_t options, shaderc_optimization_level level);

shaderc_compilation_result_t shaderc_compile_into_spv(shaderc_compiler_t compiler, const char* source_text,
    size_t source_text_size, shaderc_shader_kind shader_kind, const char* input_file_name, const char* entry_point_name,
    const shaderc_compile_options_t additional_options);

void shaderc_result_release(shaderc_compilation_result_t result);
size_t shaderc_result_get_length(const shaderc_compilation_result_t result);
const char* shaderc_result_get_bytes(const shaderc_compilation_result_t result);
shaderc_compilation_status shaderc_result_get_compilation_status(const shaderc_compilation_result_t result);
const char* shaderc_result_get_error_message(const shaderc_compilation_result_t result);

#ifdef __cplusplus
}
#endif
