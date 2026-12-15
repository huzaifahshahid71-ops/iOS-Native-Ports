# Dear ImGui's word wrap (ImFont::CalcWordWrapPositionA) breaks only at blanks and after .,;!?" : Chinese and
# Japanese have no blanks, so a whole run of Hanzi was one "word", cut anywhere when longer than the line
# ("mo / ds", "mes / sages") or moved down whole after a Latin name ("Paper Cut" / then the line) (r64_fonts2).
# The settings page's imgui_draw.cpp is compiled from a copy with a break allowed between two Hanzi/kana and
# between them and Latin, never before closing or after opening punctuation (port/patches/imgui/cjk_wrap.inc);
# Latin words and Korean (spaced like English) stay whole. Made at configure time from the dependency cache's
# source: nothing downloaded, the cached tree untouched.
if(NOT TARGET imgui)
    return()
endif()
include(FetchContent)
FetchContent_GetProperties(imgui SOURCE_DIR _ttyd_imgui_src)
get_target_property(_ttyd_imgui_sources imgui SOURCES)
set(_ttyd_imgui_draw "${_ttyd_imgui_src}/imgui_draw.cpp")
if(NOT _ttyd_imgui_src OR NOT EXISTS "${_ttyd_imgui_draw}" OR NOT _ttyd_imgui_draw IN_LIST _ttyd_imgui_sources)
    message(WARNING "imgui: imgui_draw.cpp not found in the imgui target: Chinese wraps as Dear ImGui's own")
    return()
endif()
file(READ "${_ttyd_imgui_draw}" _d)
set(_ttyd_ok TRUE)
function(_ttyd_imgui_swap from to)
    string(FIND "${_d}" "${from}" _at)
    if(_at EQUAL -1)
        set(_ttyd_ok FALSE PARENT_SCOPE)
    else()
        string(REPLACE "${from}" "${to}" _d "${_d}")
        set(_d "${_d}" PARENT_SCOPE)
    endif()
endfunction()
_ttyd_imgui_swap("const char* ImFont::CalcWordWrapPositionA(float scale, const char* text, const char* text_end, float wrap_width)\n{"
    "#include \"${CMAKE_SOURCE_DIR}/port/patches/imgui/cjk_wrap.inc\"\nconst char* ImFont::CalcWordWrapPositionA(float scale, const char* text, const char* text_end, float wrap_width)\n{")
_ttyd_imgui_swap("    bool inside_word = true;\n"
    "    bool inside_word = true;\n    unsigned int prev_c = 0; // (Paper Cut: the letter before, for CJK breaks)\n")
_ttyd_imgui_swap("                line_width = word_width = blank_width = 0.0f;\n                inside_word = true;\n"
    "                line_width = word_width = blank_width = 0.0f;\n                inside_word = true;\n                prev_c = 0;\n")
_ttyd_imgui_swap("            word_width += char_width;\n            if (inside_word)\n            {\n                word_end = next_s;\n            }\n            else\n            {\n                prev_word_end = word_end;\n"
    "            if (prev_c != 0 && ImTtydCjkBreakBetween(prev_c, c))\n                inside_word = false;\n            word_width += char_width;\n            if (inside_word)\n            {\n                word_end = next_s;\n            }\n            else\n            {\n                prev_word_end = word_end;\n                word_end = next_s; // (a one-letter word ends after itself: the next break comes after it)\n")
_ttyd_imgui_swap("        s = next_s;\n    }\n\n    // Wrap_width is too small"
    "        prev_c = c;\n        s = next_s;\n    }\n\n    // Wrap_width is too small")
if(NOT _ttyd_ok)
    message(WARNING "imgui: this Dear ImGui's CalcWordWrapPositionA isn't 1.91.9b's: Chinese wraps as its own")
    return()
endif()
set(_ttyd_imgui_out "${CMAKE_BINARY_DIR}/imgui_cjk/imgui_draw.cpp")
# (written only when changed: a configure doesn't rebuild Dear ImGui)
file(WRITE "${_ttyd_imgui_out}.new" "${_d}")
file(COPY_FILE "${_ttyd_imgui_out}.new" "${_ttyd_imgui_out}" ONLY_IF_DIFFERENT)
set(_ttyd_imgui_swapped "")
foreach(_f IN LISTS _ttyd_imgui_sources)
    if(_f STREQUAL _ttyd_imgui_draw)
        list(APPEND _ttyd_imgui_swapped "${_ttyd_imgui_out}")
    else()
        list(APPEND _ttyd_imgui_swapped "${_f}")
    endif()
endforeach()
set_property(TARGET imgui PROPERTY SOURCES ${_ttyd_imgui_swapped})
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_ttyd_imgui_draw}"
    "${CMAKE_SOURCE_DIR}/port/patches/imgui/cjk_wrap.inc")
message(STATUS "imgui: CJK line breaks (cmake/ImguiCjkWrap.cmake)")
