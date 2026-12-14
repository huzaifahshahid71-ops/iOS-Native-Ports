// Export every function of the analysed PC executable for the PC/PS2 comparison.
//
// Writes two JSON-lines files into the output directory given as the first script argument:
//   records.jsonl  one object per function (address, size, Ghidra name and signature, calls in
//                  address order, strings, integer immediates, float/double constants loaded from
//                  memory, referenced globals, function pointers taken, data references to the
//                  function such as vtable slots)
//   decomp.jsonl   one object per function: {"addr": "...", "c": "<Ghidra decompiled C>"}
// A second argument "records" or "decomp" limits the run to one of the two. When decomp.jsonl
// already exists, functions it holds are skipped, so an interrupted run can be resumed.
// A third argument names a file of seed entry points (one hex address per line, '#' comments):
// code that only a data table reaches, which auto-analysis never made into functions (the 716
// script-interface functions behind the table at 0x7f1d20, functions the reviews found by hand).
// Each seed that is not yet a function is disassembled and made a function before the export.
// The project is opened read-only, so the seeds are applied again on every run.
//
// Run it through tools/pccompare/ghidra_export.sh (headless, read-only project).
// @category OpenBloodMoney
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.decompiler.parallel.DecompileConfigurer;
import ghidra.app.decompiler.parallel.DecompilerCallback;
import ghidra.app.decompiler.parallel.ParallelDecompiler;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.StringDataInstance;
import ghidra.program.model.lang.OperandType;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.scalar.Scalar;
import ghidra.program.model.symbol.*;
import ghidra.util.task.TaskMonitor;
import java.io.*;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.*;
import java.util.concurrent.atomic.AtomicInteger;

public class ExportPcFunctions extends GhidraScript {
    static String js(String s) {
        StringBuilder b = new StringBuilder("\"");
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            switch (c) {
                case '"': b.append("\\\""); break;
                case '\\': b.append("\\\\"); break;
                case '\n': b.append("\\n"); break;
                case '\r': b.append("\\r"); break;
                case '\t': b.append("\\t"); break;
                default:
                    if (c < 0x20 || c > 0x7e) b.append(String.format("\\u%04x", (int) c));
                    else b.append(c);
            }
        }
        return b.append('"').toString();
    }

    static String hex(Address a) { return String.format("%08x", a.getOffset()); }

    Memory mem;
    Listing listing;

    // The unpacked executable has a single RWX .text section holding code, constants and data,
    // so "code" means an address Ghidra disassembled, not an executable block.
    boolean isCode(Address a) {
        return listing.getInstructionContaining(a) != null;
    }

    String readCString(Address a) {
        try {
            StringBuilder sb = new StringBuilder();
            for (int i = 0; i < 512; i++) {
                int c = mem.getByte(a.add(i)) & 0xff;
                if (c == 0) break;
                if (c < 0x20 && c != '\n' && c != '\t' && c != '\r') return null;
                if (c > 0x7e) return null;
                sb.append((char) c);
            }
            return sb.length() >= 3 ? sb.toString() : null;
        } catch (Exception e) {
            return null;
        }
    }

    String stringAt(Address a) {
        Data d = listing.getDataAt(a);
        if (d != null && d.hasStringValue()) {
            String s = StringDataInstance.getStringDataInstance(d).getStringValue();
            if (s != null) return s;
        }
        if (d != null && d.isDefined() && !d.hasStringValue()) return null;
        return readCString(a);
    }

    void writeRecords(Path out) throws Exception {
        ReferenceManager refs = currentProgram.getReferenceManager();
        SymbolTable st = currentProgram.getSymbolTable();
        try (BufferedWriter w = Files.newBufferedWriter(out, StandardCharsets.UTF_8)) {
            FunctionIterator it = listing.getFunctions(true);
            while (it.hasNext() && !monitor.isCancelled()) {
                Function f = it.next();
                AddressSetView body = f.getBody();
                StringBuilder calls = new StringBuilder();
                StringBuilder callArgs = new StringBuilder();
                List<String> pending = new ArrayList<>();
                StringBuilder strs = new StringBuilder();
                StringBuilder ints = new StringBuilder();
                StringBuilder floats = new StringBuilder();
                StringBuilder globals = new StringBuilder();
                StringBuilder fnptrs = new StringBuilder();
                int insns = 0;
                InstructionIterator ii = listing.getInstructions(body, true);
                while (ii.hasNext()) {
                    Instruction ins = ii.next();
                    insns++;
                    if (ins.getMnemonicString().equalsIgnoreCase("PUSH")) {
                        String arg = null;
                        for (Reference r : ins.getReferencesFrom()) {
                            Address to = r.getToAddress();
                            if (to.isMemoryAddress() && !isCode(to)) {
                                String s = stringAt(to);
                                if (s != null) arg = "s" + s;
                            }
                        }
                        if (arg == null && (ins.getOperandType(0) & OperandType.SCALAR) != 0) {
                            Scalar sc = ins.getScalar(0);
                            if (sc != null) arg = "i" + sc.getUnsignedValue();
                        }
                        pending.add(arg == null ? "?" : arg);
                    }
                    String mn = ins.getMnemonicString().toUpperCase();
                    FlowType ft = ins.getFlowType();
                    boolean isCall = ft.isCall();
                    boolean isJump = ft.isJump();
                    if (isCall || (isJump && !ft.isConditional())) {
                        String tgt = null;
                        for (Reference r : ins.getReferencesFrom()) {
                            RefType rt = r.getReferenceType();
                            if (!(rt.isCall() || rt.isJump() || rt.isIndirect() || rt == RefType.READ)) continue;
                            Address to = r.getToAddress();
                            if (to.isExternalAddress()) {
                                Symbol s = st.getPrimarySymbol(to);
                                tgt = "ext:" + (s != null ? s.getName() : to.toString());
                                break;
                            }
                            if (!to.isMemoryAddress()) continue;
                            Function cf = getFunctionAt(to);
                            if (cf != null && (isCall || !body.contains(to))) {
                                tgt = hex(to);
                                if (cf.isExternal()) tgt = "ext:" + cf.getName();
                                break;
                            }
                            if (!isCode(to)) {
                                // call [IAT slot] or call [global function pointer]
                                Symbol s = st.getPrimarySymbol(to);
                                Reference[] ext = refs.getReferencesFrom(to);
                                if (ext.length > 0 && ext[0].getToAddress().isExternalAddress()) {
                                    Symbol es = st.getPrimarySymbol(ext[0].getToAddress());
                                    tgt = "ext:" + (es != null ? es.getName() : "?");
                                } else {
                                    tgt = "ptr:" + hex(to) + (s != null ? ":" + s.getName() : "");
                                }
                                break;
                            }
                        }
                        if (tgt == null && isCall) {
                            // indirect through a register: record the displacement (vtable slot offset)
                            String op = ins.getDefaultOperandRepresentation(0);
                            tgt = "ind:" + op.replace(' ', '_');
                        }
                        if (tgt != null && (isCall || !tgt.startsWith("ind:"))) {
                            if (calls.length() > 0) calls.append(',');
                            calls.append(js((isCall ? "" : "tail:") + tgt + "@" + hex(ins.getAddress())));
                            // pushed arguments since the previous call, last push first (= first argument)
                            if (callArgs.length() > 0) callArgs.append(',');
                            callArgs.append('[');
                            for (int k = pending.size() - 1; k >= 0; k--) {
                                callArgs.append(js(pending.get(k)));
                                if (k > 0) callArgs.append(',');
                            }
                            callArgs.append(']');
                        }
                        if (isCall) pending.clear();
                    }
                    // scalars
                    for (int op = 0; op < ins.getNumOperands(); op++) {
                        int t = ins.getOperandType(op);
                        if ((t & OperandType.SCALAR) != 0 && (t & OperandType.ADDRESS) == 0) {
                            Scalar sc = ins.getScalar(op);
                            if (sc != null) {
                                if (ints.length() > 0) ints.append(',');
                                ints.append(sc.getUnsignedValue());
                            }
                        } else if ((t & OperandType.DYNAMIC) != 0) {
                            // displacement scalars inside memory operands (struct offsets) are skipped
                        }
                    }
                    // memory references
                    for (Reference r : ins.getReferencesFrom()) {
                        if (r.isStackReference() || r.isRegisterReference()) continue;
                        Address to = r.getToAddress();
                        if (!to.isMemoryAddress() || mem.getBlock(to) == null) continue;
                        RefType rt = r.getReferenceType();
                        if (rt.isFlow()) continue;
                        if (isCode(to)) {
                            Function pf = getFunctionAt(to);
                            if (pf != null && !body.contains(to)) {
                                if (fnptrs.length() > 0) fnptrs.append(',');
                                fnptrs.append(js(hex(to)));
                            }
                            continue;
                        }
                        String s = stringAt(to);
                        if (s != null) {
                            if (strs.length() > 0) strs.append(',');
                            strs.append(js(s));
                            continue;
                        }
                        String opr = ins.toString();
                        boolean fpu = mn.startsWith("F") || mn.endsWith("SS") || mn.endsWith("SD")
                                || mn.startsWith("COMIS") || mn.startsWith("UCOMIS") || mn.startsWith("CVT");
                        if (fpu) {
                            try {
                                String val = null;
                                // Ghidra prints "float ptr"/"double ptr" once analysis typed the constant
                                if (opr.contains("qword ptr") || opr.contains("double ptr") || mn.endsWith("SD")) {
                                    if (!mn.startsWith("FI")) val = "d" + Double.toString(Double.longBitsToDouble(mem.getLong(to)));
                                } else if (opr.contains("dword ptr") || opr.contains("float ptr") || mn.endsWith("SS")) {
                                    if (!mn.startsWith("FI")) val = "f" + Float.toString(Float.intBitsToFloat(mem.getInt(to)));
                                }
                                if (val != null) {
                                    if (floats.length() > 0) floats.append(',');
                                    floats.append(js(val + "@" + hex(to)));
                                    continue;
                                }
                            } catch (MemoryAccessException e) {
                                // uninitialised (.bss): treat as a global
                            }
                        }
                        Symbol s2 = st.getPrimarySymbol(to);
                        if (globals.length() > 0) globals.append(',');
                        globals.append(js(hex(to) + (s2 != null && !s2.isDynamic() ? ":" + s2.getName() : "")
                                + (rt.isWrite() ? ":w" : "")));
                    }
                }
                // data references to the entry (vtable slots, function pointer tables)
                StringBuilder dataRefs = new StringBuilder();
                for (Reference r : refs.getReferencesTo(f.getEntryPoint())) {
                    Address from = r.getFromAddress();
                    if (!from.isMemoryAddress() || isCode(from)) continue;
                    if (dataRefs.length() > 0) dataRefs.append(',');
                    dataRefs.append(js(hex(from)));
                }
                String thunkTarget = "";
                if (f.isThunk()) {
                    Function t = f.getThunkedFunction(false);
                    if (t != null) thunkTarget = t.isExternal() ? "ext:" + t.getName() : hex(t.getEntryPoint());
                }
                w.write("{\"addr\":" + js(hex(f.getEntryPoint()))
                        + ",\"min\":" + js(hex(body.getMinAddress()))
                        + ",\"max\":" + js(hex(body.getMaxAddress()))
                        + ",\"size\":" + body.getNumAddresses()
                        + ",\"insns\":" + insns
                        + ",\"name\":" + js(f.getName(true))
                        + ",\"thunk\":" + js(thunkTarget)
                        + ",\"cc\":" + js(String.valueOf(f.getCallingConventionName()))
                        + ",\"sig\":" + js(f.getSignature().getPrototypeString())
                        + ",\"calls\":[" + calls + "]"
                        + ",\"callargs\":[" + callArgs + "]"
                        + ",\"strings\":[" + strs + "]"
                        + ",\"ints\":[" + ints + "]"
                        + ",\"floats\":[" + floats + "]"
                        + ",\"globals\":[" + globals + "]"
                        + ",\"fnptrs\":[" + fnptrs + "]"
                        + ",\"datarefs\":[" + dataRefs + "]}\n");
            }
        }
        println("wrote " + out);
    }

    void writeDecomp(Path out) throws Exception {
        Set<String> done = new HashSet<>();
        if (Files.exists(out)) {
            try (BufferedReader r = Files.newBufferedReader(out, StandardCharsets.UTF_8)) {
                String line;
                while ((line = r.readLine()) != null) {
                    if (line.startsWith("{\"addr\":\"") && line.length() > 17) done.add(line.substring(9, 17));
                }
            }
        }
        List<Function> todo = new ArrayList<>();
        for (Function f : listing.getFunctions(true)) {
            if (f.isExternal() || f.isThunk()) continue;
            if (!done.contains(hex(f.getEntryPoint()))) todo.add(f);
        }
        println("decompiling " + todo.size() + " functions (" + done.size() + " already done)");
        final Program prog = currentProgram;
        DecompileConfigurer cfg = new DecompileConfigurer() {
            @Override
            public void configure(DecompInterface d) {
                DecompileOptions o = new DecompileOptions();
                o.grabFromProgram(prog);
                d.setOptions(o);
                d.toggleCCode(true);
                d.toggleSyntaxTree(false);
                d.setSimplificationStyle("decompile");
            }
        };
        DecompilerCallback<String> cb = new DecompilerCallback<String>(prog, cfg) {
            @Override
            public String process(DecompileResults res, TaskMonitor m) throws Exception {
                Function f = res.getFunction();
                String c;
                if (res.decompileCompleted() && res.getDecompiledFunction() != null) {
                    c = res.getDecompiledFunction().getC();
                } else {
                    c = "/* decompilation failed: " + res.getErrorMessage() + " */\n";
                }
                return "{\"addr\":" + js(hex(f.getEntryPoint())) + ",\"c\":" + js(c) + "}\n";
            }
        };
        cb.setTimeout(120);
        final AtomicInteger n = new AtomicInteger();
        try (BufferedWriter w = Files.newBufferedWriter(out, StandardCharsets.UTF_8,
                StandardOpenOption.CREATE, StandardOpenOption.APPEND)) {
            ParallelDecompiler.decompileFunctions(cb, prog, todo.iterator(), s -> {
                synchronized (w) {
                    try {
                        w.write(s);
                        if (n.incrementAndGet() % 500 == 0) {
                            w.flush();
                            println("decompiled " + n.get());
                        }
                    } catch (IOException e) {
                        throw new UncheckedIOException(e);
                    }
                }
            }, monitor);
        } finally {
            cb.dispose();
        }
        println("wrote " + out + " (" + n.get() + " new)");
    }

    void seedFunctions(Path seeds) throws Exception {
        int made = 0, already = 0, inside = 0, failed = 0;
        List<Address> todo = new ArrayList<>();
        for (String line : Files.readAllLines(seeds, StandardCharsets.UTF_8)) {
            String t = line.replaceAll("#.*", "").trim();
            if (t.isEmpty()) continue;
            todo.add(toAddr(Long.parseLong(t.replaceFirst("^0x", ""), 16)));
        }
        for (Address a : todo) {
            if (getFunctionAt(a) != null) { already++; continue; }
            Function c = getFunctionContaining(a);
            if (c != null) {
                // a seed inside another function's body: leave that function alone
                inside++;
                println("seed " + hex(a) + " is inside " + c.getName() + " at " + hex(c.getEntryPoint()));
                continue;
            }
            if (getInstructionAt(a) == null) {
                Data d = getDataContaining(a);
                if (d != null && d.isDefined()) clearListing(d.getMinAddress(), d.getMaxAddress());
                if (!disassemble(a)) { failed++; println("seed " + hex(a) + ": disassembly failed"); continue; }
            }
            Function f = createFunction(a, null);
            if (f == null) { failed++; println("seed " + hex(a) + ": createFunction failed"); }
            else made++;
        }
        println("seeds: " + todo.size() + " read, " + made + " functions made, " + already + " already functions, "
                + inside + " inside another function, " + failed + " failed");
    }

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        Path dir = Paths.get(args.length > 0 ? args[0] : ".");
        String what = args.length > 1 ? args[1] : "all";
        Files.createDirectories(dir);
        mem = currentProgram.getMemory();
        listing = currentProgram.getListing();
        if (args.length > 2 && Files.exists(Paths.get(args[2]))) seedFunctions(Paths.get(args[2]));
        if (!what.equals("decomp")) writeRecords(dir.resolve("records.jsonl"));
        if (!what.equals("records")) writeDecomp(dir.resolve("decomp.jsonl"));
    }
}
