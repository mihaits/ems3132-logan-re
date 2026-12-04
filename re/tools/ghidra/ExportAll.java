// Export the whole program for offline analysis. Arg 0: output directory.
//  functions.tsv  entry, name, size, #callers, callers, callees
//  callgraph.tsv  caller -> callee edges
//  memrefs.tsv    function, kind (R/W), target (RAM/SFR/CAL/PROG), address, instruction address
//  decomp/<seg>_<blk>.c  decompiled C, one file per 16 KB block, each function with a header
//  disasm/<seg>_<blk>.s  disassembly listing per 16 KB block
// @category EMS3132
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;

public class ExportAll extends GhidraScript {
    static String kind(long a) {
        if (a >= 0x108000 && a < 0x110000) return "CAL";
        if (a >= 0x110000 && a < 0x140000) return "PROG";
        if (a >= 0xF000 && a < 0x10000) return (a >= 0xFE00 || (a >= 0xF000 && a < 0xF200)) ? "SFR" : "RAM";
        if (a >= 0xC000 && a < 0xF000) return "RAM";
        if (a < 0xC000 || (a >= 0x100000 && a < 0x108000)) return "BOOT";
        return "OTHER";
    }

    @Override
    protected void run() throws Exception {
        File dir = new File(getScriptArgs()[0]);
        new File(dir, "decomp").mkdirs();
        new File(dir, "disasm").mkdirs();
        FunctionManager fm = currentProgram.getFunctionManager();
        PrintWriter ft = new PrintWriter(new File(dir, "functions.tsv"), "UTF-8");
        PrintWriter cg = new PrintWriter(new File(dir, "callgraph.tsv"), "UTF-8");
        PrintWriter mr = new PrintWriter(new File(dir, "memrefs.tsv"), "UTF-8");
        ft.println("entry\tname\tsize\tncallers\tcallers\tcallees");
        Map<String, PrintWriter> dec = new TreeMap<>(), asm = new TreeMap<>();
        DecompInterface di = new DecompInterface();
        DecompileOptions opt = new DecompileOptions();
        di.setOptions(opt);
        di.openProgram(currentProgram);
        int n = 0, fail = 0;
        for (Function f : fm.getFunctions(true)) {
            monitor.checkCancelled();
            long e = f.getEntryPoint().getOffset();
            String blk = String.format("%06x", e & ~0x3fffL);
            Set<Function> callers = f.getCallingFunctions(monitor), callees = f.getCalledFunctions(monitor);
            StringBuilder cs = new StringBuilder(), ce = new StringBuilder();
            for (Function c : callers) cs.append(c.getEntryPoint()).append(' ');
            for (Function c : callees) { ce.append(c.getEntryPoint()).append(' '); cg.println(f.getEntryPoint() + "\t" + c.getEntryPoint()); }
            ft.println(f.getEntryPoint() + "\t" + f.getName() + "\t" + f.getBody().getNumAddresses() + "\t" + callers.size()
                    + "\t" + cs.toString().trim() + "\t" + ce.toString().trim());
            // memory references + disassembly
            PrintWriter as = asm.computeIfAbsent(blk, k -> open(dir, "disasm/" + k + ".s"));
            as.println("\n;;;; " + f.getName() + " @ " + f.getEntryPoint() + "  callers: " + cs.toString().trim());
            for (Instruction ins : currentProgram.getListing().getInstructions(f.getBody(), true)) {
                as.println(ins.getAddress() + ":  " + ins);
                for (Reference r : ins.getReferencesFrom()) {
                    if (r.getReferenceType().isFlow()) continue;
                    long t = r.getToAddress().getOffset();
                    String m = ins.getMnemonicString().toLowerCase();
                    boolean w = r.getOperandIndex() == 0 && !(m.startsWith("cmp") || m.startsWith("j") || m.startsWith("push"))
                            && !m.startsWith("calls");
                    mr.println(f.getEntryPoint() + "\t" + (w ? "W" : "R") + "\t" + kind(t) + "\t" + String.format("%06x", t) + "\t" + ins.getAddress());
                }
            }
            // decompiled C
            PrintWriter dc = dec.computeIfAbsent(blk, k -> open(dir, "decomp/" + k + ".c"));
            dc.println("\n//////// " + f.getName() + " @ " + f.getEntryPoint() + "  size " + f.getBody().getNumAddresses());
            dc.println("// callers: " + cs.toString().trim());
            DecompileResults r = di.decompileFunction(f, 60, monitor);
            if (r.decompileCompleted() && r.getDecompiledFunction() != null) dc.println(r.getDecompiledFunction().getC());
            else { dc.println("// DECOMPILE FAILED: " + r.getErrorMessage()); fail++; }
            n++;
        }
        for (PrintWriter p : dec.values()) p.close();
        for (PrintWriter p : asm.values()) p.close();
        ft.close(); cg.close(); mr.close();
        println("exported " + n + " functions, decompile failures " + fail);
    }

    PrintWriter open(File dir, String name) {
        try { return new PrintWriter(new File(dir, name), "UTF-8"); } catch (Exception e) { throw new RuntimeException(e); }
    }
}
