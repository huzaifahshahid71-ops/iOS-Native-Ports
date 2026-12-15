#ifndef OPENBLOOD_INCLUDE_ASM_H
#define OPENBLOOD_INCLUDE_ASM_H

// Each marker is an address-based identity, independent of C++ name mangling.
// The assembler includes the file itself: edits to its words affect the build.
#if !defined(OPENBLOOD_TARGET_PS2)
// Only used by native tests of the already recovered C++ methods.
#define INCLUDE_ASM(path, marker)
#else
#define OB_STRINGIFY_(x) #x
#define OB_STRINGIFY(x) OB_STRINGIFY_(x)
#define INCLUDE_ASM(path, marker) \
    __asm__(".pushsection .text.openblood_asm,\"ax\",@progbits\n" \
            ".set push\n.set noreorder\n.set noat\n.balign 4\n" \
            ".globl " OB_STRINGIFY(marker) "\n" \
                                           ".type " OB_STRINGIFY(marker) ",@function\n" OB_STRINGIFY(marker) ":\n.include \"" path "\"\n" \
                                                                                                             ".size " OB_STRINGIFY(marker) ",.-" OB_STRINGIFY(marker) "\n" \
                                                                                                                                                                      ".set pop\n.popsection\n")
#endif

#endif
