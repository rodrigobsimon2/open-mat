// rea decompile_all
// name: FUN_82e5aa20
// address: 0x82e5aa20
// body: available
// range: 0x82e5aa20-0x82e5b26f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b22f5b7901afb08f9fd5763ad0ebb14d5a7aeb2015094d4ab79f684aab17c108
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_blend_probe/seeds.tsv (sha256 65a5e2bafb7b731416bf1a1b77e82f05ae1ed14f36b9bfa30a9696cda2f113c2: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e5aa20(undefined8 param_1,undefined8 param_2,uint *param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  undefined4 *puVar7;
  undefined8 uVar6;
  int iVar8;
  int iVar9;
  uint uVar10;
  char cVar11;
  bool bVar12;
  ulonglong uVar13;
  int iVar14;
  uint uVar15;
  ulonglong uVar16;
  int iVar17;
  bool bVar18;
  bool bVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  undefined1 auStack_220 [4];
  undefined4 local_21c;
  undefined4 local_200;
  undefined4 uStack_1fc;
  undefined4 local_1f8;
  undefined4 uStack_1f4;
  undefined4 local_1f0;
  undefined4 uStack_1ec;
  undefined4 local_1e8;
  float fStack_1e4;
  undefined4 local_1e0;
  undefined4 uStack_1dc;
  undefined4 local_1d8;
  undefined4 uStack_1d4;
  undefined4 local_1d0;
  undefined4 local_1cc;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined4 local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
  longlong local_1b0;
  undefined4 local_1a0;
  int local_19c;
  int local_198;
  int local_164;
  undefined1 auStack_150 [60];
  undefined4 local_114;
  undefined1 auStack_100 [256];
  
  FUN_82efc8dc();
  puVar7 = (undefined4 *)FUN_82efd1b4();
  iVar2 = (int)param_2;
  iVar8 = *(int *)(iVar2 + 4);
  local_200 = 0;
  uStack_1fc = 0;
  dVar24 = 0.0;
  local_1f8 = 0;
  local_1f0 = 0;
  uStack_1f4 = 0xffffffff;
  fStack_1e4 = 0.0;
  uStack_1ec = 0;
  local_1e8 = 0;
  local_1e0 = 8;
  uStack_1dc = 1;
  local_1d8 = 0;
  uStack_1d4 = 0xffffffff;
  local_1d0 = 0;
  local_1cc = 0;
  local_1c8 = 0;
  local_1c4 = 0xffffffff;
  local_1c0 = 0xffffffff;
  local_1bc = 0xffffffff;
  local_1b8 = 0;
  local_1b4 = 0;
  FUN_82efcac0(&local_1a0,(ulonglong)*(uint *)(iVar8 + 0x6ee4) + 0x330,0x50);
  if (local_19c == 3) {
    uVar6 = func_0x82b9c7e8(iVar8,&local_1a0);
    iVar8 = func_0x82b97330(iVar8,uVar6);
  }
  else {
    uVar6 = func_0x82b994e8();
    iVar8 = func_0x82b99578(iVar8,uVar6);
  }
  if ((iVar8 != 0) && ((*(short *)(iVar8 + 2) == 2 || (*(short *)(iVar8 + 2) == 3)))) {
    *(float *)(iVar2 + 0x7c) = (float)dVar24;
    *(undefined4 *)(iVar2 + 0x78) = 0;
    goto LAB_82e5b208;
  }
  if (param_4 == 0) {
    *(undefined4 *)(*(int *)(iVar2 + 4) + 0x3e60) = 0x7fffffff;
  }
  else {
    *(undefined4 *)(*(int *)(iVar2 + 4) + 0x3e60) = 0;
  }
  iVar9 = *(int *)(iVar2 + 4);
  dVar22 = 1.0;
  *(float *)(iVar9 + 0x2c78) = (float)dVar24;
  *(float *)(iVar9 + 0x2c74) = (float)dVar24;
  *(float *)(iVar9 + 0x2c70) = (float)dVar24;
  *(undefined4 *)(iVar9 + 0x2c7c) = 0x3f800000;
  iVar9 = *(int *)(iVar2 + 4);
  iVar14 = *(int *)(iVar9 + 0x426c);
  uVar16 = (ulonglong)*(uint *)(iVar14 + 0x2b4);
  uVar13 = (ulonglong)*(uint *)(iVar14 + 0x2b8);
  dVar21 = (double)*(float *)(iVar14 + 0x2b0);
  dVar20 = dVar24;
  if ((dVar24 <= (double)*(float *)(iVar14 + 0xac)) &&
     (dVar20 = (double)*(float *)(*(int *)(iVar9 + 0x426c) + 0xac), 1.0 < dVar20)) {
    dVar20 = dVar22;
  }
  dVar23 = (double)*(float *)(*(int *)(iVar9 + 0x426c) + 0xc4);
  if (param_4 != 0) {
    dVar20 = (double)FUN_82efda48((double)*(float *)(iVar9 + 0x3e40),
                                  -(double)*(float *)(iVar9 + 0x3e48));
    dVar21 = (double)func_0x827a47f8((double)((float)dVar20 -
                                             *(float *)(*(int *)(iVar2 + 4) + 0x3dbc)));
    uVar16 = func_0x82bc3f20();
    dVar23 = dVar24;
    uVar13 = func_0x82bc3fb0(dVar21);
    dVar24 = dVar23;
    dVar20 = dVar22;
  }
  iVar9 = *(int *)(iVar2 + 4);
  iVar14 = (int)uVar13;
  if ((*(int *)(iVar9 + 0x3994) == 0) ||
     ((*(int *)(iVar9 + 0x39a8) == 0 && (*(int *)(iVar9 + 0x39b8) == 0)))) {
    if ((iVar14 < 2) || (bVar18 = true, 6 < iVar14)) {
      bVar18 = false;
    }
    if ((iVar14 < 3) || (uVar15 = 1, 5 < iVar14)) {
      uVar15 = 0;
    }
  }
  else {
    bVar18 = uVar16 != 0;
    uVar15 = (uint)LZCOUNT((int)uVar16 + -2) >> 5;
  }
  iVar17 = (((int)*(uint *)(iVar9 + 0x395c) >> 0x1f) - ((int)DAT_8333a56c >> 0x1f)) +
           (uint)(DAT_8333a56c <= *(uint *)(iVar9 + 0x395c));
  if ((*(int *)(iVar9 + 0x3160) == 1) || (*(int *)(iVar9 + 0x3104) != 0)) {
    iVar17 = 1;
  }
  uVar10 = *(uint *)(*(int *)(iVar9 + 0x426c) + 0x2a8);
  if (((uVar10 & 0x20000000) != 0) || (bVar3 = true, (uVar10 & 0x10000000) != 0)) {
    bVar3 = false;
  }
  if (((bVar18) || (iVar9 = func_0x82c5f528(), iVar9 != 0)) ||
     ((iVar17 != 0 && (iVar9 = func_0x82c5eaa8(dVar24,*(undefined4 *)(iVar2 + 4),1), iVar9 != 0))))
  {
    bVar18 = true;
  }
  else {
    bVar18 = false;
  }
  if ((uVar15 == 0) && (iVar9 = func_0x82c5f528(*(undefined4 *)(iVar2 + 4)), iVar9 != 0)) {
    iVar9 = func_0x82c635a0(*(undefined4 *)(iVar2 + 4),1);
    bVar5 = false;
    if (iVar9 != 0) goto LAB_82e5ad34;
  }
  else {
LAB_82e5ad34:
    bVar5 = true;
  }
  bVar12 = false;
  bVar4 = false;
  uVar10 = 0;
  if (DAT_8333a59c == 0) {
    uVar10 = 1;
    if ((double)DAT_8333a43c < dVar20) {
      bVar19 = (double)DAT_8333a440 < dVar23;
      uVar10 = 1;
      goto LAB_82e5adbc;
    }
LAB_82e5adc4:
    bVar12 = false;
  }
  else if (DAT_8333a59c == 1) {
    uVar10 = func_0x82a785b8((ulonglong)*(uint *)(*(int *)(iVar2 + 4) + 0x426c) + 4);
    if (dVar20 <= (double)DAT_8333a43c) goto LAB_82e5adc4;
    bVar19 = (double)DAT_8333a440 < dVar23;
LAB_82e5adbc:
    bVar12 = true;
    if (!bVar19) goto LAB_82e5adc4;
  }
  else if (DAT_8333a59c == 2) {
    bVar19 = (double)DAT_8333a43c < dVar20;
    uVar10 = *(uint *)(*(int *)(*(int *)(iVar2 + 4) + 0x426c) + 0x2a8) >> 0x17 & 1;
    goto LAB_82e5adbc;
  }
  if (DAT_8333a570 != 0) {
    if (*(int *)(iVar2 + 0x78) == 0) {
      if ((uVar10 != 0) && (bVar12)) {
        *(undefined4 *)(iVar2 + 0x78) = 1;
      }
      *(float *)(iVar2 + 0x7c) = (float)dVar24;
    }
    if (*(int *)(iVar2 + 0x78) == 0) {
      *(float *)(iVar2 + 0x7c) = (float)dVar24;
      goto LAB_82e5ae50;
    }
    dVar23 = (double)DAT_8333a444;
    if (dVar20 <= dVar23) {
      *(float *)(iVar2 + 0x7c) = (float)dVar24;
      *(undefined4 *)(iVar2 + 0x78) = 0;
    }
    local_1b0 = (longlong)DAT_8333a448;
    if (*(float *)(iVar2 + 0x7c) < (float)local_1b0) {
      if (dVar20 > dVar23) {
        *(float *)(iVar2 + 0x7c) = DAT_833c80f0 * DAT_8333a044 + *(float *)(iVar2 + 0x7c);
      }
LAB_82e5b208:
      puVar7[7] = (float)dVar24;
      puVar7[4] = (float)dVar24;
      puVar7[0x13] = 0;
      puVar7[0x12] = 0;
      puVar7[0x11] = 0xffffffff;
      puVar7[0x10] = 0xffffffff;
      puVar7[0xf] = 0xffffffff;
      puVar7[0xe] = 0;
      puVar7[0xd] = 0;
      puVar7[0xc] = 0;
      puVar7[0xb] = 0xffffffff;
      puVar7[10] = 0;
      puVar7[9] = 1;
      puVar7[8] = 8;
      puVar7[6] = 0;
      puVar7[5] = 0;
      puVar7[3] = 0xffffffff;
      puVar7[2] = 0;
      puVar7[1] = 2;
      *puVar7 = 0xffffffff;
      FUN_82efd200(puVar7);
      return;
    }
    bVar12 = true;
  }
  bVar4 = true;
LAB_82e5ae50:
  piVar1 = *(int **)(iVar2 + 4);
  bVar19 = true;
  if (((piVar1[0xf38] & 0xdU) != 0) && (((iVar14 == 4 || (iVar14 == 5)) || (iVar14 == 3)))) {
    bVar19 = false;
  }
  if ((((((*param_3 & 2) == 0) || (!bVar3)) || ((!bVar12 || ((!bVar4 || (!bVar18)))))) || (!bVar5))
     || ((!bVar19 || (uVar10 == 0)))) {
    uVar6 = func_0x82e4d6d0(auStack_100,piVar1,uVar13);
    FUN_82efcac0(&local_200,uVar6,0x50);
  }
  else {
    uVar6 = (**(code **)(*piVar1 + 0x17c))(piVar1);
    uVar6 = func_0x82e3c7c0(auStack_100,uVar6,uVar13);
    FUN_82efcac0(&local_200,uVar6,0x50);
    uStack_1dc = 1;
    local_1e0 = 10;
    cVar11 = func_0x82904660(&local_200);
    if (cVar11 != '\0') {
      func_0x82baa568(*(undefined4 *)(iVar2 + 4),10,0);
    }
  }
  local_1e0 = 8;
  uStack_1dc = 1;
  FUN_82efcac0(auStack_220,&local_1d0,0x20);
  uVar6 = func_0x82e47158(auStack_100,param_2,CONCAT44(local_200,uStack_1fc),
                          CONCAT44(local_1f8,uStack_1f4),CONCAT44(local_1f0,uStack_1ec),
                          CONCAT44(local_1e8,fStack_1e4),CONCAT44(local_1e0,uStack_1dc),
                          CONCAT44(local_1d8,uStack_1d4));
  FUN_82efcac0(&local_200,uVar6,0x50);
  local_1e8 = (**(code **)(**(int **)(iVar2 + 4) + 0x180))();
  uVar6 = (**(code **)(**(int **)(iVar2 + 4) + 0x1bc))(auStack_100,*(int **)(iVar2 + 4),&local_200);
  FUN_82efcac0(&local_200,uVar6,0x50);
  cVar11 = func_0x82b6f5d8(&local_200);
  if (cVar11 == '\0') {
    iVar9 = func_0x822c1278(*(undefined4 *)(iVar2 + 4),&local_200);
    if ((((iVar9 == 0) || (*(short *)(iVar9 + 2) != 3)) && (uVar15 != 0)) &&
       (iVar9 = *(int *)(*(int *)(iVar2 + 4) + 0x395c), 2 < iVar9)) {
      local_1d8 = 0;
      fStack_1e4 = *(float *)(&DAT_82157888 + iVar9 * 4) * 0.5;
    }
    dVar23 = (double)FUN_82efdc58(dVar21);
    dVar23 = (double)(float)dVar23;
    dVar21 = (double)FUN_82efdb78(dVar21);
    iVar9 = *(int *)(iVar2 + 4);
    *(float *)(iVar9 + 0x2c64) = (float)(dVar23 * dVar20);
    *(float *)(iVar9 + 0x2c6c) = (float)dVar22;
    *(float *)(iVar9 + 0x2c68) = (float)dVar24;
    *(float *)(iVar9 + 0x2c60) = (float)((double)(float)dVar21 * dVar20);
    *(int *)(*(int *)(iVar2 + 4) + 0x2c80) = iVar14;
    iVar9 = *(int *)(*(int *)(iVar2 + 4) + 0x6ee4);
    if (((*(int *)(iVar9 + 0x580) != 0) || (*(int *)(iVar9 + 0x57c) != 0)) &&
       ((iVar8 = func_0x82b6dfa8(iVar8), iVar8 == 0 || ((local_198 < 10 || (0xc < local_198)))))) {
      if (*(int *)(iVar9 + 0x588) != 0) {
        *(float *)(iVar9 + 0x1c8) = (float)dVar24;
        *(uint *)(iVar9 + 0x1e0) = *(uint *)(iVar9 + 0x1e0) | 2;
        local_1e0 = 0xffffffff;
        uStack_1dc = 1;
      }
      FUN_82efcac0(auStack_150,&local_1a0,0x50);
      if ((local_164 != -1) &&
         (FUN_82efcac0(auStack_150,(ulonglong)*(uint *)(*(int *)(iVar2 + 4) + 0x6ee4) + 0x3d0,0x50),
         local_114 = local_1a0, local_19c != 2)) {
        local_114 = 0xffffffff;
      }
      local_21c = 2;
      func_0x82ba20f0((double)*(float *)(*(int *)(*(int *)(iVar2 + 4) + 0x6ee4) + 0x30),dVar22,
                      dVar24,*(int *)(iVar2 + 4),auStack_150);
      func_0x82baa568(*(undefined4 *)(iVar2 + 4),8,0);
    }
    FUN_82efcac0(puVar7,&local_200,0x50);
    FUN_82efd200(puVar7);
  }
  else {
    *(float *)(iVar2 + 0x7c) = (float)dVar24;
    *(undefined4 *)(iVar2 + 0x78) = 0;
    FUN_82efcac0(puVar7,&local_200,0x50);
    FUN_82efd200(puVar7);
  }
  return;
}

