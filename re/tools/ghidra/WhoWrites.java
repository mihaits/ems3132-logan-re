// For each RAM address given (hex), list the instructions that write it, with a few
// instructions of context before each write.
// @category EMS3132
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;

public class WhoWrites extends GhidraScript {
    @Override
    protected void run() throws Exception {
        int ctx = 7;
        for (String s : getScriptArgs()) {
            if (s.startsWith("ctx=")) { ctx = Integer.parseInt(s.substring(4)); continue; }
            Address a = toAddr(Long.parseLong(s, 16));
            int reads = 0;
            StringBuilder sb = new StringBuilder();
            for (Reference r : getReferencesTo(a)) {
                Instruction ins = getInstructionAt(r.getFromAddress());
                if (ins == null) continue;
                String mn = ins.getMnemonicString().toLowerCase();
                boolean write = r.getOperandIndex() == 0 && !(mn.startsWith("cmp") || mn.startsWith("j") || mn.startsWith("push"));
                if (!write) { reads++; continue; }
                Function f = getFunctionContaining(ins.getAddress());
                sb.append("  -- write in ").append(f == null ? "-" : f.getEntryPoint()).append("\n");
                Instruction p = ins;
                for (int i = 0; i < ctx && p.getPrevious() != null; i++) p = p.getPrevious();
                for (; p != null && !p.getAddress().equals(ins.getNext() == null ? ins.getAddress() : ins.getNext().getAddress()); p = p.getNext())
                    sb.append("     ").append(p.getAddress()).append(": ").append(p).append(p == ins ? "   <==" : "").append("\n");
            }
            println("##### " + a + " reads=" + reads + "\n" + sb);
        }
    }
}
