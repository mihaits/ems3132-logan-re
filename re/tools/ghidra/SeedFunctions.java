// Seed code: every CALLS/JMPS target in the flash (segments 0x10-0x13) becomes a function.
// @category EMS3132
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.mem.Memory;
import java.util.TreeSet;

public class SeedFunctions extends GhidraScript {
    @Override
    protected void run() throws Exception {
        Memory mem = currentProgram.getMemory();
        TreeSet<Long> targets = new TreeSet<>();
        for (long a = 0x110000; a < 0x13FFFC; a += 2) {
            int op = mem.getByte(toAddr(a)) & 0xff;
            if (op != 0xDA) continue; // CALLS seg, caddr
            int seg = mem.getByte(toAddr(a + 1)) & 0xff;
            if (seg < 0x10 || seg > 0x13) continue;
            long t = ((long) seg << 16) | (mem.getShort(toAddr(a + 2)) & 0xffff);
            if ((t & 1) != 0) continue;
            if ((mem.getByte(toAddr(t)) & 0xff) == 0xff && (mem.getByte(toAddr(t + 1)) & 0xff) == 0xff) continue;
            targets.add(t);
        }
        int made = 0;
        for (long t : targets) {
            Address ta = toAddr(t);
            if (getFunctionAt(ta) == null) {
                disassemble(ta);
                if (createFunction(ta, null) != null) made++;
            }
        }
        println("call targets: " + targets.size() + ", new functions: " + made +
                ", total: " + currentProgram.getFunctionManager().getFunctionCount());
    }
}
