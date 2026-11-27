// rea decompile_all
// name: FUN_82aa9ae8
// address: 0x82aa9ae8
// body: available
// range: 0x82aa9ae8-0x82aa9d4b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82aa9ae8(undefined8 param_1,longlong param_2,undefined8 param_3)

{
  bool bVar1;
  int iVar2;
  int iVar5;
  undefined4 uVar6;
  ulonglong uVar3;
  undefined8 uVar4;
  int iVar7;
  
  iVar5 = FUN_82efc900();
  iVar2 = DAT_834458f8;
  if (5 < (param_2 - 0x1eU & 0xffffffff)) {
    return 0;
  }
  bVar1 = (int)(param_2 - 0x1eU) != 0;
  if (param_2 == 0x1f && bVar1) {
    return 1;
  }
  if (param_2 != 0x20 || !bVar1) {
    if (param_2 == 0x21 && bVar1) {
      func_0x82b17468(*(undefined4 *)(iVar5 + 0x1cc),*(undefined4 *)(iVar5 + 0x218));
      if (*(int *)(iVar5 + 0x20c) != 0) {
        FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffff84ceee2b,3);
      }
      *(undefined4 *)(iVar5 + 0x20c) = 0;
      func_0x82b16cd8(*(undefined4 *)(iVar5 + 0x1cc),*(undefined4 *)(iVar5 + 0x214));
      return 1;
    }
    if (param_2 == 0x22 && bVar1) {
      func_0x82b17468(*(undefined4 *)(iVar5 + 0x1cc),*(undefined4 *)(iVar5 + 0x218));
      if (*(int *)(iVar5 + 0x20c) != 0) {
        FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffff84ceee2b,3);
      }
      *(undefined4 *)(iVar5 + 0x20c) = 0;
      uVar4 = func_0x829741b0(param_3);
      func_0x82b16cd8(*(undefined4 *)(iVar5 + 0x1cc),uVar4);
      return 1;
    }
    if (!bVar1) {
      uVar6 = func_0x82b16cd0(*(undefined4 *)(iVar5 + 0x1cc));
      *(undefined4 *)(iVar5 + 0x214) = uVar6;
      return 1;
    }
    if (DAT_834458f8 != 0) {
      iVar7 = func_0x829741b0(param_3);
      if (((iVar7 == *(int *)(iVar5 + 0x210)) && (*(int *)(iVar5 + 0x20c) != 0)) && (iVar7 != 0)) {
        *(undefined4 *)(iVar2 + 0x10c) = 2;
        return 1;
      }
      *(undefined4 *)(iVar2 + 0x10c) = 1;
      return 1;
    }
    return 0;
  }
  uVar3 = func_0x829741b0(param_3);
  if (*(int *)(iVar5 + 0x20c) == 0) {
    *(int *)(iVar5 + 0x210) = (int)uVar3;
    func_0x82b16cd8(*(undefined4 *)(iVar5 + 0x1cc),uVar3);
    if ((uVar3 & 0xffffffff) == 0) goto LAB_82aa9bdc;
  }
  else {
    if ((uVar3 & 0xffffffff) == (ulonglong)*(uint *)(iVar5 + 0x210)) {
      *(undefined4 *)(iVar5 + 0x20c) = 0;
      goto LAB_82aa9bdc;
    }
    func_0x82b17468(*(undefined4 *)(iVar5 + 0x1cc),*(undefined4 *)(iVar5 + 0x218));
    *(int *)(iVar5 + 0x210) = (int)uVar3;
    func_0x82b16cd8(*(undefined4 *)(iVar5 + 0x1cc),uVar3);
    if ((uVar3 & 0xffffffff) == 0) {
      *(undefined4 *)(iVar5 + 0x20c) = 0;
      FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffff84ceee2b,3);
      goto LAB_82aa9bdc;
    }
  }
  *(undefined4 *)(iVar5 + 0x20c) = 1;
LAB_82aa9bdc:
  if (*(int *)(iVar5 + 0x20c) != 0) {
    FUN_827d66f0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffff84ceee2b);
    uVar6 = func_0x82b17460(*(undefined4 *)(iVar5 + 0x1cc));
    *(undefined4 *)(iVar5 + 0x218) = uVar6;
    return 1;
  }
  func_0x82b17468(*(undefined4 *)(iVar5 + 0x1cc),*(undefined4 *)(iVar5 + 0x218));
  if ((uVar3 & 0xffffffff) == 0) {
    return 1;
  }
  FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffff84ceee2b,3);
  return 1;
}

