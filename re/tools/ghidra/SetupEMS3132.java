// Pre-analysis setup for a 256 KB EMS3132 image loaded at 0x100000:
// mirror segment 0 (vectors and boot code) onto the flash, set the DPP values
// the startup code uses, and disassemble from the C167 vector table.
// @category EMS3132
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.*;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.SourceType;
import java.math.BigInteger;

public class SetupEMS3132 extends GhidraScript {
    static final long FLASH = 0x100000, FLASH_LEN = 0x40000;

    @Override
    protected void run() throws Exception {
        Memory mem = currentProgram.getMemory();
        if (mem.getBlock(toAddr(0)) == null) {
            MemoryBlock b = mem.createByteMappedBlock("seg0_mirror", toAddr(0), toAddr(FLASH), 0xC000, false);
            b.setRead(true); b.setExecute(true); b.setWrite(false);
        }
        // Main code segments 0x10-0x13 and the mirror: DPP values from the reset code.
        ProgramContext ctx = currentProgram.getProgramContext();
        long[][] ranges = { {0, 0xBFFF}, {FLASH, FLASH + FLASH_LEN - 1} };
        long[] dpp = { 0x42, 0x44, 0x43, 0x03 };
        for (long[] r : ranges) {
            for (int i = 0; i < 4; i++) {
                Register reg = currentProgram.getRegister("DPP" + i);
                ctx.setValue(reg, toAddr(r[0]), toAddr(r[1]), BigInteger.valueOf(dpp[i]));
            }
        }
        // C167 vector table: 4 bytes per entry, 0x00-0x1FF (trap numbers 0-0x7F).
        for (int v = 0; v < 0x80; v++) {
            Address va = toAddr(v * 4L);
            int op = mem.getByte(va) & 0xff;
            if (op != 0xfa) continue; // JMPS seg, offset
            new DisassembleCommand(va, null, true).applyTo(currentProgram, monitor);
            Instruction ins = getInstructionAt(va);
            if (ins == null) continue;
            for (Address t : ins.getFlows()) {
                String name = v == 0 ? "reset_entry" : String.format("isr_vec_%02x", v);
                createLabel(t, name, true, SourceType.USER_DEFINED);
                new DisassembleCommand(t, null, true).applyTo(currentProgram, monitor);
                if (getFunctionAt(t) == null) createFunction(t, name);
            }
        }
        println("EMS3132 setup done: mirror 0x0-0xBFFF -> 0x100000, DPP0..3 = 42,44,43,03");
    }
}
