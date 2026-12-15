# XenonRecomp instruction tests: insn_harness turns raw PowerPC words into
# C++ with XenonRecomp's emitter; run_tests.py compiles and checks the result.
set(XENON_RECOMP_DIR ${PROJECT_SOURCE_DIR}/thirdparty/XenonRecomp/XenonRecomp)

add_executable(insn_harness
    harness.cpp
    ${XENON_RECOMP_DIR}/recompiler.cpp
    ${XENON_RECOMP_DIR}/recompiler_config.cpp)
target_include_directories(insn_harness PRIVATE ${XENON_RECOMP_DIR})
target_link_libraries(insn_harness PRIVATE LibXenonAnalyse XenonUtils fmt::fmt tomlplusplus::tomlplusplus xxHash::xxhash)
target_compile_options(insn_harness PRIVATE -Wno-switch -Wno-unused-variable -Wno-null-arithmetic)
target_precompile_headers(insn_harness PRIVATE ${XENON_RECOMP_DIR}/pch.h)
