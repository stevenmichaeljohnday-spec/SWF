// Offline Ghidra headless report: original firmware ARM ELF, not a ROM port.
// No modifications, patches, inference of animation maps or palette constants.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.Symbol;
public class SWF_CP453_BasicFunAudit extends GhidraScript {
    @Override public void run() throws Exception {
        if (currentProgram == null) { println("CP453: no program"); return; }
        println("CP453 firmware app: " + currentProgram.getName());
        println("Language: " + currentProgram.getLanguageID());
        println("Executable format: " + currentProgram.getExecutableFormat());
        println("Image base: " + currentProgram.getImageBase());
        for (MemoryBlock block : currentProgram.getMemory().getBlocks()) {
            println("MEMORY " + block.getName() + " " + block.getStart() + "-" + block.getEnd() +
                    " RWX=" + block.isRead() + block.isWrite() + block.isExecute());
        }
        println("CP453: review only. Do not identify 1991 native moves from these 1989 assets.");
    }
}
