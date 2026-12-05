// List every call to the EMS3132 axis-search / map-lookup routines in program order,
// with the value loaded into R12 (table/axis pointer) and R13 (input) before the call.
// Output: TSV lines "site<TAB>function<TAB>routine<TAB>r12<TAB>r13" to the file given as arg 0.
// Optional arg 1: TSV "address<TAB>routine" replacing the built-in E2 routine addresses (for another version).
// @category EMS3132
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.lang.Register;
import java.io.PrintWriter;
import java.util.*;

public class TableRefs extends GhidraScript {
    static final Map<Long, String> R = new LinkedHashMap<>();
    static {
        R.put(0x13e372L, "rowaxis_b");   // byte row axis, interpolating
        R.put(0x13e416L, "rowaxis_w");   // word row axis, interpolating
        R.put(0x13e576L, "rowaxis_bi");  // byte row axis, index only
        R.put(0x13e3c2L, "colaxis_b");   // byte column axis (sets width)
        R.put(0x13e464L, "map1d_b");
        R.put(0x13e480L, "map1d_w");
        R.put(0x13e49aL, "map2d_b");
        R.put(0x13e4e8L, "map2d_w");
        R.put(0x13e59cL, "map1d_w_noint");
        R.put(0x13db24L, "row_restore");
        R.put(0x13db42L, "row_save");
        R.put(0x13da38L, "eq1d_b");   // r12 table, r13 -> step byte, r14 input
        R.put(0x13da78L, "eq2d_b");   // r12 table, r13 -> [row step, col step], r14 row input, r15 col input
    }

    String srcOf(Instruction call, String reg) {
        Instruction p = call.getPrevious();
        for (int i = 0; i < 14 && p != null; i++, p = p.getPrevious()) {
            if (p.getFlowType().isCall() || p.getFlowType().isTerminal()) return "?";
            String m = p.getMnemonicString().toLowerCase();
            Object[] ops0 = p.getOpObjects(0);
            if (ops0.length == 1 && ops0[0] instanceof Register && ((Register) ops0[0]).getName().equalsIgnoreCase(reg)) {
                if (m.startsWith("mov")) return p.toString().replaceFirst("^\\S+\\s+\\S+?,", "").trim();
                return "(" + p.toString() + ")";
            }
        }
        return "?";
    }

    @Override
    protected void run() throws Exception {
        PrintWriter out = new PrintWriter(getScriptArgs()[0], "UTF-8");
        if (getScriptArgs().length > 1) {
            R.clear();
            for (String l : java.nio.file.Files.readAllLines(java.nio.file.Paths.get(getScriptArgs()[1]))) {
                String[] p = l.trim().split("\t");
                if (p.length >= 2 && !p[0].startsWith("#")) R.put(Long.parseLong(p[0], 16), p[1]);
            }
        }
        int n = 0;
        InstructionIterator it = currentProgram.getListing().getInstructions(true);
        while (it.hasNext()) {
            Instruction ins = it.next();
            if (!ins.getFlowType().isCall()) continue;
            for (Address t : ins.getFlows()) {
                String name = R.get(t.getOffset());
                if (name == null) continue;
                Function f = getFunctionContaining(ins.getAddress());
                out.println(ins.getAddress() + "\t" + (f == null ? "-" : f.getEntryPoint().toString()) + "\t" + name
                        + "\t" + srcOf(ins, "r12") + "\t" + srcOf(ins, "r13")
                        + "\t" + srcOf(ins, "r14") + "\t" + srcOf(ins, "r15"));
                n++;
            }
        }
        out.close();
        println("calls written: " + n);
    }
}
