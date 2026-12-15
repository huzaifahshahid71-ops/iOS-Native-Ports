import shutil
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/port"))

import script_views as sv

CLANG = shutil.which("clang")


def record(name, size, *leaves):
    return sv.Record(name, size, [(path, offset, None, ctype, path.split(".")[-1]) for path, offset, ctype in leaves])


# A callee frame on the EE and on the host: a 0x14/0x20-byte header, a result word, then a
# pointer-width target and a FUNCTIONCONTROLLER pointer.
REAL32 = record("Callee_Frame", 0x20, ("result", 0x14, "int"), ("target", 0x18, "unsigned int"),
                ("followUp", 0x1C, "const struct _FUNCTIONCONTROLLER *"))
REAL64 = record("Callee_Frame", 0x38, ("result", 0x20, "int"), ("target", 0x28, "unsigned long"),
                ("followUp", 0x30, "const struct _FUNCTIONCONTROLLER *"))


def views(view32, view64):
    return {"Callee_Frame": REAL32, view32.name: view32}, {"Callee_Frame": REAL64, view64.name: view64}


class ScriptViewsTest(unittest.TestCase):
    def test_rewrite_makes_local_types_unique(self):
        text = ("f32 A(ScriptState *pSS) {\n    typedef struct { REF x; } View;\n    View *v = 0;\n    return 0.0f;\n}\n"
                "f32 B(ScriptState *pSS) {\n    struct View { REF y; };\n    struct View *v = 0;\n    return v->y;\n}\n")
        new, renames = sv.rewrite(text, 7)
        self.assertEqual(sorted(original for original, _, _ in renames.values()), ["View", "View"])
        self.assertEqual({function for _, function, _ in renames.values()}, {"A", "B"})
        self.assertEqual(new.count("\n"), text.count("\n"))
        self.assertNotIn(" View ", new.replace("struct View__", ""))
        self.assertIn("v->y", new)

    def test_matching_view_has_no_problem(self):
        r32, r64 = views(record("V", 0x20, ("result", 0x14, "int"), ("target", 0x18, "unsigned int")),
                         record("V", 0x30, ("result", 0x20, "int"), ("target", 0x28, "unsigned long")))
        self.assertEqual(sv.compare("V", "Callee_Frame", r32, r64, {"target"}, None, True), [])

    def test_word_over_a_pointer_width_slot_moves_the_field(self):
        r32, r64 = views(record("V", 0x1C, ("result", 0x14, "int"), ("target", 0x18, "unsigned int")),
                         record("V", 0x28, ("result", 0x20, "int"), ("target", 0x24, "unsigned int")))
        problems = sv.compare("V", "Callee_Frame", r32, r64, {"target"}, None, True)
        self.assertEqual(len(problems), 1)
        self.assertTrue(problems[0].startswith("[offset]"), problems)

    def test_narrow_load_is_fine_and_narrow_store_is_not(self):
        r32, r64 = views(record("V", 0x20, ("result", 0x14, "int"), ("gap", 0x18, "unsigned int"),
                                ("options", 0x1C, "int")),
                         record("V", 0x38, ("result", 0x20, "int"), ("gap", 0x28, "unsigned long"),
                                ("options", 0x30, "int")))
        self.assertEqual(sv.compare("V", "Callee_Frame", r32, r64, {"options"}, None, False), [])
        problems = sv.compare("V", "Callee_Frame", r32, r64, {"options"}, None, True)
        self.assertEqual(len(problems), 1)
        self.assertTrue(problems[0].startswith("[narrow]"), problems)

    def test_wide_field_over_a_word(self):
        r32, r64 = views(record("V", 0x18, ("result", 0x14, "long")), record("V", 0x28, ("result", 0x20, "long")))
        problems = sv.compare("V", "Callee_Frame", r32, r64, {"result"}, None, False)
        self.assertEqual(len(problems), 1)
        self.assertTrue(problems[0].startswith("[wide]"), problems)
        # a byte read through *(u8 *)& is as wide as the byte
        self.assertEqual(sv.compare("V", "Callee_Frame", r32, r64, {"result"}, "u8", False), [])

    def test_member_uses_and_access(self):
        body = "{ V *v = (V *)pFrame->m_pNextVariables; v->target = 3; x = *(u8 *)&v->result; SF.Free(v); }"
        start = body.index("v =")
        uses = sv.member_uses(body, "v", start + 1, len(body))
        self.assertEqual([member for member, _ in uses], ["target", "result"])
        store, load = (sv.access_at(body, at, at + 1) for _, at in uses)
        self.assertEqual(store, (None, True))
        self.assertEqual(load, ("u8", False))

    def test_callees_for_a_store_and_a_load(self):
        body = ("{ switch (i) { case 1: args->target = 1; __ob_rt_call(pSS, pFrame, 2, &Walk_fc); return 0; "
                "case 2: r = args->result; __ob_rt_call(pSS, pFrame, 3, &Turn_fc); return 0; } }")
        context = {"text": body, "table": None, "tables": {}}
        self.assertEqual(sv.callees_at(body, body.index("args->target"), context, True), ["Walk_fc"])
        self.assertEqual(sorted(sv.callees_at(body, body.index("args->result"), context, False)),
                         ["Turn_fc", "Walk_fc"])

    def test_int_store_to_a_pointer_member(self):
        r32, r64 = {"Callee_Frame": REAL32}, {"Callee_Frame": REAL64}
        view = sv.View("M00", None, "F", 1, "Callee_Frame", "next", None, 0, {"followUp"})
        view.access_type, view.write = "s32", True
        problems = sv.narrow_access(view, r32, r64)
        self.assertEqual(len(problems), 1)
        self.assertTrue(problems[0].startswith("[narrow]"), problems)
        view.write = False
        self.assertEqual(sv.narrow_access(view, r32, r64), [])

    def test_pointer_fixup_over_an_int(self):
        text = ("static unsigned short F_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(Callee_Frame, result), "
                "SC_MEMBER_END(Callee_Frame, result), FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(Callee_Frame, followUp), "
                "SC_MEMBER_END(Callee_Frame, followUp), FIXUP_END };")
        self.assertEqual(len(list(sv.fixup_ranges(text))), 2)
        problems = sv.fixup_problems(text, {"Callee_Frame": REAL32}, {"Callee_Frame": REAL64})
        self.assertEqual(len(problems), 1)
        self.assertIn("Callee_Frame.result", problems[0])

    def test_frame_sized_by_a_byte_count(self):
        # a caller allocates its callee's frame with the EE size, through an enumerator
        text = ("f32 Caller(ScriptState *pSS) {\n"
                "    enum { MinimumFrame = 0x20 };\n"
                "    u16 capacity = MinimumFrame;\n"
                "    LocalVarEntry *pFrame = __ob_rt_frame(pSS);\n"
                "    pFrame->m_pNextVariables = SF.Alloc(capacity);\n"
                "    __ob_rt_call(pSS, pFrame, 2, &Callee_fc);\n"
                "    return SC_CONTINUE;\n}\n")
        controllers = {"Callee_fc": ("Callee", "Callee_Frame")}
        context = {"text": text, "table": None, "tables": {}}
        problems = sv.frame_size_problems(text, {"Callee_Frame": REAL32}, {"Callee_Frame": REAL64}, controllers, context)
        self.assertEqual(len(problems), 1)
        self.assertIn("[frame size]", problems[0][2])
        fixed = text.replace("MinimumFrame = 0x20", "MinimumFrame = sizeof(Callee_Frame)")
        self.assertEqual(sv.frame_size_problems(fixed, {"Callee_Frame": REAL32}, {"Callee_Frame": REAL64},
                                                controllers, dict(context, text=fixed)), [])

    def test_enumerator_written_as_an_expression(self):
        self.assertEqual(sv.constant_value("SlotMoveToPos", "enum { SlotMoveToPos = 0x70 / 4, Other = 2 };", ""), 28)

    def test_windows_bitfield_layout(self):
        linux = {"V": record("V", 12, ("count", 1, "unsigned char"), ("target", 8, "unsigned int"))}
        windows = {"V": record("V", 16, ("count", 4, "unsigned char"), ("target", 12, "unsigned int"))}
        problems = sv.windows_layout_problems(linux, windows, {})
        self.assertEqual(len(problems), 1)
        self.assertIn("[windows layout]", problems[0])
        self.assertEqual(sv.windows_layout_problems(linux, linux, {}), [])

    @unittest.skipUnless(CLANG, "clang is not installed")
    def test_hideout_views_agree(self):
        result = subprocess.run([sys.executable, str(ROOT / "tools/port/script_views.py"), "HIDEOUT", "--clang", CLANG],
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn(" 0 problems", result.stdout)


if __name__ == "__main__":
    unittest.main()
