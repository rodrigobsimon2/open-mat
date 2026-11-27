// rea decompile_all
// name: FUN_82cb8630
// address: 0x82cb8630
// body: available
// range: 0x82cb8630-0x82cb86a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cb8630(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)FUN_82efc90c();
  iVar1 = puVar2[0x1dca];
  *puVar2 = &PTR_FUN_8213c9b0;
  if (iVar1 != 0) {
    func_0x82e7ce28(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  iVar1 = puVar2[0x1df4];
  puVar2[0x1dca] = 0;
  if (iVar1 != 0) {
    func_0x82892160(iVar1);
    func_0x8279dfd0(iVar1,1);
  }
  puVar2[0x1df4] = 0;
  func_0x82ca33f8(puVar2);
  return;
}

