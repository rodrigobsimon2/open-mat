// rea decompile_all
// name: FUN_82e30f08
// address: 0x82e30f08
// body: available
// range: 0x82e30f08-0x82e30f57 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0530d65d02b0d1ffc0597cffc97e7f1064e07c598c3304b2d4040188dd9c509e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/limb_ik_probe/seeds.tsv (sha256 46890a32751cea1e9eb32d2e9be911c7f14806accd341b62bb550085465a20d2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e30f08(undefined8 param_1,undefined8 param_2)

{
  int iVar1;
  
  iVar1 = FUN_82efc90c();
  func_0x8324bda4();
  *(undefined4 *)(iVar1 + 0x1c) = 1;
  func_0x82b879c8(iVar1,param_2);
  *(undefined4 *)((int)param_2 * 0x34 + iVar1 + 0x4304) = 1;
  *(undefined4 *)(iVar1 + 0x1c) = 0;
  func_0x8324bdb4(iVar1);
  return;
}

