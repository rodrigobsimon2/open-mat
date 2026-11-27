// rea decompile_all
// name: entry
// address: 0x82235260
// body: available
// range: 0x82235260-0x82235347 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 26390b7d8dd9a22cea7402cc93b1ef1b020d398c544655c0aa0e814b02c704ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_comp_probe/seeds.tsv (sha256 12fedae8044153aade6f35872d2f828df4cb6543bfaf9b7a06df61013e78bb86: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * entry(undefined8 param_1,undefined4 param_2,ulonglong param_3)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  longlong lVar6;
  
  puVar1 = (undefined4 *)FUN_82efc90c();
  puVar1[0x4b4] = 0;
  func_0x82235188();
  *puVar1 = param_2;
  puVar1[1] = (int)param_3;
  lVar6 = param_3 * 0x710;
  if (0x243f6f < (param_3 & 0xffffffff)) {
    lVar6 = -1;
  }
  iVar2 = func_0x8279d3b0();
  if (iVar2 == 0) {
    uVar3 = func_0x8279dd90((lVar6 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar3 = func_0x8279cf88(lVar6);
  }
  puVar1[0x4b4] = uVar3;
  if (0 < (int)param_3) {
    iVar2 = 0;
    do {
      puVar4 = (undefined4 *)(iVar2 + puVar1[0x4b4] + 0x63c);
      puVar5 = (undefined4 *)(iVar2 + puVar1[0x4b4] + 0x31c);
      lVar6 = 0x32;
      do {
        puVar5[-0xc5] = 0;
        puVar5[-0xc6] = 0;
        puVar5[-199] = 0;
        puVar5[-0xc4] = 0x3f800000;
        puVar5[3] = 0;
        puVar5[2] = 0;
        puVar5[1] = 0;
        puVar5 = puVar5 + 4;
        *puVar5 = 0x3f800000;
        puVar4 = puVar4 + 1;
        *puVar4 = 0xffffffff;
        lVar6 = lVar6 + -1;
      } while (lVar6 != 0);
      param_3 = param_3 - 1;
      iVar2 = iVar2 + 0x710;
    } while (param_3 != 0);
  }
  return puVar1;
}

