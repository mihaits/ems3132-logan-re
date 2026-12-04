// Disassemble from the reset vector and print the startup code (DPP/SYSCON setup).
// @category EMS3132
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;

public class DumpStartup extends GhidraScript {
    @Override
    protected void run() throws Exception {
        Address reset = toAddr(0);
        new DisassembleCommand(reset, null, true).applyTo(currentProgram, monitor);
        Instruction ins = getInstructionAt(reset);
        println("RESET: " + (ins == null ? "none" : ins.toString()));
        Address target = (ins != null && ins.getFlows().length > 0) ? ins.getFlows()[0] : null;
        if (target == null) return;
        createFunction(target, "reset_entry");
        new DisassembleCommand(target, null, true).applyTo(currentProgram, monitor);
        Address a = target;
        for (int i = 0; i < 120; i++) {
            Instruction x = getInstructionAt(a);
            if (x == null) { println(a + ": <no instruction>"); break; }
            println(a + ": " + x.toString());
            a = x.getFallThrough();
            if (a == null) {
                Address[] f = x.getFlows();
                if (f.length == 0) break;
                a = f[0];
                println("   -> " + a);
            }
        }
    }
}
