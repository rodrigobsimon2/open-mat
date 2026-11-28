// rea decompile_all
// name: FUN_82bf02e8
// address: 0x82bf02e8
// body: available
// range: 0x82bf02e8-0x82bf105b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 201db6aba16643c94bcfba3be3db7e63d1b26e78c7ff87a06b73b1676c31e01c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82bf1058 to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure6_probe/seeds.tsv (sha256 2b68eec111438a1e559b43eaea7b1b6f168fb0f96a2d825a22a18574ba5c1339: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bf02e8(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 int param_5)

{
  char cVar1;
  char cVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined8 in_r0;
  int *piVar6;
  int iVar7;
  undefined8 uVar5;
  undefined **ppuVar8;
  uint uVar9;
  int iVar10;
  undefined4 *puVar11;
  uint uVar12;
  char *pcVar13;
  undefined8 *puVar14;
  char *pcVar15;
  float *pfVar16;
  undefined8 *puVar17;
  undefined8 in_r13;
  int *piVar18;
  ulonglong uVar19;
  int *piVar20;
  int iVar21;
  uint *puVar22;
  longlong lVar23;
  longlong lVar24;
  int iVar25;
  uint *puVar26;
  int iVar27;
  ulonglong uVar28;
  double dVar29;
  double dVar30;
  undefined1 in_vs32 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs57 [16];
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103b0;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103f0;
  undefined1 auStack_150 [4];
  undefined4 local_14c;
  
  piVar6 = (int *)FUN_82efc8e8();
  FUN_82efcac0(piVar6 + 0x2fdc,param_4,0x520);
  func_0x82b57278(piVar6 + 0x3124);
  func_0x82b57278(piVar6 + 0x326c);
  func_0x82b57278(piVar6 + 0x33b4);
  func_0x82bef148((double)*(float *)param_4,piVar6,*(undefined4 *)(piVar6[0x38] + 0x664),param_2,
                  param_3);
  uVar3 = *(uint *)(piVar6[0x3a] + 0xbc);
  uVar19 = (ulonglong)uVar3;
  uVar9 = *(uint *)(piVar6[9] + 0x1c);
  lVar23 = ((ulonglong)uVar3 & 0x7ffffff) << 5;
  if (0x7ffffff < uVar19) {
    lVar23 = -1;
  }
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    iVar7 = func_0x8279dd90((lVar23 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar7 = func_0x8279cf88(lVar23);
  }
  dVar29 = 1.0;
  dVar30 = 0.0;
  if (iVar7 == 0) {
    iVar7 = 0;
  }
  else if (-1 < (longlong)(uVar19 - 1)) {
    puVar11 = (undefined4 *)(iVar7 + -0x14);
    uVar28 = uVar19;
    do {
      puVar11[5] = 0;
      puVar11[6] = 0;
      puVar11[7] = 0;
      puVar11 = puVar11 + 8;
      *puVar11 = 0x3f800000;
      uVar28 = uVar28 - 1;
    } while (uVar28 != 0);
  }
  piVar6[0x3d] = iVar7;
  lVar23 = ((ulonglong)uVar3 & 0x7ffffff) << 5;
  if (0x7ffffff < uVar19) {
    lVar23 = -1;
  }
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    iVar7 = func_0x8279dd90((lVar23 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar7 = func_0x8279cf88(lVar23);
  }
  if (iVar7 == 0) {
    iVar7 = 0;
  }
  else if (-1 < (longlong)(uVar19 - 1)) {
    pfVar16 = (float *)(iVar7 + -0x14);
    uVar28 = uVar19;
    do {
      pfVar16[5] = (float)dVar30;
      pfVar16[6] = (float)dVar30;
      pfVar16[7] = (float)dVar30;
      pfVar16 = pfVar16 + 8;
      *pfVar16 = (float)dVar29;
      uVar28 = uVar28 - 1;
    } while (uVar28 != 0);
  }
  piVar18 = piVar6 + 0x3e;
  piVar6[0x3e] = iVar7;
  lVar23 = 2;
  do {
    lVar24 = ((ulonglong)uVar3 & 0x7ffffff) << 5;
    if (0x7ffffff < uVar19) {
      lVar24 = -1;
    }
    iVar7 = func_0x8279d3b0();
    if (iVar7 == 0) {
      iVar7 = func_0x8279dd90((lVar24 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      iVar7 = func_0x8279cf88(lVar24);
    }
    if (iVar7 == 0) {
      iVar7 = 0;
    }
    else if (-1 < (longlong)(uVar19 - 1)) {
      pfVar16 = (float *)(iVar7 + -0x14);
      uVar28 = uVar19;
      do {
        pfVar16[5] = (float)dVar30;
        pfVar16[6] = (float)dVar30;
        pfVar16[7] = (float)dVar30;
        pfVar16 = pfVar16 + 8;
        *pfVar16 = (float)dVar29;
        uVar28 = uVar28 - 1;
      } while (uVar28 != 0);
    }
    lVar23 = lVar23 + -1;
    piVar18 = piVar18 + 1;
    *piVar18 = iVar7;
  } while (lVar23 != 0);
  if (piVar6[0x39] == 0) {
    lVar23 = ((ulonglong)uVar3 & 0x7ffffff) << 5;
    if (0x7ffffff < uVar19) {
      lVar23 = -1;
    }
    iVar7 = func_0x8279d3b0();
    if (iVar7 == 0) {
      iVar7 = func_0x8279dd90((lVar23 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      iVar7 = func_0x8279cf88(lVar23);
    }
    if (iVar7 == 0) {
      iVar7 = 0;
    }
    else if (-1 < (longlong)(uVar19 - 1)) {
      pfVar16 = (float *)(iVar7 + -0x14);
      uVar28 = uVar19;
      do {
        pfVar16[5] = (float)dVar30;
        pfVar16[6] = (float)dVar30;
        pfVar16[7] = (float)dVar30;
        pfVar16 = pfVar16 + 8;
        *pfVar16 = (float)dVar29;
        uVar28 = uVar28 - 1;
      } while (uVar28 != 0);
    }
    piVar6[0x42] = iVar7;
    lVar23 = ((ulonglong)uVar3 & 0x7ffffff) << 5;
    if (0x7ffffff < uVar19) {
      lVar23 = -1;
    }
    iVar7 = func_0x8279d3b0();
    if (iVar7 == 0) {
      iVar7 = func_0x8279dd90((lVar23 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      iVar7 = func_0x8279cf88(lVar23);
    }
    if (iVar7 == 0) {
      iVar7 = 0;
    }
    else if (-1 < (longlong)(uVar19 - 1)) {
      pfVar16 = (float *)(iVar7 + -0x14);
      uVar28 = uVar19;
      do {
        pfVar16[5] = (float)dVar30;
        pfVar16[6] = (float)dVar30;
        pfVar16[7] = (float)dVar30;
        pfVar16 = pfVar16 + 8;
        *pfVar16 = (float)dVar29;
        uVar28 = uVar28 - 1;
      } while (uVar28 != 0);
    }
    piVar6[0x43] = iVar7;
  }
  piVar6[0x41] = 0;
  lVar23 = ((ulonglong)uVar9 & 0x7fffffff) << 1;
  if (0x7fffffff < uVar9) {
    lVar23 = -1;
  }
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    iVar7 = func_0x8279dd90((lVar23 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar7 = func_0x8279cf88(lVar23);
  }
  piVar6[0x3b] = iVar7;
  lVar23 = ((ulonglong)uVar3 & 0x7fffffff) << 1;
  if (0x7fffffff < uVar19) {
    lVar23 = -1;
  }
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    iVar7 = func_0x8279dd90((lVar23 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar7 = func_0x8279cf88(lVar23);
  }
  piVar6[0x3c] = iVar7;
  FUN_82efca20(piVar6[0x3b],0xffffffffffffffff,uVar9 << 1);
  FUN_82efca20(piVar6[0x3c],0xffffffffffffffff,uVar3 << 1);
  iVar7 = (int)in_r0;
  iVar25 = 0;
  if (0 < (int)uVar9) {
    iVar21 = 0;
    iVar10 = 0;
    do {
      iVar7 = piVar6[0x3a];
      if ((*(uint *)(*(int *)(piVar6[9] + 0x18) + iVar10) & 0xfffffffe) != 0) {
        uVar5 = func_0x82754e18();
        iVar7 = func_0x82754e90(iVar7,uVar5);
        if (iVar7 != -1) {
          *(short *)(iVar21 + piVar6[0x3b]) = (short)iVar7;
          *(short *)(iVar7 * 2 + piVar6[0x3c]) = (short)iVar25;
        }
      }
      iVar7 = (int)in_r0;
      iVar25 = iVar25 + 1;
      iVar10 = iVar10 + 8;
      iVar21 = iVar21 + 2;
    } while (iVar25 < (int)uVar9);
  }
  iVar25 = 0;
  if (0 < *(int *)(piVar6[9] + 0x1c)) {
    iVar21 = 0;
    do {
      altv300_21(in_vs32,in_vs57);
      iVar25 = iVar25 + 1;
      iVar10 = *(int *)(piVar6[9] + 0x24) + iVar21;
      iVar21 = iVar21 + 0x30;
      altv207_13(in_vs32,in_vs41);
      pfVar16 = (float *)(iVar7 + iVar10 & 0xfffffff0);
      *pfVar16 = in_register_000103d0 * in_register_000103f0;
      pfVar16[1] = in_register_000103d4 * in_register_000103f0;
      pfVar16[2] = in_register_000103d8 * in_register_000103f0;
      pfVar16[3] = in_vr61 * in_register_000103f0;
    } while (iVar25 < *(int *)(piVar6[9] + 0x1c));
  }
  iVar25 = 0;
  if (0 < *(int *)(piVar6[10] + 0x1c)) {
    iVar21 = 0;
    do {
      altv300_21(in_vs32,in_vs57);
      iVar25 = iVar25 + 1;
      iVar10 = *(int *)(piVar6[10] + 0x24) + iVar21;
      iVar21 = iVar21 + 0x30;
      in_vs57 = altv207_13(in_vs32,in_vs41);
      pfVar16 = (float *)(iVar7 + iVar10 & 0xfffffff0);
      *pfVar16 = in_register_00010390 * in_register_000103b0;
      pfVar16[1] = in_register_00010394 * in_register_000103b0;
      pfVar16[2] = in_register_00010398 * in_register_000103b0;
      pfVar16[3] = in_vr57 * in_register_000103b0;
    } while (iVar25 < *(int *)(piVar6[10] + 0x1c));
  }
  piVar20 = piVar6 + 0x45;
  ppuVar8 = &PTR_s_Ragdoll_Bip_83333f18;
  piVar18 = piVar20;
  do {
    *piVar18 = -1;
    iVar25 = 0;
    iVar7 = piVar6[3];
    if (0 < *(int *)(*(int *)(iVar7 + 0x2c) + 0x1c)) {
      iVar21 = 0;
      do {
        iVar10 = *(int *)(*(int *)(iVar7 + 0x20) + iVar21);
        if (iVar10 < 0) {
          iVar10 = 0;
        }
        else {
          iVar10 = *(int *)(iVar10 * 4 + *(int *)(iVar7 + 8));
        }
        pcVar15 = (char *)(*(uint *)(iVar10 + 0x78) & 0xfffffffe);
        pcVar13 = *ppuVar8;
        do {
          cVar1 = *pcVar15;
          cVar2 = *pcVar13;
          if (cVar1 == '\0') break;
          pcVar15 = pcVar15 + 1;
          pcVar13 = pcVar13 + 1;
        } while (cVar1 == cVar2);
        if (cVar1 == cVar2) {
          *piVar18 = iVar25;
          break;
        }
        iVar25 = iVar25 + 1;
        iVar21 = iVar21 + 4;
      } while (iVar25 < *(int *)(*(int *)(piVar6[3] + 0x2c) + 0x1c));
    }
    ppuVar8 = ppuVar8 + 1;
    piVar18 = piVar18 + 1;
    if (-0x7cccc07d < (int)ppuVar8) {
      func_0x82be50d0(piVar6,1);
      piVar18 = (int *)piVar6[4];
      uVar9 = *(uint *)(*(int *)(piVar6[3] + 0x2c) + 0x1c);
      uVar19 = (ulonglong)uVar9;
      if ((piVar18[2] & 0x3fffffffU) < 0x17) {
        uVar12 = (piVar18[2] & 0x3fffffffU) << 1;
        if (uVar12 < 0x18) {
          uVar12 = 0x17;
        }
        func_0x824b39d0(0xffffffff8327bccc,piVar18,uVar12,0x30);
      }
      iVar7 = 0x17 - piVar18[1];
      if (0 < iVar7) {
        pfVar16 = (float *)(piVar18[1] * 0x30 + *piVar18 + 8);
        do {
          if (pfVar16 != (float *)0x8) {
            pfVar16[-2] = 0.17;
            pfVar16[-1] = (float)dVar30;
            *pfVar16 = (float)dVar29;
            pfVar16[1] = 0.6;
            pfVar16[2] = 0.05;
            pfVar16[3] = 1.4;
            pfVar16[4] = 1.8;
            pfVar16[5] = 0.1;
            pfVar16[6] = 0.3;
            pfVar16[7] = 0.3;
            pfVar16[8] = 0.03;
            pfVar16[9] = 0.1;
          }
          pfVar16 = pfVar16 + 0xc;
          iVar7 = iVar7 + -1;
        } while (iVar7 != 0);
      }
      piVar18[1] = 0x17;
      iVar7 = piVar6[4];
      if ((int)(*(uint *)(iVar7 + 0x14) & 0x3fffffff) < (int)uVar9) {
        uVar28 = ((ulonglong)*(uint *)(iVar7 + 0x14) & 0x3fffffff) << 1;
        if ((int)uVar28 <= (int)uVar9) {
          uVar28 = uVar19;
        }
        func_0x824b39d0(0xffffffff8327bccc,iVar7 + 0xc,uVar28,4);
      }
      *(uint *)(iVar7 + 0x10) = uVar9;
      if (0 < (int)uVar9) {
        iVar7 = 0;
        do {
          *(undefined4 *)(*(int *)(piVar6[4] + 0xc) + iVar7) = 0;
          iVar7 = iVar7 + 4;
          uVar19 = uVar19 - 1;
        } while (uVar19 != 0);
      }
      piVar18 = piVar6 + 0x46;
      puVar11 = &DAT_83333eac;
      lVar23 = 9;
      do {
        if (piVar18[-1] != -1) {
          *(undefined4 *)(*(int *)(piVar6[4] + 0xc) + piVar18[-1] * 4) = puVar11[-1];
        }
        if (*piVar18 != -1) {
          *(undefined4 *)(*(int *)(piVar6[4] + 0xc) + *piVar18 * 4) = *puVar11;
        }
        if (piVar18[1] != -1) {
          *(undefined4 *)(*(int *)(piVar6[4] + 0xc) + piVar18[1] * 4) = puVar11[1];
        }
        puVar11 = puVar11 + 3;
        piVar18 = piVar18 + 3;
        lVar23 = lVar23 + -1;
      } while (lVar23 != 0);
      uVar19 = 0;
      iVar7 = 0;
      piVar18 = piVar20;
      do {
        if (((-1 < iVar7) && (iVar7 < 0x1b)) && (*piVar18 != -1)) {
          iVar25 = *(int *)(*(int *)(piVar6[3] + 0x20) + *piVar18 * 4);
          if ((-1 < iVar25) &&
             (iVar25 = *(int *)(iVar25 * 4 + *(int *)(piVar6[3] + 8)), iVar25 != 0)) {
            func_0x825a3750(auStack_150);
            func_0x825a32c8(iVar25,auStack_150);
            lVar23 = func_0x82be4a18(local_14c);
            uVar19 = lVar23 + uVar19;
          }
        }
        iVar7 = iVar7 + 1;
        piVar18 = piVar18 + 1;
      } while (iVar7 < 0x1b);
      puVar22 = (uint *)(piVar6 + 12000);
      lVar23 = (uVar19 & 0xfffffff) << 4;
      *puVar22 = (uint)uVar19;
      if (0xfffffff < (uVar19 & 0xffffffff)) {
        lVar23 = -1;
      }
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        uVar9 = func_0x8279dd90((lVar23 + 0xfU & 0xffffffff) >> 4,2);
      }
      else {
        uVar9 = func_0x8279cf88(lVar23);
      }
      if (uVar9 == 0) {
        uVar9 = 0;
      }
      else if (-1 < (longlong)(uVar19 - 1)) {
        puVar11 = (undefined4 *)(uVar9 - 8);
        do {
          puVar11[2] = 0;
          puVar11[3] = 0;
          puVar11 = puVar11 + 4;
          *puVar11 = 0;
          uVar19 = uVar19 - 1;
        } while (uVar19 != 0);
      }
      uVar12 = 0;
      puVar26 = (uint *)(piVar6 + 11999);
      *puVar26 = uVar9;
      if (*puVar22 != 0) {
        iVar7 = 0;
        do {
          uVar12 = uVar12 + 1;
          *(int **)(*puVar26 + iVar7 + 4) = piVar6 + 0x2ee4;
          *(undefined4 *)(*puVar26 + iVar7) = 0;
          *(undefined4 *)(*puVar26 + iVar7 + 8) = 0;
          iVar7 = iVar7 + 0x10;
        } while (uVar12 < *puVar22);
      }
      uVar19 = 0;
      iVar7 = 0;
      do {
        if (((-1 < iVar7) && (iVar7 < 0x1b)) && (*piVar20 != -1)) {
          iVar25 = *(int *)(*(int *)(piVar6[3] + 0x20) + *piVar20 * 4);
          if ((-1 < iVar25) &&
             (iVar25 = *(int *)(iVar25 * 4 + *(int *)(piVar6[3] + 8)), iVar25 != 0)) {
            func_0x825a3750(auStack_150);
            func_0x825a32c8(iVar25,auStack_150);
            lVar23 = func_0x82be4b60(local_14c,(uVar19 & 0xfffffff) * 0x10 + (ulonglong)*puVar26);
            uVar19 = lVar23 + uVar19;
          }
        }
        iVar7 = iVar7 + 1;
        piVar20 = piVar20 + 1;
      } while (iVar7 < 0x1b);
      iVar7 = 0;
      do {
        if (piVar6[iVar7 + 0x45] != -1) {
          iVar25 = *(int *)(*(int *)(piVar6[3] + 0x20) + piVar6[iVar7 + 0x45] * 4);
          if (iVar25 < 0) {
            iVar25 = 0;
          }
          else {
            iVar25 = *(int *)(iVar25 * 4 + *(int *)(piVar6[3] + 8));
          }
          if (iVar7 == 0) {
            uVar9 = *(uint *)(iVar25 + 0x2c) & 0xffff0008 | iVar7 << 4 | 0x80000008;
          }
          else {
            uVar9 = (*(uint *)(iVar25 + 0x2c) & 0xffff0008 | iVar7 << 4) & 0x7fffffff | 8;
          }
          *(uint *)(iVar25 + 0x2c) = uVar9;
          func_0x825a09d0(iVar25,piVar6 + 0x2ecf);
        }
        piVar18 = (int *)in_r13;
        iVar7 = iVar7 + 1;
      } while (iVar7 < 0x1b);
      lVar23 = 0;
      if (0 < (int)uVar3) {
        iVar25 = 0;
        iVar7 = 0;
        do {
          piVar18 = (int *)piVar6[0x3a];
          if (((int)lVar23 < 0) || (piVar18[0x2f] <= (int)lVar23)) {
            iVar21 = 0;
          }
          else {
            iVar21 = piVar18[0x2e] + iVar7;
          }
          iVar21 = *(int *)(iVar21 + 0x30);
          iVar10 = (**(code **)(*piVar18 + 4))(piVar18,lVar23);
          iVar27 = iVar25 + piVar6[0x3d];
          func_0x827a3f78(iVar27,iVar10);
          *(undefined8 *)(iVar27 + 0x10) = *(undefined8 *)(iVar10 + 0x30);
          *(undefined8 *)(iVar27 + 0x18) = *(undefined8 *)(iVar10 + 0x38);
          if (iVar21 == -1) {
            puVar17 = (undefined8 *)(iVar25 + piVar6[0x3d]);
            puVar14 = (undefined8 *)(iVar25 + piVar6[0x3e]);
            *puVar14 = *puVar17;
            puVar14[1] = puVar17[1];
            puVar14[2] = puVar17[2];
            puVar14[3] = puVar17[3];
          }
          else {
            func_0x82be3f90(piVar6[0x3e] + iVar25,iVar21 * 0x20 + piVar6[0x3e],iVar25 + piVar6[0x3d]
                           );
          }
          piVar18 = (int *)in_r13;
          lVar23 = lVar23 + 1;
          iVar7 = iVar7 + 0x50;
          iVar25 = iVar25 + 0x20;
        } while ((int)lVar23 < (int)uVar3);
      }
      func_0x82be6638(piVar6);
      func_0x82be6100(piVar6);
      func_0x82be5358(piVar6);
      if (param_5 != 0) {
        (**(code **)(*piVar6 + 4))(piVar6,*(undefined4 *)(DAT_833564a8 + 0x100));
      }
      piVar18 = *(int **)(*(int *)(*piVar18 + 8) + 0x2c);
      puVar11 = (undefined4 *)(**(code **)(*piVar18 + 4))(piVar18,0x10);
      *(undefined2 *)(puVar11 + 1) = 0x10;
      uVar4 = *(undefined4 *)(DAT_833564a8 + 0x100);
      *(undefined2 *)((int)puVar11 + 6) = 1;
      puVar11[2] = &DAT_82136d94;
      *puVar11 = &DAT_82136dac;
      puVar11[2] = &DAT_82136da0;
      puVar11[3] = uVar4;
      piVar18 = piVar6 + 0x2edb;
      piVar6[0x2eda] = (int)puVar11;
      uVar3 = *(uint *)(*(int *)(piVar6[3] + 0x2c) + 0x1c);
      uVar19 = (ulonglong)uVar3;
      if ((int)(piVar6[0x2edd] & 0x3fffffffU) < (int)uVar3) {
        uVar28 = ((ulonglong)(uint)piVar6[0x2edd] & 0x3fffffff) << 1;
        if ((int)uVar28 <= (int)uVar3) {
          uVar28 = uVar19;
        }
        func_0x824b39d0(0xffffffff8327bccc,piVar18,uVar28,4);
      }
      iVar7 = 0;
      if (0 < (longlong)(uVar19 - (uint)piVar6[0x2edc])) {
        do {
          iVar7 = iVar7 + 1;
        } while (iVar7 < (int)(uVar3 - piVar6[0x2edc]));
      }
      piVar6[0x2edc] = uVar3;
      uVar28 = 0;
      if (3 < (int)uVar3) {
        iVar7 = 0;
        do {
          iVar25 = iVar7 + 0xc;
          uVar28 = uVar28 + 4;
          *(float *)(iVar7 + *piVar18) = (float)dVar30;
          *(float *)(iVar7 + *piVar18 + 4) = (float)dVar30;
          iVar7 = iVar7 + 0x10;
          *(float *)(iVar25 + *piVar18 + -4) = (float)dVar30;
          *(float *)(iVar25 + *piVar18) = (float)dVar30;
        } while ((int)uVar28 < (int)(uVar3 - 3));
      }
      if ((int)uVar28 < (int)uVar3) {
        lVar23 = uVar19 - uVar28;
        lVar24 = (uVar28 & 0x3fffffff) << 2;
        do {
          *(float *)((int)lVar24 + *piVar18) = (float)dVar30;
          lVar24 = lVar24 + 4;
          lVar23 = lVar23 + -1;
        } while (lVar23 != 0);
      }
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        uVar19 = func_0x8279dd90(0xc,1);
      }
      else {
        uVar19 = func_0x8279cf88(0xbc);
      }
      if ((uVar19 & 0xffffffff) == 0) {
        iVar7 = 0;
      }
      else {
        iVar7 = func_0x82be2068(uVar19,piVar6);
      }
      piVar6[0x2ede] = iVar7;
      if (DAT_83574928 != 7) {
        iVar7 = func_0x8279d3b0();
        if (iVar7 == 0) {
          uVar19 = func_0x8279dd90(0x82,1);
        }
        else {
          uVar19 = func_0x8279cf88(0x820);
        }
        if ((uVar19 & 0xffffffff) == 0) {
          iVar7 = 0;
        }
        else {
          iVar7 = func_0x82be45f8(uVar19,piVar6);
        }
        piVar6[0x3502] = iVar7;
      }
      piVar6[0x35e8] = 1;
      FUN_82efc938();
      return;
    }
  } while( true );
}

