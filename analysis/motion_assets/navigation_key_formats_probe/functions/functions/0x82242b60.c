// rea decompile_all
// name: FUN_82242b60
// address: 0x82242b60
// body: available
// range: 0x82242b60-0x822430e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa7320c08b53265b7bce10a60dd17e23c6111c6e1d98b42663a6acc10dd901e0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x822430e4 to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_key_formats_probe/seeds.tsv (sha256 948c67639dd94e69231a35eb1fdde53769dfffc7ae29fa4951ea71f03bdaf496: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82242b60(undefined8 param_1,ulonglong param_2,undefined8 param_3,int param_4)

{
  uint uVar1;
  int *piVar3;
  int iVar4;
  longlong lVar2;
  int iVar5;
  int iVar6;
  ulonglong uVar7;
  float *pfVar8;
  undefined4 *puVar9;
  longlong lVar10;
  double extraout_f1;
  double dVar11;
  double dVar12;
  double dVar13;
  undefined1 auStack_70 [2];
  ushort uStack_6e;
  int iStack_6c;
  int iStack_64;
  
  piVar3 = (int *)FUN_82efc8f8();
  dVar11 = extraout_f1;
  (**(code **)(*piVar3 + 0x10))();
  if ((param_2 & 0xffffffff) == 0) goto LAB_822430d4;
  piVar3[0x1e] = 0;
  piVar3[0x28] = 0;
  dVar13 = 0.0;
  piVar3[8] = 0;
  piVar3[0xd] = 0;
  piVar3[0x11] = 0;
  piVar3[0xc] = 0;
  piVar3[0x12] = 0;
  piVar3[0x1f] = 0;
  piVar3[0x14] = 0;
  piVar3[0x10] = 0;
  piVar3[0x20] = -1;
  piVar3[0x21] = 0;
  piVar3[0x23] = 0;
  piVar3[0x24] = 0;
  FUN_8223f468(auStack_70,piVar3,param_2);
  uVar7 = (ulonglong)uStack_6e;
  if (uVar7 == 0) goto LAB_822430d4;
  piVar3[0x1e] = (uint)uStack_6e;
  iVar4 = func_0x8279df38((uVar7 + 0x1f & 0xffffffe0) + uVar7 * 0x60,0x10,0);
  iVar5 = piVar3[0x1e];
  piVar3[0x14] = iVar4;
  dVar12 = 1.0;
  iVar4 = iVar5 * 0x50 + iVar4;
  iVar6 = 0;
  piVar3[0x10] = iVar4;
  piVar3[0x16] = iVar5 * 4 + iVar4;
  if (0 < iVar5) {
    iVar5 = 0;
    do {
      iVar6 = iVar6 + 1;
      pfVar8 = (float *)(piVar3[0x14] + iVar5);
      iVar5 = iVar5 + 0x50;
      *pfVar8 = (float)dVar13;
      pfVar8[0x10] = 0.0;
      pfVar8[1] = (float)dVar13;
      pfVar8[2] = (float)dVar13;
      pfVar8[3] = 1.0;
      pfVar8[6] = (float)dVar13;
      pfVar8[5] = (float)dVar13;
      pfVar8[4] = (float)dVar13;
      pfVar8[7] = 1.0;
      pfVar8[0xe] = (float)dVar13;
      pfVar8[0xd] = (float)dVar13;
      pfVar8[0xc] = (float)dVar13;
      pfVar8[0xf] = 1.0;
      pfVar8[8] = 1.0;
      pfVar8[9] = 1.0;
      pfVar8[10] = 1.0;
      pfVar8[0xb] = (float)dVar13;
    } while (iVar6 < piVar3[0x1e]);
  }
  FUN_82efca20(piVar3[0x10],0,piVar3[0x1e] << 2);
  FUN_82efca20(piVar3[0x16],0,
               ((ulonglong)(uint)piVar3[0x1e] + ((ulonglong)(uint)piVar3[0x1e] & 0x7fffffff) * 2 &
               0x3fffffff) << 2);
  lVar2 = ((ulonglong)(uint)piVar3[0x1e] + ((ulonglong)(uint)piVar3[0x1e] & 0x7fffffff) * 2 &
          0x3fffffff) * 4 + (ulonglong)(uint)piVar3[0x16];
  piVar3[0x15] = (int)lVar2;
  FUN_82efca20(lVar2,0);
  lVar2 = -1;
  uVar1 = piVar3[0x1e];
  uVar7 = (ulonglong)uVar1;
  if (piVar3[5] == 1) {
    lVar10 = ((ulonglong)uVar1 & 0x3ffffff) << 6;
    if (0x3ffffff < uVar7) {
      lVar10 = -1;
    }
    iVar5 = func_0x8279d3b0();
    if (iVar5 == 0) {
      iVar5 = func_0x8279dd90((lVar10 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      iVar5 = func_0x8279cf88(lVar10);
    }
    if (iVar5 == 0) {
      iVar5 = 0;
    }
    else if (-1 < (longlong)(uVar7 - 1)) {
      pfVar8 = (float *)(iVar5 + -4);
      do {
        pfVar8[1] = (float)dVar13;
        pfVar8[2] = (float)dVar13;
        pfVar8[3] = (float)dVar13;
        pfVar8[4] = (float)dVar12;
        pfVar8[5] = (float)dVar13;
        pfVar8[6] = (float)dVar13;
        pfVar8[7] = (float)dVar13;
        pfVar8[8] = (float)dVar12;
        pfVar8[9] = (float)dVar13;
        pfVar8[10] = (float)dVar13;
        pfVar8[0xb] = (float)dVar13;
        pfVar8[0xc] = (float)dVar12;
        pfVar8[0xd] = (float)dVar13;
        pfVar8[0xe] = (float)dVar13;
        pfVar8[0xf] = (float)dVar13;
        pfVar8 = pfVar8 + 0x10;
        *pfVar8 = (float)dVar12;
        uVar7 = uVar7 - 1;
      } while (uVar7 != 0);
      piVar3[0x17] = iVar5;
      goto LAB_82242e74;
    }
    piVar3[0x17] = iVar5;
  }
  else {
    lVar10 = ((ulonglong)uVar1 & 0x7ffffff) << 5;
    if (0x7ffffff < uVar7) {
      lVar10 = -1;
    }
    iVar5 = func_0x8279d3b0();
    if (iVar5 == 0) {
      iVar5 = func_0x8279dd90((lVar10 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      iVar5 = func_0x8279cf88(lVar10);
    }
    if (iVar5 == 0) {
      iVar5 = 0;
    }
    else if (-1 < (longlong)(uVar7 - 1)) {
      pfVar8 = (float *)(iVar5 + -4);
      do {
        pfVar8[1] = (float)dVar13;
        pfVar8[2] = (float)dVar13;
        pfVar8[3] = (float)dVar13;
        pfVar8[4] = (float)dVar12;
        pfVar8[5] = (float)dVar13;
        pfVar8[6] = (float)dVar13;
        pfVar8[7] = (float)dVar13;
        pfVar8 = pfVar8 + 8;
        *pfVar8 = (float)dVar12;
        uVar7 = uVar7 - 1;
      } while (uVar7 != 0);
    }
    piVar3[0x19] = iVar5;
  }
LAB_82242e74:
  if (piVar3[6] == 1) {
    uVar7 = (ulonglong)(uint)piVar3[0x1e];
    lVar10 = ((ulonglong)(uint)piVar3[0x1e] & 0x3ffffff) << 6;
    if (0x3ffffff < uVar7) {
      lVar10 = -1;
    }
    iVar5 = func_0x8279d3b0();
    if (iVar5 == 0) {
      iVar5 = func_0x8279dd90((lVar10 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      iVar5 = func_0x8279cf88(lVar10);
    }
    if (iVar5 == 0) {
      iVar5 = 0;
    }
    else if (-1 < (longlong)(uVar7 - 1)) {
      pfVar8 = (float *)(iVar5 + -4);
      do {
        pfVar8[1] = (float)dVar13;
        pfVar8[2] = (float)dVar13;
        pfVar8[3] = (float)dVar13;
        pfVar8[4] = (float)dVar12;
        pfVar8[5] = (float)dVar13;
        pfVar8[6] = (float)dVar13;
        pfVar8[7] = (float)dVar13;
        pfVar8[8] = (float)dVar12;
        pfVar8[9] = (float)dVar13;
        pfVar8[10] = (float)dVar13;
        pfVar8[0xb] = (float)dVar13;
        pfVar8[0xc] = (float)dVar12;
        pfVar8[0xd] = (float)dVar13;
        pfVar8[0xe] = (float)dVar13;
        pfVar8[0xf] = (float)dVar13;
        pfVar8 = pfVar8 + 0x10;
        *pfVar8 = (float)dVar12;
        uVar7 = uVar7 - 1;
      } while (uVar7 != 0);
    }
    piVar3[0x18] = iVar5;
  }
  if ((uint)piVar3[0x1e] < 0x10000000) {
    lVar2 = ((ulonglong)(uint)piVar3[0x1e] & 0xfffffff) << 4;
  }
  iVar5 = func_0x8279d3b0();
  if (iVar5 == 0) {
    iVar5 = func_0x8279dd90((lVar2 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar5 = func_0x8279cf88(lVar2);
  }
  uVar1 = piVar3[0x28];
  piVar3[0x1b] = iVar5;
  if (0 < (int)uVar1) {
    lVar10 = ((ulonglong)(uint)piVar3[0x1e] + 0x1f & 0xffffffe0) + (ulonglong)(uint)piVar3[0x15];
    lVar2 = ((ulonglong)uVar1 & 0x7ffffff) * 0x20 + lVar10;
    piVar3[0x29] = (int)lVar10;
    piVar3[0x2a] = (int)lVar2;
    FUN_82efca20(lVar2,0,uVar1 << 2);
    iVar5 = 0;
    if (0 < piVar3[0x28]) {
      iVar4 = 0;
      do {
        iVar5 = iVar5 + 1;
        puVar9 = (undefined4 *)(iVar4 + piVar3[0x29]);
        iVar4 = iVar4 + 0x20;
        *puVar9 = 0;
        puVar9[1] = 0;
        puVar9[2] = 0;
        puVar9[3] = 0;
        puVar9[4] = 0;
      } while (iVar5 < piVar3[0x28]);
    }
  }
  piVar3[0xc] = (int)(float)dVar11;
  piVar3[0x11] = (int)param_2;
  piVar3[0x1f] = piVar3[0x1f] | 1;
  piVar3[9] = param_4;
  func_0x82235e70(dVar11,piVar3 + 9);
  piVar3[0x2e] = (int)(float)dVar13;
  piVar3[0x2d] = (int)(float)dVar13;
  piVar3[0x2c] = (int)(float)dVar13;
  piVar3[0x2f] = (int)(float)dVar12;
  piVar3[0x32] = (int)(float)dVar13;
  piVar3[0x31] = (int)(float)dVar13;
  piVar3[0x30] = (int)(float)dVar13;
  piVar3[0x33] = (int)(float)dVar12;
  uVar7 = (ulonglong)(uint)piVar3[0x1e];
  if (0 < piVar3[0x1e]) {
    iVar5 = 0;
    do {
      *(int *)(iVar5 + piVar3[0x10]) = iStack_6c;
      iVar5 = iVar5 + 4;
      iStack_6c = (uint)*(ushort *)(iStack_6c + 2) + iStack_6c;
      uVar7 = uVar7 - 1;
    } while (uVar7 != 0);
  }
  uVar7 = (ulonglong)(uint)piVar3[0x28];
  if (0 < piVar3[0x28]) {
    iVar5 = 0;
    do {
      *(int *)(iVar5 + piVar3[0x2a]) = iStack_64;
      iStack_64 = iStack_64 + 0x10;
      iVar5 = iVar5 + 4;
      uVar7 = uVar7 - 1;
    } while (uVar7 != 0);
  }
  if ((piVar3[0x14] != 0) && (piVar3[0x11] != 0)) {
    FUN_82efca20(piVar3[0x16],0xff,
                 ((ulonglong)(uint)piVar3[0x1e] + ((ulonglong)(uint)piVar3[0x1e] & 0x7fffffff) * 2 &
                 0x3fffffff) << 2);
  }
  (**(code **)(*piVar3 + 4))(piVar3);
LAB_822430d4:
  FUN_82efc948();
  return;
}

