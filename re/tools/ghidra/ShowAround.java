// Print function count and the disassembly around given addresses (script args, hex).
// @category EMS3132
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;

public class ShowAround extends GhidraScript {
    @Override
    protected void run() throws Exception {
        println("functions: " + currentProgram.getFunctionManager().getFunctionCount());
        for (String s : getScriptArgs()) {
            Address a = toAddr(Long.parseLong(s, 16));
            Function f = getFunctionContaining(a);
            println("=== " + a + " in " + (f == null ? "<no function>" : f.getName() + " @" + f.getEntryPoint()));
            Instruction ins = getInstructionContaining(a);
            if (ins == null) { disassemble(a); ins = getInstructionContaining(a); }
            if (ins == null) { println("  not disassembled"); continue; }
            for (int i = 0; i < 12 && ins.getPrevious() != null; i++) ins = ins.getPrevious();
            for (int i = 0; i < 28 && ins != null; i++, ins = ins.getNext()) {
                String refs = "";
                for (var r : ins.getReferencesFrom()) refs += " ->" + r.getToAddress();
                println("  " + ins.getAddress() + ": " + ins + refs);
            }
        }
    }
}
