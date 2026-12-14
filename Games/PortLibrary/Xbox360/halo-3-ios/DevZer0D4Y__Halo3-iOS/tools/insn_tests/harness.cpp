// Runs XenonRecomp's instruction emitter on raw PowerPC words, for the
// instruction tests in this folder (run_tests.py). Input: one test per line,
// "<name> <hex word> <hex word> ...", the words being one function ending in
// blr. Output: a C++ file with a function test_<name> per test.
#include "pch.h"
#include "recompiler.h"

#include <cstdio>
#include <sstream>

int main(int argc, char* argv[])
{
    if (argc < 3)
    {
        fprintf(stderr, "Usage: insn_harness <tests.txt> <out.cpp> [--disasm]\n");
        return 1;
    }
    const bool disasm = argc > 3 && strcmp(argv[3], "--disasm") == 0;

    std::ifstream in(argv[1]);
    std::string line;
    std::string out = "#include \"insn_test_config.h\"\n#include <ppc_context.h>\n\n";
    bool ok = true;
    size_t base = 0x82000000;

    while (std::getline(in, line))
    {
        std::istringstream fields(line);
        std::string name;
        if (!(fields >> name) || name[0] == '#')
            continue;

        std::vector<uint32_t> words;
        std::string word;
        while (fields >> word)
            words.push_back(ByteSwap(uint32_t(std::stoul(word, nullptr, 16))));

        Recompiler recompiler;
        auto* data = new uint8_t[words.size() * 4];
        memcpy(data, words.data(), words.size() * 4);
        recompiler.image.base = base;
        recompiler.image.size = uint32_t(words.size() * 4);
        recompiler.image.Map(".text", base, recompiler.image.size, SectionFlags_Code, data);

        if (disasm)
        {
            for (size_t i = 0; i < words.size(); i++)
            {
                ppc_insn insn;
                ppc::Disassemble(&words[i], 4, base + i * 4, insn);
                printf("%s %zu %s %s\n", name.c_str(), i, insn.opcode ? insn.opcode->name : "?", insn.op_str);
            }
        }

        Function fn{ base, words.size() * 4 };
        // A known callee for the call tests, 0x800 bytes in.
        recompiler.image.symbols.emplace("test_callee", base + 0x800, 4, Symbol_Function);
        recompiler.image.symbols.emplace(fmt::format("test_{}", name), base, fn.size, Symbol_Function);
        if (!recompiler.Recompile(fn))
        {
            fprintf(stderr, "%s: recompile failed\n", name.c_str());
            ok = false;
        }
        out += recompiler.out;
        base += 0x1000;
    }

    std::ofstream(argv[2]) << out;
    return ok ? 0 : 1;
}
