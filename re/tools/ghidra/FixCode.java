// Repair the listing from a TSV of hand-verified facts (written after the E3 port review):
//   code <start> <end>   code bytes Ghidra left undefined or as data: clear, disassemble the whole range (functions
//                        come from the name files), re-fit the bodies of the functions around it
//   nofunc <addr>        a "function" that is really data: remove the function and clear its instructions
//   unfunc <addr>        a "function" that is really part of another one (switch case body): remove the function only
// Addresses are hex program addresses (boot block at the segment-0 mirror 0x0000-0x3FFF, program 0x110000+).
// Arg 0: TSV path. Must run without -readOnly.
// @category EMS3132
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import java.nio.file.*;
import java.util.*;

public class FixCode extends GhidraScript {
    @Override
    protected void run() throws Exception {
        int code = 0, gone = 0, refit = 0;
        Set<Function> touched = new HashSet<>();
        for (String l : Files.readAllLines(Paths.get(getScriptArgs()[0]))) {
            String[] p = l.trim().split("\\s+");
            if (p.length < 2 || p[0].startsWith("#")) continue;
            Address s = toAddr(Long.parseLong(p[1], 16));
            if (p[0].equals("unfunc")) {
                Function f = getFunctionAt(s);
                if (f != null) { removeFunction(f); gone++; }
                Function parent = getFunctionBefore(s);
                if (parent != null) touched.add(parent);
                continue;
            }
            if (p[0].equals("nofunc")) {
                Function f = getFunctionAt(s);
                if (f != null) {
                    AddressSetView body = f.getBody();
                    removeFunction(f);
                    clearListing(body);
                    gone++;
                }
                continue;
            }
            Address e = toAddr(Long.parseLong(p[2], 16));
            AddressSet r = new AddressSet(s, e);
            // only clear what is not already an instruction starting where it should
            if (getInstructionAt(s) == null) clearListing(r);
            // a range can hold several small functions: keep disassembling at the first undefined byte after each
            // flow end (rets/jmp) until the whole range is code
            for (Address a = s; a != null && a.compareTo(e) <= 0; ) {
                if (getInstructionContaining(a) == null) {
                    if (getDataContaining(a) != null) clearListing(new AddressSet(a, e));
                    new DisassembleCommand(a, new AddressSet(a, e), true).applyTo(currentProgram, monitor);
                    Instruction ins = getInstructionAt(a);
                    if (ins == null) { a = a.add(2); continue; }
                }
                Instruction c = getInstructionContaining(a);
                a = c == null ? a.add(2) : c.getMaxAddress().add(1);
            }
            code++;
            for (Address a = s; a.compareTo(e) <= 0; a = a.add(2)) {
                Function f = getFunctionContaining(a);
                if (f == null) f = getFunctionBefore(a);
                if (f != null) touched.add(f);
            }
        }
        for (Function f : touched) {
            if (CreateFunctionCmd.fixupFunctionBody(currentProgram, f, monitor)) refit++;
        }
        println("code ranges " + code + ", functions removed " + gone + ", bodies re-fitted " + refit + "/" + touched.size());
    }
}
