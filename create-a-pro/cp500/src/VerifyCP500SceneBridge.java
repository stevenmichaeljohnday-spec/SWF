import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Structural disassembly audit of the compiled CP500 host bridge.
 * This does NOT prove arcade scene hooks, source GameMaker events, or runtime parity. */
public class VerifyCP500SceneBridge extends GhidraScript {
    @Override
    public void run() throws Exception {
        boolean render=false, stage=false, commit=false, bridge=false, main=false;
        for(Function function : currentProgram.getFunctionManager().getFunctions(true)) {
            String n=function.getName();
            if(n.equals("swf500_runtime_render")) render=true;
            if(n.equals("swf500_runtime_stage")) stage=true;
            if(n.equals("swf500_runtime_commit")) commit=true;
            if(n.equals("swf500_engine_match_layer_render")) bridge=true;
            if(n.equals("main")) main=true;
        }
        if(!(render&&stage&&commit&&bridge&&main))
            throw new IllegalStateException("CP500 native scene ABI incomplete: render="+render+
                " stage="+stage+" commit="+commit+" bridge="+bridge+" main="+main);
        println("SWF_CP500_GHIDRA_SCENE_BRIDGE_PASS: native bridge structure recovered; donor gameplay parity not certified");
    }
}
