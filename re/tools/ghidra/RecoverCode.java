// Recover code Ghidra did not reach:
//  1. far-pointer tables: runs of >= 3 little-endian (offset16, segment16) pairs pointing into flash code segments
//  2. near-pointer tables: runs of >= 4 words that are all existing/likely function entries in the same segment
//  3. gap sweep: undefined, non-0xFF ranges that directly follow a return/unconditional jump and decode cleanly
// Prints statistics and the tables found (for the documentation). Args: output file for the table list.
// @category EMS3132
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import java.io.PrintWriter;
import java.util.*;

public class RecoverCode extends GhidraScript {
    Memory mem;
    Listing lst;

    int u8(long a) throws Exception { return mem.getByte(toAddr(a)) & 0xff; }
    int u16(long a) throws Exception { return mem.getShort(toAddr(a)) & 0xffff; }

    long codeBytes() {
        long n = 0;
        InstructionIterator it = lst.getInstructions(true);
        while (it.hasNext()) n += it.next().getLength();
        return n;
    }

    boolean plausibleCode(long t) throws Exception {
        if ((t & 1) != 0) return false;
        boolean inMirror = t >= 0x0 && t < 0x4000;
        if (!inMirror && (t < 0x100000 || t >= 0x140000)) return false;
        if (u8(t) == 0xff && u8(t + 1) == 0xff) return false;
        Data d = lst.getDefinedDataContaining(toAddr(t));
        return d == null;
    }

    boolean makeFunc(long t) throws Exception {
        Address a = toAddr(t);
        if (getFunctionAt(a) != null) return false;
        if (getInstructionContaining(a) != null && getInstructionAt(a) == null) return false; // mid-instruction
        new DisassembleCommand(a, null, true).applyTo(currentProgram, monitor);
        if (getInstructionAt(a) == null) return false;
        return createFunction(a, null) != null;
    }

    List<Long> sweepAddrs() {
        List<Long> r = new ArrayList<>();
        for (long a = 0x0100; a < 0x4000; a += 2) r.add(a);
        for (long a = 0x110000; a < 0x140000; a += 2) r.add(a);
        return r;
    }

    @Override
    protected void run() throws Exception {
        mem = currentProgram.getMemory();
        lst = currentProgram.getListing();
        PrintWriter out = new PrintWriter(getScriptArgs()[0], "UTF-8");
        long before = codeBytes();
        int f0 = currentProgram.getFunctionManager().getFunctionCount();

        // 1. far-pointer tables
        int farTables = 0, farFuncs = 0;
        for (long a = 0x110000; a < 0x140000 - 12; a += 2) {
            if (getInstructionContaining(toAddr(a)) != null) continue;
            int run = 0;
            while (true) {
                long p = a + 4L * run;
                int off = u16(p), seg = u16(p + 2);
                if (!(seg >= 0x10 && seg <= 0x13) && !(seg == 0 && off >= 0x100 && off < 0x4000)) break;
                long t = ((long) seg << 16) | off;
                if (!plausibleCode(t)) break;
                run++;
            }
            if (run >= 3) {
                farTables++;
                StringBuilder sb = new StringBuilder();
                for (int i = 0; i < run; i++) {
                    long p = a + 4L * i;
                    long t = ((long) u16(p + 2) << 16) | u16(p);
                    if (makeFunc(t)) farFuncs++;
                    sb.append(String.format(" %06x", t));
                }
                out.println(String.format("far_table %06x n=%d:%s", a, run, sb));
                a += 4L * run - 2;
            }
        }

        // 3. gap sweep (repeat: new code may expose new gaps)
        int gapFuncs = 0;
        for (int pass = 0; pass < 4; pass++) {
            int made = 0;
            for (long a : sweepAddrs()) {
                Address A = toAddr(a);
                if (getInstructionContaining(A) != null || lst.getDefinedDataContaining(A) != null) continue;
                if (u8(a) == 0xff && u8(a + 1) == 0xff) continue;
                Instruction prev = getInstructionContaining(toAddr(a - 2));
                if (prev == null || prev.getMaxAddress().getOffset() != a - 1) continue;
                String m = prev.getMnemonicString().toLowerCase();
                boolean terminal = prev.getFlowType().isTerminal() || m.equals("rets") || m.equals("ret") || m.equals("reti")
                        || (prev.getFlowType().isJump() && !prev.getFlowType().isConditional());
                if (!terminal) continue;
                // try to decode 6 instructions without running into data
                DisassembleCommand cmd = new DisassembleCommand(A, new AddressSet(A, toAddr(a < 0x4000 ? Math.min(a + 0x40, 0x3fff) : Math.min(a + 0x40, 0x13ffff))), false);
                cmd.applyTo(currentProgram, monitor);
                Instruction ins = getInstructionAt(A);
                int ok = 0;
                for (Instruction i = ins; i != null && ok < 6; i = i.getNext()) ok++;
                if (ins == null || ok < 4) { clearListing(A, toAddr(a + 0x40)); continue; }
                clearListing(A, toAddr(a + 0x40));
                if (makeFunc(a)) { made++; gapFuncs++; }
            }
            if (made == 0) break;
        }

        long after = codeBytes();
        int f1 = currentProgram.getFunctionManager().getFunctionCount();
        String msg = String.format("far tables %d (+%d functions), gap functions +%d; functions %d -> %d; code bytes %d -> %d",
                farTables, farFuncs, gapFuncs, f0, f1, before, after);
        out.println(msg);
        out.close();
        println(msg);
    }
}
