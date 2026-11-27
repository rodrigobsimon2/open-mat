// rea decompile_all
// name: entry
// address: 0x82bc3f20
// body: available
// range: 0x82bc3f20-0x82bc3fab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1fa1a38c80a3d18536f8533336437033db75e85b95a4f69ad0b18d9d66572a27
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint entry(void)

{
  double dVar1;
  
  dVar1 = (double)func_0x827a47f8();
  if (0.0 < dVar1) {
    return (int)((dVar1 + 0.7853981852531433) * 0.6366197546520227) & 3;
  }
  return (int)((dVar1 + 7.06858366727829) * 0.6366197546520227) & 3;
}

