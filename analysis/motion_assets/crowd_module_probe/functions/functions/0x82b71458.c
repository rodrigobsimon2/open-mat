// rea decompile_all
// name: FUN_82b71458
// address: 0x82b71458
// body: available
// range: 0x82b71458-0x82b71d83 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82b71d80 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b71458(undefined8 param_1,ulonglong param_2,ulonglong param_3,int param_4,int param_5)

{
  float fVar1;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined8 uVar2;
  int iVar8;
  int iVar9;
  undefined4 *puVar10;
  undefined8 *puVar11;
  uint uVar12;
  ulonglong uVar13;
  uint *puVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  int *piVar18;
  ulonglong uVar19;
  longlong lVar20;
  longlong lVar21;
  int iVar22;
  double dVar23;
  float local_c0;
  float fStack_bc;
  float local_b8;
  undefined1 auStack_b0 [176];
  
  piVar3 = (int *)FUN_82efc8d0();
  if ((param_2 & 0xffffffff) != 0) {
    iVar4 = func_0x827a4b28(param_2,0,0,0);
    iVar7 = *(int *)(iVar4 + 0xc);
    iVar5 = 0;
    if (3 < iVar7) {
      iVar6 = 0;
      do {
        iVar5 = iVar5 + 4;
        iVar8 = *(int *)(iVar4 + 0x14) + iVar6;
        fVar1 = *(float *)(iVar8 + 0x10);
        *(float *)(iVar8 + 0x10) = -*(float *)(iVar8 + 4);
        *(float *)(*(int *)(iVar4 + 0x14) + iVar6 + 4) = -fVar1;
        iVar8 = *(int *)(iVar4 + 0x14) + iVar6;
        fVar1 = *(float *)(iVar8 + 0x14);
        *(float *)(iVar8 + 0x14) = -*(float *)(iVar8 + 8);
        *(float *)(*(int *)(iVar4 + 0x14) + iVar6 + 8) = -fVar1;
        iVar8 = *(int *)(iVar4 + 0x14) + iVar6;
        fVar1 = *(float *)(iVar8 + 0x40);
        *(float *)(iVar8 + 0x40) = -*(float *)(iVar8 + 0x34);
        *(float *)(*(int *)(iVar4 + 0x14) + iVar6 + 0x34) = -fVar1;
        iVar8 = *(int *)(iVar4 + 0x14) + iVar6;
        fVar1 = *(float *)(iVar8 + 0x44);
        *(float *)(iVar8 + 0x44) = -*(float *)(iVar8 + 0x38);
        *(float *)(*(int *)(iVar4 + 0x14) + iVar6 + 0x38) = -fVar1;
        iVar8 = *(int *)(iVar4 + 0x14) + iVar6;
        fVar1 = *(float *)(iVar8 + 0x70);
        *(float *)(iVar8 + 0x70) = -*(float *)(iVar8 + 100);
        *(float *)(*(int *)(iVar4 + 0x14) + iVar6 + 100) = -fVar1;
        iVar8 = *(int *)(iVar4 + 0x14) + iVar6;
        fVar1 = *(float *)(iVar8 + 0x74);
        *(float *)(iVar8 + 0x74) = -*(float *)(iVar8 + 0x68);
        *(float *)(*(int *)(iVar4 + 0x14) + iVar6 + 0x68) = -fVar1;
        iVar8 = *(int *)(iVar4 + 0x14) + iVar6;
        fVar1 = *(float *)(iVar8 + 0xa0);
        *(float *)(iVar8 + 0xa0) = -*(float *)(iVar8 + 0x94);
        *(float *)(*(int *)(iVar4 + 0x14) + iVar6 + 0x94) = -fVar1;
        iVar8 = *(int *)(iVar4 + 0x14) + iVar6;
        fVar1 = *(float *)(iVar8 + 0xa4);
        *(float *)(iVar8 + 0xa4) = -*(float *)(iVar8 + 0x98);
        *(float *)(*(int *)(iVar4 + 0x14) + iVar6 + 0x98) = -fVar1;
        iVar6 = iVar6 + 0xc0;
      } while (iVar5 < iVar7 + -3);
    }
    if (iVar5 < iVar7) {
      iVar7 = iVar7 - iVar5;
      iVar5 = iVar5 * 0x30;
      do {
        iVar6 = *(int *)(iVar4 + 0x14) + iVar5;
        fVar1 = *(float *)(iVar6 + 0x10);
        *(float *)(iVar6 + 0x10) = -*(float *)(iVar6 + 4);
        *(float *)(*(int *)(iVar4 + 0x14) + iVar5 + 4) = -fVar1;
        iVar6 = *(int *)(iVar4 + 0x14) + iVar5;
        fVar1 = *(float *)(iVar6 + 0x14);
        *(float *)(iVar6 + 0x14) = -*(float *)(iVar6 + 8);
        *(float *)(*(int *)(iVar4 + 0x14) + iVar5 + 8) = -fVar1;
        iVar5 = iVar5 + 0x30;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
    iVar7 = *(int *)(iVar4 + 4);
    iVar5 = 0;
    if (3 < iVar7) {
      iVar6 = 0;
      do {
        iVar5 = iVar5 + 4;
        iVar8 = *(int *)(iVar4 + 0x18) + iVar6;
        *(float *)(iVar8 + 4) = -*(float *)(iVar8 + 4);
        iVar8 = *(int *)(iVar4 + 0x18) + iVar6;
        *(float *)(iVar8 + 8) = -*(float *)(iVar8 + 8);
        iVar8 = *(int *)(iVar4 + 0x18) + iVar6;
        *(float *)(iVar8 + 0x10) = -*(float *)(iVar8 + 0x10);
        iVar8 = *(int *)(iVar4 + 0x18) + iVar6;
        *(float *)(iVar8 + 0x14) = -*(float *)(iVar8 + 0x14);
        iVar8 = *(int *)(iVar4 + 0x18) + iVar6;
        *(float *)(iVar8 + 0x1c) = -*(float *)(iVar8 + 0x1c);
        iVar8 = *(int *)(iVar4 + 0x18) + iVar6;
        *(float *)(iVar8 + 0x20) = -*(float *)(iVar8 + 0x20);
        iVar8 = *(int *)(iVar4 + 0x18) + iVar6;
        *(float *)(iVar8 + 0x28) = -*(float *)(iVar8 + 0x28);
        iVar8 = *(int *)(iVar4 + 0x18) + iVar6;
        *(float *)(iVar8 + 0x2c) = -*(float *)(iVar8 + 0x2c);
        iVar6 = iVar6 + 0x30;
      } while (iVar5 < iVar7 + -3);
    }
    if (iVar5 < iVar7) {
      iVar7 = iVar7 - iVar5;
      iVar5 = iVar5 * 0xc;
      do {
        iVar6 = *(int *)(iVar4 + 0x18) + iVar5;
        *(float *)(iVar6 + 4) = -*(float *)(iVar6 + 4);
        iVar6 = *(int *)(iVar4 + 0x18) + iVar5;
        *(float *)(iVar6 + 8) = -*(float *)(iVar6 + 8);
        iVar5 = iVar5 + 0xc;
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
    piVar18 = piVar3 + 4;
    func_0x82c49338(piVar18,iVar4);
    func_0x82c49338(piVar3 + 0x44,iVar4);
    *piVar3 = iVar4;
    iVar4 = func_0x82a78608(piVar18);
    iVar7 = *(int *)(iVar4 + 8);
    uVar19 = 0;
    uVar12 = 0;
    lVar20 = 0;
    if (0 < iVar7) {
      do {
        iVar5 = func_0x82c48ea0(piVar18,lVar20);
        iVar6 = func_0x827a0308(iVar5,0xffffffff82134fec,3);
        if (iVar6 == 0) {
          uVar19 = *(uint *)(iVar5 + 0x14) + uVar19;
          uVar12 = *(int *)(iVar5 + 0x40) + uVar12;
        }
        lVar20 = lVar20 + 1;
      } while ((int)lVar20 < iVar7);
      if (1 < (int)uVar12) {
        uVar12 = 1;
      }
    }
    piVar3[0x84] = uVar12;
    lVar21 = -1;
    lVar20 = ((ulonglong)uVar12 & 0x3fffffff) << 2;
    if (0x3fffffff < uVar12) {
      lVar20 = -1;
    }
    iVar7 = func_0x8279d3b0();
    if (iVar7 == 0) {
      iVar7 = func_0x8279dd90((lVar20 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      iVar7 = func_0x8279cf88(lVar20);
    }
    piVar3[0x85] = iVar7;
    lVar20 = ((ulonglong)uVar12 & 0x3fffffff) << 2;
    if (0x3fffffff < uVar12) {
      lVar20 = -1;
    }
    iVar7 = func_0x8279d3b0();
    if (iVar7 == 0) {
      iVar7 = func_0x8279dd90((lVar20 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      iVar7 = func_0x8279cf88(lVar20);
    }
    piVar3[0x86] = iVar7;
    iVar7 = (int)uVar19;
    piVar3[0x88] = iVar7;
    uVar2 = func_0x8279c6c8();
    func_0x8279d358(0x1b);
    if (0 < iVar7) {
      if ((uVar19 & 0xffffffff) < 0x10000000) {
        lVar21 = (uVar19 & 0xfffffff) << 4;
      }
      iVar5 = func_0x8279d3b0();
      if (iVar5 == 0) {
        iVar5 = func_0x8279dd90((lVar21 + 0xfU & 0xffffffff) >> 4,2);
      }
      else {
        iVar5 = func_0x8279cf88(lVar21);
      }
      piVar3[0x8a] = iVar5;
      iVar5 = func_0x8279d3b0();
      if (iVar5 == 0) {
        iVar5 = func_0x8279dd90((uVar19 + 0xf & 0xffffffff) >> 4,2);
      }
      else {
        iVar5 = func_0x8279cf88(uVar19);
      }
      piVar3[0x8c] = iVar5;
      uVar13 = 0;
      if (3 < iVar7) {
        iVar5 = 0;
        do {
          iVar8 = iVar5 + 0x30;
          puVar10 = (undefined4 *)(piVar3[0x8a] + iVar5);
          *puVar10 = 0xffffffff;
          puVar10[1] = 0;
          puVar10[2] = 0;
          puVar10[3] = 0;
          iVar6 = (int)uVar13;
          *(undefined1 *)(iVar6 + piVar3[0x8c]) = 0;
          iVar9 = piVar3[0x8a] + iVar5;
          *(undefined4 *)(iVar9 + 0x10) = 0xffffffff;
          *(undefined4 *)(iVar9 + 0x14) = 0;
          *(undefined4 *)(iVar9 + 0x18) = 0;
          iVar5 = iVar5 + 0x40;
          *(undefined4 *)(iVar9 + 0x1c) = 0;
          *(undefined1 *)(iVar6 + piVar3[0x8c] + 1) = 0;
          iVar9 = piVar3[0x8a] + iVar8;
          *(undefined4 *)(iVar9 + -0x10) = 0xffffffff;
          *(undefined4 *)(iVar9 + -0xc) = 0;
          *(undefined4 *)(iVar9 + -8) = 0;
          *(undefined4 *)(iVar9 + -4) = 0;
          *(undefined1 *)(iVar6 + piVar3[0x8c] + 2) = 0;
          puVar10 = (undefined4 *)(piVar3[0x8a] + iVar8);
          *puVar10 = 0xffffffff;
          puVar10[1] = 0;
          puVar10[2] = 0;
          puVar10[3] = 0;
          uVar13 = uVar13 + 4;
          *(undefined1 *)(iVar6 + piVar3[0x8c] + 3) = 0;
        } while ((int)uVar13 < iVar7 + -3);
      }
      if ((int)uVar13 < iVar7) {
        lVar21 = uVar19 - uVar13;
        lVar20 = (uVar13 & 0xfffffff) << 4;
        do {
          puVar10 = (undefined4 *)(piVar3[0x8a] + (int)lVar20);
          lVar20 = lVar20 + 0x10;
          puVar10[2] = 0;
          *puVar10 = 0xffffffff;
          puVar10[3] = 0;
          puVar10[1] = 0;
          *(undefined1 *)((int)uVar13 + piVar3[0x8c]) = 0;
          uVar13 = uVar13 + 1;
          lVar21 = lVar21 + -1;
        } while (lVar21 != 0);
      }
    }
    func_0x8279d358(uVar2);
    iVar5 = 0;
    lVar20 = 0;
    iVar7 = *(int *)(iVar4 + 8);
    if (0 < iVar7) {
      iVar6 = 0;
      do {
        iVar8 = func_0x82c48ea0(piVar18,lVar20);
        iVar9 = func_0x827a0308(iVar8,0xffffffff82134fec,3);
        if (iVar9 == 0) {
          iVar9 = *(int *)(iVar8 + 0x40);
          iVar17 = 0;
          if (0 < iVar9) {
            iVar16 = 0;
            do {
              if (iVar9 <= iVar17) break;
              lVar21 = 0;
              iVar9 = *(int *)(iVar16 + *(int *)(iVar8 + 0x44)) * 0x30;
              *(undefined4 *)piVar3[0x85] = 0;
              puVar14 = (uint *)(*(int *)(*(int *)(iVar4 + 0x14) + iVar9 + 0x2c) + iVar6);
              if (0 < (int)puVar14[1]) {
                iVar22 = iVar5 << 4;
                do {
                  puVar10 = (undefined4 *)
                            func_0x82c48f78(piVar18,lVar20,(ulonglong)*puVar14 + lVar21);
                  iVar15 = piVar3[0x8a] + iVar22;
                  *(undefined4 *)(iVar15 + 4) = *puVar10;
                  *(undefined4 *)(iVar15 + 8) = puVar10[1];
                  *(undefined4 *)(iVar15 + 0xc) = puVar10[2];
                  puVar11 = (undefined8 *)func_0x82c42300(auStack_b0,0xffffffff83541fe0,0);
                  uVar2 = puVar11[1];
                  lVar21 = lVar21 + 1;
                  fStack_bc = (float)*puVar11;
                  local_c0 = (float)((ulonglong)*puVar11 >> 0x20);
                  *(float *)(piVar3[0x8a] + iVar22 + 4) =
                       local_c0 + *(float *)(piVar3[0x8a] + iVar22 + 4);
                  *(float *)(piVar3[0x8a] + iVar22 + 8) =
                       *(float *)(piVar3[0x8a] + iVar22 + 8) + fStack_bc;
                  local_b8 = (float)((ulonglong)uVar2 >> 0x20);
                  *(float *)(piVar3[0x8a] + iVar22 + 0xc) =
                       *(float *)(piVar3[0x8a] + iVar22 + 0xc) + local_b8;
                  *(undefined4 *)(piVar3[0x8a] + iVar22) = 0;
                  iVar22 = iVar22 + 0x10;
                  *(undefined1 *)(iVar5 + piVar3[0x8c]) = 0;
                  iVar5 = iVar5 + 1;
                  puVar14 = (uint *)(*(int *)(*(int *)(iVar4 + 0x14) + iVar9 + 0x2c) + iVar6);
                } while ((int)lVar21 < (int)puVar14[1]);
              }
              iVar9 = *(int *)(iVar8 + 0x40);
              iVar17 = iVar17 + 1;
              iVar16 = iVar16 + 4;
            } while (iVar17 < iVar9);
          }
        }
        lVar20 = lVar20 + 1;
        iVar6 = iVar6 + 8;
      } while ((int)lVar20 < iVar7);
    }
    iVar7 = (int)((param_3 + (param_3 & 0x3fffffff) * 4 & 0xffffffff) << 1);
    piVar3[0x89] = iVar7;
    if (param_4 == 0) {
      iVar4 = 0;
      dVar23 = (double)((float)(longlong)iVar7 * 0.1);
      if (0 < piVar3[0x88]) {
        iVar7 = 0;
        do {
          uVar12 = func_0x827a87d0();
          if (dVar23 <= (double)(longlong)(int)(uVar12 % 100)) {
            *(undefined4 *)(piVar3[0x8a] + iVar7) = 0xffffffff;
            *(undefined1 *)(piVar3[0x8c] + iVar4) = 0xff;
          }
          iVar4 = iVar4 + 1;
          iVar7 = iVar7 + 0x10;
        } while (iVar4 < piVar3[0x88]);
      }
    }
    else {
      iVar7 = 0;
      if (0 < piVar3[0x88]) {
        iVar4 = 0;
        do {
          if (*(char *)(param_5 + 0x119c + iVar7) == '\0') {
            *(undefined4 *)(piVar3[0x8a] + iVar4) = 0xffffffff;
            *(undefined1 *)(piVar3[0x8c] + iVar7) = 0xff;
          }
          iVar7 = iVar7 + 1;
          iVar4 = iVar4 + 0x10;
        } while (iVar7 < piVar3[0x88]);
      }
    }
    iVar7 = 0;
    if (0 < piVar3[0x84]) {
      iVar4 = 0;
      do {
        iVar5 = 0;
        iVar6 = 0;
        if (0 < piVar3[0x88]) {
          iVar8 = 0;
          iVar5 = 0;
          do {
            if (iVar7 == *(int *)(piVar3[0x8a] + iVar8)) {
              iVar5 = iVar5 + 1;
            }
            iVar6 = iVar6 + 1;
            iVar8 = iVar8 + 0x10;
          } while (iVar6 < piVar3[0x88]);
        }
        iVar7 = iVar7 + 1;
        *(int *)(iVar4 + piVar3[0x86]) = iVar5;
        iVar4 = iVar4 + 4;
      } while (iVar7 < piVar3[0x84]);
    }
  }
  FUN_82efc920();
  return;
}

