import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Independent compiled interface structure only; never implies confirmed move semantics. */
public class VerifyCP506NamedLibrary extends GhidraScript {
 @Override protected void run() throws Exception {
   String[] expected={"swf506_open","swf506_find","swf506_frame","swf506_count","swf506_close","swf505_asset_open","swf505_asset_frame"};
   for(String name:expected){boolean present=false;
     for(Function f:currentProgram.getFunctionManager().getFunctions(true))
       if(name.equals(f.getName())){present=true;break;}
     if(!present)throw new IllegalStateException("CP506 missing compiled native interface: "+name);
   }
   println("SWF506_GHIDRA_NAMED_DONOR_API_PASS: native artwork API recovered; no gameplay or timing semantics certified");
 }
}
