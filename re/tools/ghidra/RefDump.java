// Dump every reference to the given addresses: from, operand index, type, instruction.
// @category EMS3132
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.symbol.Reference;

public class RefDump extends GhidraScript {
    @Override
    protected void run() throws Exception {
        for (String s : getScriptArgs()) {
            Address a = toAddr(Long.parseLong(s, 16));
            println("##### " + a);
            for (Reference r : getReferencesTo(a)) {
                Instruction ins = getInstructionAt(r.getFromAddress());
                println("  " + r.getFromAddress() + " op" + r.getOperandIndex() + " " + r.getReferenceType() + "  " + ins);
            }
        }
    }
}
