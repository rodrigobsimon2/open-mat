// rea decompile_all
// name: FUN_82ceb7e0
// address: 0x82ceb7e0
// body: available
// range: 0x82ceb7e0-0x82ceb89f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82ceb7e0(undefined4 *param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  longlong lVar4;
  
  *param_1 = param_2;
  param_1[1] = 0;
  param_1[0x17] = 0;
  param_1[2] = 1;
  param_1[5] = 0;
  lVar4 = 10;
  param_1[0x14] = 0;
  param_1[0x15] = 0;
  puVar3 = param_1 + 9;
  param_1[0x16] = 0;
  param_1[0x18] = 0;
  param_1[6] = 0xffffffff;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  do {
    puVar3 = puVar3 + 1;
    *puVar3 = 0xffffffff;
    lVar4 = lVar4 + -1;
  } while (lVar4 != 0);
  param_1[3] = 0;
  param_1[4] = 0;
  iVar1 = func_0x8279d3b0();
  if (iVar1 == 0) {
    uVar2 = func_0x8279dd90(0x233,1);
  }
  else {
    uVar2 = func_0x8279cf88(0x2330);
  }
  param_1[0x18] = uVar2;
  return param_1;
}

