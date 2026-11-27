// rea decompile_all
// name: FUN_82b17a08
// address: 0x82b17a08
// body: available
// range: 0x82b17a08-0x82b17c5b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b17a08(undefined8 param_1,ulonglong param_2)

{
  int iVar4;
  int iVar5;
  longlong lVar1;
  longlong lVar2;
  int iVar6;
  undefined4 uVar7;
  undefined8 uVar3;
  ulonglong uVar8;
  double dVar9;
  double dVar10;
  
  iVar4 = FUN_82efc908();
  if (*(int *)(iVar4 + 0x7c) != 0) {
    iVar5 = func_0x82962008();
    uVar8 = (ulonglong)(iVar5 / 10);
    iVar5 = func_0x8279f778(DAT_8333a048);
    dVar10 = 0.0;
    dVar9 = dVar10;
    if (0.01 <= *(float *)(iVar5 + 0x44)) {
      dVar9 = (double)(*(float *)(iVar5 + 0x44) * 10.0);
    }
    if (0.01 <= *(float *)(iVar5 + 0x48)) {
      dVar10 = (double)(*(float *)(iVar5 + 0x48) * 10.0);
    }
    lVar1 = func_0x82cac0f8(*(undefined4 *)(iVar4 + 0x7c));
    if ((param_2 & 0xffffffff) < 6) {
      if ((int)param_2 == 0) {
        uVar8 = -uVar8;
      }
      else if (param_2 != 1) {
        if (param_2 == 2) {
          uVar8 = 0xffffffffffffffff;
        }
        else if (param_2 == 3) {
          uVar8 = 1;
        }
        else if (param_2 == 4) {
          uVar8 = -(ulonglong)(uint)(int)dVar9;
        }
        else {
          uVar8 = (ulonglong)(uint)(int)dVar10;
        }
      }
      func_0x82cabf30(*(undefined4 *)(iVar4 + 0x7c),uVar8);
    }
    lVar2 = func_0x82cac0f8(*(undefined4 *)(iVar4 + 0x7c));
    *(uint *)(iVar4 + 0x25f8) = (uint)(lVar2 != lVar1);
    if ((int)param_2 == 9) {
      func_0x82cac580(*(undefined4 *)(iVar4 + 0x7c));
      iVar6 = func_0x82961f88(*(undefined4 *)(iVar4 + 0x7c));
      iVar5 = *(int *)(iVar4 + 0x594);
      if (iVar6 == 0) {
        if ((iVar5 < 1) || (0xe < iVar5)) {
          if (((*(int *)(iVar4 + 0x25fc) == 0) ||
              (iVar5 = func_0x82d403c8(*(undefined4 *)(iVar4 + 0x78)),
              iVar5 != *(int *)(iVar4 + 0x25fc))) ||
             (iVar5 = func_0x82cac0f8(*(undefined4 *)(iVar4 + 0x7c)), iVar5 == 0)) {
            uVar3 = func_0x82b31bd8();
            FUN_82b31be8(uVar3,0);
            func_0x82cad3a0(*(undefined4 *)(iVar4 + 0x78));
          }
          else {
            FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffffdaf1f583,3);
          }
          *(undefined4 *)(iVar4 + 0x25fc) = 0;
        }
        else {
          func_0x82cad3a0(*(undefined4 *)(iVar4 + 0x78));
        }
      }
      else if (((iVar5 < 1) || (0xe < iVar5)) &&
              (iVar5 = FUN_827d6650(0xfffffffffdfe261c), iVar5 != 0)) {
        FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0x50436bda,3);
        uVar7 = func_0x82d403c8(*(undefined4 *)(iVar4 + 0x78));
        *(undefined4 *)(iVar4 + 0x25fc) = uVar7;
      }
      else {
        func_0x82cad3b0(*(undefined4 *)(iVar4 + 0x78),0);
      }
    }
  }
  return;
}

