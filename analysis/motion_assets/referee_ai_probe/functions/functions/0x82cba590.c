// rea decompile_all
// name: FUN_82cba590
// address: 0x82cba590
// body: available
// range: 0x82cba590-0x82cba6bf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cba590(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_82efc90c();
  if (*(int *)(iVar1 + 0x74d8) == 0) {
    return 0;
  }
  *(undefined4 *)(iVar1 + 0x7684) = 1;
  *(undefined4 *)(iVar1 + 0x7688) = 0;
  iVar2 = FUN_82cb6f20();
  if (iVar2 == 0) {
    func_0x82e7cef0(*(undefined4 *)(iVar1 + 0x7728),2);
    iVar2 = *(int *)(*(int *)(iVar1 + 0x7728) + 0x14);
  }
  else {
    func_0x82e7cef0(*(undefined4 *)(iVar1 + 0x7728),3);
    iVar2 = *(int *)(*(int *)(iVar1 + 0x7728) + 0x18);
  }
  if (*(int *)(iVar2 + 0x1c) == 1) {
    if (*(int *)(iVar1 + 0x74d8) == 3) {
      return 0;
    }
    *(undefined4 *)(iVar1 + 0x74d8) = 3;
  }
  else {
    iVar2 = func_0x822c2840(iVar1);
    if ((iVar2 == 0) || ((*(short *)(iVar2 + 8) != 0x1b && (*(short *)(iVar2 + 8) != 0x1a)))) {
      iVar2 = func_0x822c2840(*(undefined4 *)(iVar1 + 0x7518));
      if (iVar2 == 0) {
        return 0;
      }
      if ((*(short *)(iVar2 + 2) != 8) && (*(short *)(iVar2 + 2) != 9)) {
        return 0;
      }
      func_0x822c2840(*(undefined4 *)(iVar1 + 0x751c));
      return 0;
    }
    if (*(int *)(iVar1 + 0x74d8) == 1) {
      return 0;
    }
    *(undefined4 *)(iVar1 + 0x74d8) = 1;
  }
  *(undefined4 *)(iVar1 + 0x68dc) = 0x3f800000;
  *(undefined4 *)(iVar1 + 0x7570) = 0;
  *(undefined4 *)(iVar1 + 0x7684) = 1;
  *(undefined4 *)(iVar1 + 0x756c) = 0;
  *(undefined4 *)(iVar1 + 0x7568) = 0;
  *(undefined4 *)(iVar1 + 0x7564) = 0;
  return 0;
}

