// rea decompile_all
// name: FUN_82b1ec90
// address: 0x82b1ec90
// body: available
// range: 0x82b1ec90-0x82b1f1fb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82b1ec90(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  int iVar10;
  undefined8 uVar9;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  
  iVar10 = FUN_82efc8f0();
  if (((DAT_83574a08 == 0) || (iVar2 = *(int *)(DAT_83574a08 + 0x3e2c), iVar2 == 0)) ||
     (piVar3 = *(int **)(iVar2 + 4), piVar3 == (int *)0x0)) {
    uVar9 = 0xffffffffffffffff;
  }
  else {
    iVar11 = func_0x8279f778(DAT_8333a048);
    fVar5 = *(float *)(iVar11 + 0x44);
    if (*(float *)(iVar11 + 0x44) < 0.0005) {
      fVar5 = 0.0;
    }
    fVar8 = *(float *)(iVar11 + 0x48);
    if (*(float *)(iVar11 + 0x48) < 0.0005) {
      fVar8 = 0.0;
    }
    fVar6 = 2.0;
    fVar7 = fVar6;
    if (0.5 < fVar5) {
      fVar5 = (fVar5 + 0.02) - 0.5;
      fVar7 = 60.0;
    }
    if (0.5 < fVar8) {
      fVar8 = (fVar8 + 0.02) - 0.5;
      fVar6 = 60.0;
    }
    if ((int)param_3 == 1) {
      iVar11 = *(int *)(iVar10 + 0x34);
      iVar12 = *(int *)(iVar10 + 0x40);
      iVar13 = iVar12;
      if (iVar11 + 0xe0f <= iVar12) {
        iVar13 = iVar11 + 0xe0f;
      }
    }
    else {
      iVar12 = *(int *)(iVar10 + 0x40);
      iVar11 = 0;
      iVar13 = iVar12;
    }
    iVar4 = *(int *)(iVar10 + 0x3c);
    uVar9 = 0xffffffffffffffff;
    iVar15 = (int)param_2;
    if ((param_2 & 0xffffffff) < 6) {
      if (iVar15 == 0) {
        iVar14 = iVar4 + (iVar12 / 0x14 & 0x7fffffffU) * -2;
      }
      else if (param_2 == 1) {
        iVar14 = iVar4 + (iVar12 / 0x14) * 2;
      }
      else if (param_2 == 2) {
        iVar14 = iVar4 + -2;
      }
      else if (param_2 == 3) {
        iVar14 = iVar4 + 2;
      }
      else if (param_2 == 4) {
        iVar14 = iVar4 - (int)(fVar5 * 2.0 * fVar7);
      }
      else {
        iVar14 = iVar4 + (int)(fVar8 * 2.0 * fVar6);
      }
      if ((iVar11 <= iVar14) && (iVar11 = iVar14, iVar13 < iVar14)) {
        iVar11 = iVar13;
      }
      uVar9 = 10;
      *(int *)(iVar10 + 0x3c) = iVar11;
    }
    *(undefined4 *)(iVar10 + 0x58) = 0;
    if ((int)uVar9 == 10) {
      if (iVar4 != *(int *)(iVar10 + 0x3c)) {
        (**(code **)(**(int **)(iVar2 + 4) + 0xec))((double)(longlong)*(int *)(iVar10 + 0x3c));
        *(undefined4 *)(DAT_83574a08 + 0x3df0) = 0;
        *(undefined4 *)(iVar2 + 0x144) = 2;
        if (*(int *)(iVar10 + 0x28) != 0) {
          func_0x82c95838(iVar2);
        }
        *(undefined4 *)(iVar10 + 0x28) = 0;
        *(undefined4 *)(iVar10 + 0x58) = 1;
      }
      uVar9 = 10;
    }
    else {
      if ((param_3 & 0xffffffff) < 6) {
        bVar1 = (int)param_3 != 0;
        if (param_3 == 1 && bVar1) {
          if (iVar15 == 6) {
            if (*(int *)(iVar10 + 0x34) + 0x14 <= *(int *)(iVar10 + 0x3c)) {
              *(int *)(iVar10 + 0x38) = *(int *)(iVar10 + 0x3c);
              func_0x82c94c90(iVar2);
              uVar9 = 1;
            }
          }
          else if (iVar15 == 7) {
            *(undefined4 *)(iVar10 + 0x38) = 0xffffffff;
            func_0x822f1728(iVar2);
            uVar9 = 5;
          }
        }
        else if (param_3 == 2 && bVar1) {
          if (iVar15 == 6) {
            FUN_82b1e850(iVar10,0xffffffffffffffff,0xffffffffffffffff);
            uVar9 = 3;
          }
          else if (iVar15 == 7) {
            uVar9 = 6;
            *(undefined4 *)(iVar2 + 0x10) = 1;
          }
          else if (iVar15 == 8) {
            uVar9 = 2;
            *(undefined4 *)(iVar2 + 0xa8) = 3;
            *(undefined4 *)(iVar10 + 0x10) = 1;
            *(undefined4 *)(iVar10 + 0x18) = 1;
            *(undefined4 *)(iVar10 + 0x3c) = *(undefined4 *)(iVar10 + 0x34);
          }
        }
        else if (param_3 == 3 && bVar1) {
          if (iVar15 == 7) {
            func_0x82c95838(iVar2);
            iVar11 = func_0x82b31bd8();
            if (iVar11 != 0) {
              uVar9 = func_0x82b31bd8();
              func_0x82b31be8(uVar9,2);
            }
            *(undefined4 *)(iVar10 + 0x18) = 0;
            if (*(int *)(iVar10 + 0x14) == 0) {
              *(undefined4 *)(iVar10 + 0x3c) = *(undefined4 *)(iVar10 + 0x38);
            }
            else {
              *(undefined4 *)(iVar10 + 0x14) = 0;
              *(undefined4 *)(iVar2 + 0x10) = 0;
            }
            (**(code **)(*piVar3 + 0xec))((double)(longlong)*(int *)(iVar10 + 0x3c),piVar3);
            *(undefined4 *)(iVar2 + 0xa8) = 3;
            uVar9 = 7;
            *(undefined4 *)(iVar2 + 0x144) = 2;
          }
        }
        else if (param_3 != 4 || !bVar1) {
          if (bVar1) {
            if (iVar15 == 6) {
              if (*(int *)(iVar10 + 0x28) == 0) {
                *(undefined4 *)(iVar10 + 0x28) = 1;
                *(undefined4 *)(iVar10 + 0x10) = 1;
                if (iVar12 <= *(int *)(iVar10 + 0x3c)) {
                  *(undefined4 *)(iVar10 + 0x3c) = 0;
                }
                *(undefined4 *)(iVar2 + 0xa8) = 3;
              }
              else {
                *(undefined4 *)(iVar10 + 0x28) = 0;
                func_0x82c95838(iVar2);
              }
            }
            else if (iVar15 == 7) {
              FUN_82c951c8(iVar2,1);
              iVar11 = func_0x82b31bd8();
              if (iVar11 != 0) {
                uVar9 = func_0x82b31bd8();
                func_0x82b31be8(uVar9,2);
              }
              *(undefined4 *)(iVar10 + 0x28) = 0;
              *(undefined4 *)(iVar10 + 0x34) = 0xffffffff;
              uVar9 = 9;
              *(undefined4 *)(iVar2 + 0x10) = 5;
            }
          }
          else if (iVar15 == 6) {
            *(int *)(iVar10 + 0x34) = *(int *)(iVar10 + 0x3c);
            (**(code **)(*piVar3 + 0xec))((double)(longlong)*(int *)(iVar10 + 0x3c),piVar3);
            *(undefined4 *)(DAT_83574a08 + 0x3df0) = 0;
            *(undefined4 *)(iVar2 + 0x144) = 2;
            func_0x82c94c80(iVar2);
            uVar9 = 0;
          }
          else if (iVar15 == 7) {
            *(undefined4 *)(iVar10 + 0x34) = 0xffffffff;
            uVar9 = 4;
            *(undefined4 *)(iVar2 + 0x10) = 5;
          }
          else if (iVar15 == 8) {
            if (*(int *)(iVar10 + 0x18) == 0) {
              *(undefined4 *)(iVar2 + 0xa8) = 3;
              *(undefined4 *)(iVar10 + 0x10) = 1;
              *(undefined4 *)(iVar10 + 0x14) = 1;
              *(undefined4 *)(iVar10 + 0x18) = 1;
              if (*(int *)(iVar10 + 0x40) <= *(int *)(iVar10 + 0x3c)) {
                *(undefined4 *)(iVar10 + 0x3c) = 0;
              }
            }
            uVar9 = 2;
          }
        }
      }
      if ((*(int *)(iVar10 + 0x18) == 0) && (*(int *)(iVar10 + 0x1c) == 0)) {
        DAT_8333a0cc = 0;
        func_0x82c94cf0(iVar2,1);
      }
      else {
        if (DAT_835748f4 != 0x1e) {
          DAT_8333a0cc = 1;
        }
        func_0x82c94cf0(iVar2,0);
      }
    }
  }
  return uVar9;
}

