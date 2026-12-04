// Apply merged names from a TSV (kind, address hex, name, description) to the program.
//  kind = func  -> rename the function at address (creates one if missing), plate comment = description
//  kind = ram   -> label at RAM address (0x0000-0xFFFF)
//  kind = cal   -> label at 0x108000 + calibration offset
// Arg 0: TSV path. Must run without -readOnly.
// @category EMS3132
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.nio.charset.StandardCharsets;

public class ApplyNames extends GhidraScript {
    @Override
    protected void run() throws Exception {
        BufferedReader r = new BufferedReader(new InputStreamReader(new FileInputStream(getScriptArgs()[0]), StandardCharsets.UTF_8));
        SymbolTable st = currentProgram.getSymbolTable();
        Listing lst = currentProgram.getListing();
        int nf = 0, nl = 0, bad = 0;
        String line;
        while ((line = r.readLine()) != null) {
            String[] p = line.split("\t", -1);
            if (p.length < 3 || p[0].startsWith("#")) continue;
            long a = Long.parseLong(p[1].replace("0x", ""), 16);
            String name = p[2], desc = p.length > 3 ? p[3] : "";
            try {
                if (p[0].equals("func")) {
                    Address A = toAddr(a);
                    Function f = getFunctionAt(A);
                    if (f == null) f = createFunction(A, null);
                    if (f == null) { bad++; continue; }
                    f.setName(name, SourceType.USER_DEFINED);
                    if (!desc.isEmpty()) f.setComment(desc);
                    nf++;
                } else {
                    Address A = toAddr(p[0].equals("cal") ? 0x108000 + a : a);
                    Symbol s = st.createLabel(A, name, SourceType.USER_DEFINED);
                    s.setPrimary();
                    if (!desc.isEmpty()) lst.setComment(A, CodeUnit.EOL_COMMENT, desc);
                    nl++;
                }
            } catch (Exception e) {
                bad++;
                println("skip " + line + ": " + e.getMessage());
            }
        }
        r.close();
        println("applied functions " + nf + ", labels " + nl + ", failed " + bad);
    }
}
