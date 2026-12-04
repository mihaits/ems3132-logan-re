// Per-16KB statistics of the flash image: code, defined data, 0xFF, unknown. Lists the largest unknown regions.
// Arg 0: output file.
// @category EMS3132
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import java.io.PrintWriter;
import java.util.*;

public class FlashStats extends GhidraScript {
    @Override
    protected void run() throws Exception {
        Memory mem = currentProgram.getMemory();
        Listing lst = currentProgram.getListing();
        PrintWriter out = new PrintWriter(getScriptArgs()[0], "UTF-8");
        List<long[]> unk = new ArrayList<>();
        long runStart = -1;
        for (long blk = 0x100000; blk < 0x140000; blk += 0x4000) {
            int code = 0, data = 0, ff = 0, other = 0;
            for (long a = blk; a < blk + 0x4000; a++) {
                Address A = toAddr(a);
                boolean isCode = lst.getInstructionContaining(A) != null;
                boolean isData = !isCode && lst.getDefinedDataContaining(A) != null;
                int b = mem.getByte(A) & 0xff;
                if (isCode) code++; else if (isData) data++; else if (b == 0xff) ff++; else other++;
                boolean u = !isCode && !isData && b != 0xff;
                if (u && runStart < 0) runStart = a;
                if (!u && runStart >= 0) { unk.add(new long[]{runStart, a - runStart}); runStart = -1; }
            }
            out.println(String.format("%06x-%06x code %5d data %5d ff %5d unknown %5d", blk, blk + 0x3fff, code, data, ff, other));
        }
        unk.sort((x, y) -> Long.compare(y[1], x[1]));
        out.println("largest unknown regions:");
        for (int i = 0; i < Math.min(60, unk.size()); i++) {
            long a = unk.get(i)[0];
            StringBuilder sb = new StringBuilder();
            for (int k = 0; k < Math.min(24, unk.get(i)[1]); k++) sb.append(String.format("%02x ", mem.getByte(toAddr(a + k)) & 0xff));
            out.println(String.format("  %06x len %5d  %s", a, unk.get(i)[1], sb));
        }
        out.close();
    }
}
