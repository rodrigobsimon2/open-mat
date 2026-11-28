// rea decompile_all
// name: FUN_82a33598
// address: 0x82a33598
// body: available
// range: 0x82a33598-0x82a335fb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82a33598(undefined8 param_1)

{
  ulonglong uVar1;
  uint local_20;
  undefined4 local_1c [3];
  
  local_20 = 0;
  local_1c[0] = 0;
  func_0x82a99a48(param_1,0xffffffff8210359c,0,&local_20,local_1c);
  uVar1 = (ulonglong)local_20;
  local_20 = (uint)(uVar1 + 1);
  func_0x82a999a0(param_1,uVar1 + 1,local_1c[0]);
  return;
}

