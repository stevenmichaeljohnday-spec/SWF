import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Analyses actual Clang-built SWF diagnostic ELF, NOT commercial RetroMania. */
public class VerifySWFRMPairDiagnostic extends GhidraScript {
 @Override public void run() throws Exception {
  String[] required={
   "swfrm_pair_diagnostic_frame",
   "swfrm_pair_preview_at_ordinal",
   "swfrm_pair_gameplay_validate",
   "swfrm_measure_source_silhouettes",
   "swfrm_stage_render_diagnostic",
   "swfrm_compose_png"
  };
  boolean[] found=new boolean[required.length];
  for(Function f:currentProgram.getFunctionManager().getFunctions(true))
   for(int i=0;i<required.length;i++)if(required[i].equals(f.getName()))found[i]=true;
  for(int i=0;i<required.length;i++)
   if(!found[i])throw new IllegalStateException("Missing native SWF diagnostic symbol: "+required[i]);
  println("SWFRM_CP487_GHIDRA_PASS: paired-source ordinal and transactional diagnostic code present");
 }
}
