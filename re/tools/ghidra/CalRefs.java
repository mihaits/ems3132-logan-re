// Every direct code reference into the calibration (physical 0x108000-0x10BFFF):
// TSV "cal_offset<TAB>from<TAB>function<TAB>instruction" to the file given as arg 0.
// @category EMS3132
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.PrintWriter;

public class CalRefs extends GhidraScript {
    @Override
    protected void run() throws Exception {
        PrintWriter out = new PrintWriter(getScriptArgs()[0], "UTF-8");
        Address lo = toAddr(0x108000), hi = toAddr(0x10BFFF);
        int n = 0;
        for (Address a : currentProgram.getReferenceManager().getReferenceDestinationIterator(new AddressSet(lo, hi), true)) {
            for (Reference r : getReferencesTo(a)) {
                Instruction ins = getInstructionAt(r.getFromAddress());
                if (ins == null) continue;
                Function f = getFunctionContaining(ins.getAddress());
                out.println(String.format("%04x", a.getOffset() - 0x108000) + "\t" + r.getFromAddress() + "\t"
                        + (f == null ? "-" : f.getEntryPoint().toString()) + "\t" + ins);
                n++;
            }
        }
        out.close();
        println("cal refs: " + n);
    }
}
