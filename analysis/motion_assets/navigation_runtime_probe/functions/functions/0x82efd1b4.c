// rea decompile_all
// name: FUN_82efd1b4
// address: 0x82efd1b4
// body: available
// range: 0x82efd1b4-0x82efd1cb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 3d2a0d7233e677dc49d9cf982aa48c59eaeeabaace37fbebddfada22e50a90af
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_runtime_probe/seeds.tsv (sha256 564a442fc0a35df905c68bcee2c9b85110b43ca8b2c23f5d263658d80300ba49: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82efd1b4(void)

{
  int in_r12;
  undefined8 in_f27;
  undefined8 in_f28;
  undefined8 in_f29;
  undefined8 in_f30;
  undefined8 in_f31;
  
  *(undefined8 *)(in_r12 + -0x28) = in_f27;
  *(undefined8 *)(in_r12 + -0x20) = in_f28;
  *(undefined8 *)(in_r12 + -0x18) = in_f29;
  *(undefined8 *)(in_r12 + -0x10) = in_f30;
  *(undefined8 *)(in_r12 + -8) = in_f31;
  return;
}

