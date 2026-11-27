// rea decompile_all
// name: FUN_82d8a398
// address: 0x82d8a398
// body: available
// range: 0x82d8a398-0x82d8ab6b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5b489a343fee508b84f43cc9fefc0b21346b18e9a63425149929e3aa6fec67fd
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_ls_probe/seeds.tsv (sha256 23bba5afdc26a51d9a08bf558a7158f2a0323b0a60f9018ba1cecc50446612bb: 16 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 15 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d8a398(undefined8 param_1,undefined4 *param_2,int param_3,longlong param_4,int param_5,
                 int param_6,ulonglong param_7)

{
  bool bVar1;
  int *piVar2;
  uint uVar3;
  float fVar4;
  int *piVar7;
  int iVar8;
  undefined8 uVar5;
  int iVar9;
  int iVar10;
  longlong lVar6;
  undefined2 uVar11;
  ulonglong uVar12;
  uint uVar13;
  undefined4 uVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  double dVar18;
  double dVar19;
  double extraout_f1;
  double dVar20;
  double dVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  double dVar25;
  
  FUN_82efc8e4();
  piVar7 = (int *)FUN_82efd1b0();
  dVar18 = extraout_f1;
  iVar8 = (**(code **)(*piVar7 + 0xbc))();
  if ((iVar8 < 0) || (9 < iVar8)) goto LAB_82d8ab58;
  piVar2 = *(int **)((iVar8 + 0x5f) * 4 + DAT_83574a08);
  uVar15 = ZEXT48(piVar2);
  if (uVar15 == 0) goto LAB_82d8ab58;
  if (DAT_8333a3a8 != 0) {
    *param_2 = 1;
    FUN_82efd1fc(1);
    return;
  }
  if (DAT_8333a3a4 == 0) goto LAB_82d8ab58;
  if ((piVar7[0x1b32] != 0) || (piVar7[0x1b33] != 0)) {
    param_2[2] = 1;
    param_2[1] = 1;
    *param_2 = 1;
    param_2[3] = 0;
    param_2[4] = 0x3f800000;
    FUN_82efd1fc(1);
    return;
  }
  if ((((int)param_4 == 3) || ((int)param_4 == 4)) || (param_3 != 0)) goto LAB_82d8ab58;
  if ((param_7 & 0xffffffff) == 0) {
    param_7 = func_0x82ba4bd8(piVar7);
  }
  if ((param_7 & 0xffffffff) == 0) goto LAB_82d8ab58;
  if (param_6 != 0) {
    FUN_82efd1fc((param_4 + 1) - (param_4 + (ulonglong)(param_4 + 1 == 0)));
    return;
  }
  if (((piVar2[0xe24] != 0) && (iVar8 = entry(piVar7,param_7 + 0x330), iVar8 != 0)) &&
     (*(short *)(iVar8 + 8) == 0x202)) {
    FUN_82efd1fc(1);
    return;
  }
  iVar8 = func_0x82b9c870(piVar7,param_7 + 0x330);
  uVar16 = 0xffffffffffffffff;
  uVar17 = 0xffffffffffffffff;
  dVar24 = 0.0;
  if (DAT_8333a760 == 0) {
    dVar20 = dVar24;
    dVar23 = dVar24;
    if (iVar8 != 0) {
      uVar13 = *(uint *)(iVar8 + 0x70);
      DAT_8333a764 = (int)uVar13 >> 0x18;
      uVar16 = (ulonglong)(int)DAT_8333a764;
      uVar17 = (ulonglong)((int)(uVar13 << 8 | uVar13 >> 0x18) >> 0x18);
      DAT_8333a768 = (int)(*(uint *)(iVar8 + 0x70) << 8 | *(uint *)(iVar8 + 0x70) >> 0x18) >> 0x18;
      DAT_8333a76c = *(int *)(iVar8 + 0x6c);
      DAT_8333a770 = *(int *)(iVar8 + 0x68);
      dVar20 = (double)(longlong)*(int *)(iVar8 + 0x6c);
      dVar23 = (double)(longlong)*(int *)(iVar8 + 0x68);
      if ((2 < piVar2[0xf43]) && (piVar2[0xf43] < 5)) {
        if (0 < *(int *)(iVar8 + 0x8c)) {
          dVar20 = (double)(longlong)*(int *)(iVar8 + 0x8c);
        }
        uVar13 = *(uint *)(iVar8 + 0x90);
        uVar3 = (int)uVar13 >> 0x18;
        if (-1 < (longlong)(int)uVar3) {
          uVar16 = (longlong)(int)uVar3;
        }
        uVar12 = (ulonglong)((int)(uVar13 << 8 | uVar13 >> 0x18) >> 0x18);
        if (-1 < (longlong)uVar12) {
          uVar17 = uVar12;
        }
        if (-1 < (int)uVar3) {
          DAT_8333a764 = uVar3;
        }
        uVar13 = (int)(*(uint *)(iVar8 + 0x90) << 8 | *(uint *)(iVar8 + 0x90) >> 0x18) >> 0x18;
        if (-1 < (int)uVar13) {
          DAT_8333a768 = uVar13;
        }
        if (0 < *(int *)(iVar8 + 0x8c)) {
          DAT_8333a76c = *(int *)(iVar8 + 0x8c);
        }
      }
    }
  }
  else {
    uVar17 = (ulonglong)DAT_8333a768;
    uVar16 = (ulonglong)DAT_8333a764;
    dVar20 = (double)(longlong)DAT_8333a76c;
    dVar23 = (double)(longlong)DAT_8333a770;
  }
  DAT_8333a75c = 0;
  param_2[2] = 1;
  uVar5 = (**(code **)(*piVar7 + 0x128))(piVar7);
  iVar9 = func_0x82d62e58(uVar5,1);
  if ((iVar9 == 0) || (*(int *)(iVar9 + 0x40) == 0)) {
    param_2[2] = 0;
  }
  if ((iVar9 != 0) && (piVar7[0xe34] != 0)) {
    iVar10 = func_0x82ce7938(piVar7[0xe34],uVar16,*(undefined4 *)(iVar9 + 8));
    lVar6 = func_0x82ce7988(piVar7[0xe34],uVar17,*(undefined4 *)(iVar9 + 0xc),0);
    if (iVar10 == 0) {
      DAT_8333a75c = -(uint)(lVar6 != 0) & 2;
    }
    else {
      DAT_8333a75c = (-(uint)(lVar6 != 0) & 2) + 1;
    }
  }
  if ((piVar2[0xe2f] != 0) && (iVar9 = func_0x82efb568(DAT_83577bfc,piVar7,uVar15), iVar9 == 1)) {
    param_2[2] = 0;
  }
  if (iVar8 != 0) {
    bVar1 = false;
    iVar9 = -2;
    lVar6 = 0;
    if (piVar2[0xf07] == 0) {
      if (piVar2[0xee3] != 0) {
        iVar9 = piVar2[0xef8];
        iVar10 = (**(code **)(*piVar2 + 0x180))(uVar15);
        if (iVar10 != 0) {
          if (iVar9 == 0x7d3) {
            iVar9 = 0x7d4;
          }
          else if (iVar9 == 0x7d4) {
            iVar9 = 0x7d3;
          }
        }
        goto LAB_82d8a808;
      }
    }
    else {
      iVar9 = piVar2[0xf1c];
      bVar1 = true;
      iVar10 = FUN_82b9a478(uVar15,0);
      if (iVar10 != 0) {
LAB_82d8a808:
        bVar1 = true;
        lVar6 = 2;
      }
    }
    iVar10 = func_0x82d88690(piVar7,param_4);
    uVar14 = DAT_83576fd8;
    if (iVar10 != 0) {
      lVar6 = lVar6 + 1;
    }
    if (bVar1) {
      uVar11 = func_0x82c5d490(uVar15);
      iVar10 = func_0x82eddc18(uVar14,0xd,0x48,uVar11,lVar6,uVar15,0);
      if (iVar10 != 0) {
        if (param_5 == 1) {
          bVar1 = iVar9 == 0x7d4;
        }
        else {
          if (param_5 != 2) goto LAB_82d8a888;
          bVar1 = iVar9 == 0x7d3;
        }
        if (bVar1) {
          param_2[2] = 0;
        }
      }
    }
  }
LAB_82d8a888:
  dVar22 = 1.0;
  if (((float)piVar2[0x1d12] < 1.0) && (uVar15 != 0xffffffffffffa9c2)) {
    if (*(short *)(piVar2 + 0x1590) == 2) {
      uVar5 = 0x8b;
    }
    else {
      if (((*(short *)(piVar2 + 0x1590) != 3) && (*(short *)((int)piVar2 + 0x5642) != 0x11)) &&
         (*(short *)((int)piVar2 + 0x5642) != 8)) goto LAB_82d8a8f8;
      uVar5 = 0xa1;
    }
    iVar9 = func_0x82edbf90(DAT_83576fd0,uVar5);
    if (iVar9 != 0) {
      param_2[2] = 0;
    }
  }
LAB_82d8a8f8:
  iVar9 = func_0x822c2840(uVar15);
  if ((iVar9 != 0) && (*(short *)(iVar9 + 4) == 0x21)) {
    param_2[2] = 0;
  }
  if (piVar7[0xca2] != 0) {
    param_2[2] = 0;
  }
  if ((((piVar2[0xf41] != 0) && ((piVar2[0xf43] == 2 || (piVar2[0xf43] == 5)))) &&
      (iVar9 = func_0x82ba4bd8(piVar7), iVar9 != 0)) && (piVar7[0xc11] != 0x1a)) {
    param_2[2] = 0;
  }
  if (piVar7[0x199f] != 0) {
    param_2[2] = 0;
  }
  dVar21 = (double)*(float *)((int)param_7 + 0xb88);
  if (dVar24 <= dVar21) {
    dVar25 = dVar24;
    if (piVar7[0x1bce] != 0) {
      dVar25 = (double)(longlong)*(int *)(piVar7[0x1bce] + 0xe24);
    }
    if (dVar18 < dVar24) {
      dVar18 = (double)*(float *)((int)param_7 + 0x30);
    }
    dVar19 = (double)(float)(dVar18 - dVar25);
    if ((double)(float)(dVar18 - dVar25) < dVar24) {
      dVar19 = dVar24;
    }
    dVar18 = dVar24;
    dVar25 = dVar24;
    if (iVar8 != 0) {
      if (DAT_8333a2c8 == 0) {
        dVar21 = (double)(float)(dVar23 * 0.009999999776482582 + dVar21);
      }
      dVar18 = ABS((double)(float)(dVar21 - dVar19));
      dVar25 = (double)(float)(dVar20 * 0.009999999776482582);
    }
    if (piVar7[0xe45] != 0) {
      iVar8 = func_0x82edbf90(DAT_83576fd0,0x3bc);
      dVar25 = (double)(float)((double)(longlong)(iVar8 / 100) + dVar25);
    }
    if (dVar24 <= dVar25) {
      dVar20 = (double)func_0x82b989e0(piVar7,0);
      fVar4 = (float)(longlong)(int)((float)(dVar20 * dVar25 + 0.09000000357627869) * 10.0) * 0.1;
      uVar13 = (uint)(dVar18 <= (double)fVar4);
      param_2[1] = uVar13;
      if ((param_2[2] == 0) || (uVar14 = 1, uVar13 == 0)) {
        uVar14 = 0;
      }
      param_2[4] = fVar4;
      *param_2 = uVar14;
      param_2[3] = (float)dVar18;
      if (((double)(float)piVar2[0x1d12] < dVar22) && (uVar15 != 0xffffffffffffa9c2)) {
        if (*(short *)(piVar2 + 0x1590) == 2) {
          uVar5 = 0x8b;
        }
        else {
          if (((*(short *)(piVar2 + 0x1590) != 3) && (*(short *)((int)piVar2 + 0x5642) != 0x11)) &&
             (*(short *)((int)piVar2 + 0x5642) != 8)) goto LAB_82d8ab44;
          uVar5 = 0xa1;
        }
        iVar8 = func_0x82edbf90(DAT_83576fd0,uVar5);
        if (iVar8 != 0) {
          param_2[3] = (float)dVar24;
        }
      }
LAB_82d8ab44:
      FUN_82efd1fc(*param_2);
      return;
    }
  }
LAB_82d8ab58:
  FUN_82efd1fc(0);
  return;
}

