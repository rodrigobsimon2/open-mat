// rea decompile_all
// name: FUN_82b85818
// address: 0x82b85818
// body: available
// range: 0x82b85818-0x82b85b0f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b85818(undefined8 param_1,ulonglong param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5)

{
  short sVar1;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined8 uVar2;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  
  iVar3 = FUN_82efc8fc();
  if ((DAT_8333a730 == 0) && (iVar6 = (int)param_2, -1 < iVar6)) {
    func_0x82c35700(param_2);
    iVar8 = (int)param_4;
    if ((iVar8 == 0x1f8) || (iVar4 = func_0x82b47d30(iVar3), iVar4 != 0)) {
      if ((((DAT_83574928 == 0) || (DAT_83574928 == 3)) && (*(int *)(iVar3 + 0x3a7c) == 0)) &&
         (((*(int *)(iVar3 + 0x3a48) == 0 &&
           (iVar4 = (**(code **)(**(int **)((int)((param_2 + 0x5f & 0xffffffff) << 2) + iVar3) +
                                0xb8))(), iVar4 == 0)) && (*(int *)(iVar3 + 0x3d10) == -1)))) {
        iVar9 = (int)param_3;
        *(int *)(iVar3 + 0x3a48) = iVar9;
        *(undefined4 *)(iVar3 + 0x3de4) = *(undefined4 *)(iVar3 + 0x3dd8);
        *(int *)(iVar3 + 0x3a4c) = iVar8;
        *(int *)(iVar3 + 0x3a54) = iVar6;
        *(int *)(iVar3 + 0x3a58) = (int)param_5;
        *(int *)(iVar3 + 0x3a50) = iVar6;
        iVar4 = func_0x822c2840(*(undefined4 *)
                                 ((int)(((param_2 ^ 1) + 0x5f & 0xffffffff) << 2) + iVar3));
        if ((iVar4 != 0) &&
           (((sVar1 = *(short *)(iVar4 + 2), sVar1 == 0x10 || (sVar1 == 0x11)) ||
            ((sVar1 == 7 || (sVar1 == 9)))))) {
          *(undefined4 *)(iVar3 + 0x3a6c) = 1;
        }
        iVar4 = 0;
        piVar10 = (int *)(iVar3 + 0x17c);
        *(undefined4 *)(iVar3 + 0x3a70) =
             *(undefined4 *)
              (*(int *)(((*(uint *)(iVar3 + 0x3a50) ^ 1) + 0x5f) * 4 + iVar3) + 0x2f74);
        do {
          if ((((int *)*piVar10 != (int *)0x0) && (iVar4 != iVar6)) &&
             (iVar5 = (**(code **)(*(int *)*piVar10 + 0xb8))(), iVar5 == 0)) {
            func_0x82c5cc08(*piVar10,param_3);
          }
          iVar4 = iVar4 + 1;
          piVar10 = piVar10 + 1;
        } while (iVar4 < 10);
        iVar4 = func_0x82b7baa8(iVar3,0);
        if (iVar4 != 0) {
          uVar7 = 4;
          if (iVar6 == 0) {
            *(undefined4 *)(iVar4 + 0x74e0) = 3;
          }
          else {
            *(undefined4 *)(iVar4 + 0x74e0) = 4;
          }
          if (iVar8 != 0x15e) {
            uVar7 = *(undefined4 *)(iVar3 + 0x3a48);
          }
          *(undefined4 *)(iVar4 + 0x76cc) = uVar7;
        }
        if (DAT_8353280c != 0) {
          func_0x82ce7208(DAT_8353280c,2);
        }
        if (DAT_83574900 == 4) {
          uVar2 = func_0x82b31bd8();
          FUN_82b31be8(uVar2,0xe);
        }
        else {
          if (DAT_83574900 == 5) {
            uVar2 = func_0x82b31bd8();
            FUN_82b31be8(uVar2,0xe);
          }
          func_0x82b83d10(iVar3);
        }
        if (iVar9 == 4) {
          if (iVar8 != 0x194) {
            func_0x82bac508(*(undefined4 *)(iVar3 + 0x3a50));
            FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffff9632e058,3);
          }
          FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffffc3fc8305,3);
        }
        else if (iVar9 == 5) {
          func_0x82b33760();
          func_0x82b338a8();
        }
        else if (iVar9 == 2) {
          func_0x82bac508(*(undefined4 *)(iVar3 + 0x3a50));
          FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffff9632e058,3);
        }
      }
    }
    else {
      func_0x82b7ded8(iVar3,param_2,param_3,param_4,param_5);
    }
  }
  return;
}

