// Export byte coverage of the flash image: one line per maximal run of the same kind.
//  kind = code (instruction bytes, with containing function entry or "-"), data (defined data, with type), none
// Address range 0x100000-0x13FFFF (file offset = address - 0x100000). Arg 0: output TSV.
// @category EMS3132
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import java.io.PrintWriter;

public class ExportCoverage extends GhidraScript {
    @Override
    protected void run() throws Exception {
        PrintWriter out = new PrintWriter(getScriptArgs()[0], "UTF-8");
        Listing lst = currentProgram.getListing();
        out.println("start\tend\tkind\tinfo");
        String curKind = null, curInfo = null;
        long runStart = 0x100000;
        for (long a = 0x100000; a < 0x140000; ) {
            Address A = toAddr(a < 0x108000 ? a - 0x100000 : a); // boot+NVM were analysed at the segment-0 mirror
            String kind, info;
            long len = 1;
            Instruction ins = lst.getInstructionAt(A);
            if (ins != null) {
                Function f = getFunctionContaining(A);
                kind = "code"; info = f == null ? "-" : f.getEntryPoint().toString();
                len = ins.getLength();
            } else {
                Data d = lst.getDefinedDataAt(A);
                if (d != null) { kind = "data"; info = d.getDataType().getName(); len = Math.max(1, d.getLength()); }
                else {
                    Instruction c = lst.getInstructionContaining(A);
                    if (c != null) { kind = "code"; Function f = getFunctionContaining(A); info = f == null ? "-" : f.getEntryPoint().toString(); }
                    else { kind = "none"; info = ""; }
                }
            }
            if (curKind == null) { curKind = kind; curInfo = info; runStart = a; }
            else if (!kind.equals(curKind) || !info.equals(curInfo)) {
                out.println(String.format("%06x\t%06x\t%s\t%s", runStart, a - 1, curKind, curInfo));
                curKind = kind; curInfo = info; runStart = a;
            }
            a += len;
        }
        out.println(String.format("%06x\t%06x\t%s\t%s", runStart, 0x13ffff, curKind, curInfo));
        out.close();
    }
}
