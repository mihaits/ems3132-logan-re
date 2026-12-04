// Decompile the functions at the given addresses (hex) and print the C.
// @category EMS3132
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.Function;
import java.io.PrintWriter;

public class Decomp extends GhidraScript {
    @Override
    protected void run() throws Exception {
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        String[] a = getScriptArgs();
        PrintWriter out = new PrintWriter(a[0], "UTF-8");
        for (String s : java.util.Arrays.copyOfRange(a, 1, a.length)) {
            Function f = getFunctionContaining(toAddr(Long.parseLong(s, 16)));
            if (f == null) { out.println("no function at " + s); continue; }
            DecompileResults r = di.decompileFunction(f, 60, monitor);
            out.println("//// " + f.getName() + " @ " + f.getEntryPoint() + (r.decompileCompleted() ? "" : "  FAILED: " + r.getErrorMessage()));
            if (r.decompileCompleted()) out.println(r.getDecompiledFunction().getC());
        }
        out.close();
    }
}
