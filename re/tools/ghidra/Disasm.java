// Disassemble linear ranges: args are pairs "starthex count".
// @category EMS3132
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;

public class Disasm extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] a = getScriptArgs();
        for (int k = 0; k + 1 < a.length; k += 2) {
            Address p = toAddr(Long.parseLong(a[k], 16));
            int n = Integer.parseInt(a[k + 1]);
            println("##### " + p);
            for (int i = 0; i < n; i++) {
                Instruction ins = getInstructionAt(p);
                if (ins == null) { disassemble(p); ins = getInstructionAt(p); }
                if (ins == null) { println(p + ": ??"); break; }
                println(p + ": " + ins);
                p = ins.getMaxAddress().next();
            }
        }
    }
}
