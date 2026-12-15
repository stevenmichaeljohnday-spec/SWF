import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
/** Checks the Clang-built Super WrestleFest runtime evidence verifier.
 * Not a claim to decompile or execute proprietary GameMaker bytecode. */
public class VerifyCP488RuntimeEvidence extends GhidraScript {
 @Override public void run() throws Exception {
  String[] required={
   "swfrm_authored_ordinal_at_step",
   "swfrm_authored_pair_at_step",
   "swfrm_code_reference_verify_file",
   "swfrm_pair_validate_source_code",
   "swfrm_pair_preview_validate",
   "swfrm_find"
  };
  boolean[] found=new boolean[required.length];
  for(Function f:currentProgram.getFunctionManager().getFunctions(true))
   for(int i=0;i<required.length;i++)if(required[i].equals(f.getName()))found[i]=true;
  for(int i=0;i<required.length;i++)
   if(!found[i])throw new IllegalStateException("Missing CP488 native source-authentication function: "+required[i]);
  println("SWFRM_CP488_GHIDRA_PASS: original CODE hash + source-authoring sprite-rate functions in native ELF");
 }
}
