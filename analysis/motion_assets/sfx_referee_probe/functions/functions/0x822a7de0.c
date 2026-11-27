// rea decompile_all
// name: FUN_822a7de0
// address: 0x822a7de0
// body: available
// range: 0x822a7de0-0x822a7f3b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822a7de0(int param_1,int param_2)

{
  int iVar1;
  undefined1 uVar2;
  ulonglong uVar3;
  undefined8 uVar4;
  
  if (*(int *)(param_1 + 0x10) == 0) {
    return;
  }
  iVar1 = *(int *)(param_1 + 0x1ae4);
  if (iVar1 < 0x96c) {
    if (iVar1 == 0x96b) {
      if (param_2 == 0) {
        return;
      }
      func_0x82b33760();
      func_0x82c40630();
      return;
    }
    if ((iVar1 != 0x1b8) && (iVar1 != 0x1c2)) {
      return;
    }
  }
  else {
    if (iVar1 == 0x97e) {
      if (DAT_833dfa84 == 0) {
        return;
      }
      FUN_827d26f8(DAT_833dfa84,0x841af33,3);
      return;
    }
    if (iVar1 < 0x988) {
      return;
    }
    if (0x989 < iVar1) {
      return;
    }
  }
  if ((param_2 != 0) && ((*(uint *)(*(int *)(param_1 + 0x10) + 0x770) & 0x80000000) != 0)) {
    uVar3 = func_0x82babc18();
    if ((uVar3 & 0xffffffff) != 0) {
      func_0x82babd08(uVar3,5);
    }
    if ((DAT_83574960 & 1) != 0) {
      uVar4 = func_0x82b31bd8();
      FUN_82b31be8(uVar4,8);
      func_0x82347278(DAT_8335e8a8,0);
    }
    uVar2 = DAT_83541eac;
    uVar4 = func_0x82babc18();
    FUN_82bace70(uVar4,uVar2,0,1);
    return;
  }
  return;
}

