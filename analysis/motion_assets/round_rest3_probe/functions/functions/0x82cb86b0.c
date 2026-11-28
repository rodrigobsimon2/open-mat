// rea decompile_all
// name: FUN_82cb86b0
// address: 0x82cb86b0
// body: available
// range: 0x82cb86b0-0x82cb8a1b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82cb86b0(void)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  float *pfVar4;
  undefined4 *puVar5;
  bool bVar6;
  int in_r0;
  ulonglong uVar7;
  longlong lVar8;
  int iVar10;
  longlong lVar9;
  longlong lVar11;
  longlong lVar12;
  longlong lVar13;
  ulonglong uVar14;
  longlong lVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs60 [16];
  undefined1 auVar20 [16];
  undefined4 in_register_000102d0;
  undefined4 in_register_000102d4;
  undefined4 in_register_000102d8;
  undefined4 in_vr45;
  float in_register_000102f0;
  float in_register_000102f4;
  float in_register_000102f8;
  float in_vr47;
  float in_register_00010300;
  float in_register_00010304;
  float in_register_00010308;
  float in_vr48;
  undefined4 in_register_00010310;
  undefined4 in_register_00010314;
  undefined4 in_register_00010318;
  undefined4 in_vr49;
  float in_register_00010330;
  float in_register_00010334;
  float in_register_00010338;
  float in_vr51;
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  undefined4 in_register_00010350;
  undefined4 in_register_00010354;
  undefined4 in_register_00010358;
  undefined4 in_vr53;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  float in_vr56;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  longlong lStack_d0;
  longlong lStack_c8;
  longlong lStack_c0;
  longlong lStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  uint uStack_a0;
  int iStack_9c;
  
  uVar7 = ZEXT48(&stack0x00000000);
  lVar8 = FUN_82efc8fc();
  iVar3 = (int)lVar8;
  FUN_82efcac0(uVar7 - 0xa0,(ulonglong)*(uint *)(iVar3 + 0x6ee4) + 0x330,0x50);
  bVar6 = false;
  uVar14 = (ulonglong)uStack_a0;
  if (iStack_9c != 2) {
    uVar14 = 0xffffffffffffffff;
  }
  uVar14 = uVar14 - 0x7a228;
  if (((uVar14 == 0) || ((uVar14 & 0xffffffff) == 2)) || ((uVar14 & 0xffffffff) == 0xd)) {
    bVar6 = true;
  }
  iVar10 = func_0x822c2840(lVar8);
  if (((iVar10 == 0) || ((*(short *)(iVar10 + 2) != 2 && (*(short *)(iVar10 + 2) != 3)))) &&
     (!bVar6)) {
    *(undefined4 *)(iVar3 + 0x686c) = 0;
    return;
  }
  iVar10 = *(int *)(iVar3 + 0x7730);
  *(undefined4 *)(iVar3 + 0x686c) = 3;
  piVar1 = *(int **)(iVar3 + 0x751c);
  piVar2 = *(int **)(iVar3 + 0x7518);
  lStack_c8 = *(longlong *)(piVar1 + 0x16);
  lStack_b8 = *(longlong *)(piVar2 + 0x16);
  auVar20 = altv300_21(in_vs32,in_vs37);
  auVar20 = altv207_13(in_vs32,auVar20);
  altv207_13(in_vs32,in_vs35);
  pfVar4 = (float *)((int)&lStack_c0 + in_r0 & 0xfffffff0);
  *pfVar4 = in_register_000103f0 + in_register_000103d0;
  pfVar4[1] = in_register_000103f4 + in_register_000103d4;
  pfVar4[2] = in_register_000103f8 + in_register_000103d8;
  pfVar4[3] = in_vr63 + in_vr61;
  altv207_13(in_vs32,in_vs60);
  pfVar4 = (float *)((int)&lStack_c0 + in_r0 & 0xfffffff0);
  *pfVar4 = in_register_000103a0 * in_register_000103e0;
  pfVar4[1] = in_register_000103a4 * in_register_000103e0;
  pfVar4[2] = in_register_000103a8 * in_register_000103e0;
  pfVar4[3] = in_vr58 * in_register_000103e0;
  if (iVar10 == 0) {
    if (*(int *)(iVar3 + 0x74d4) == 1) {
      if (piVar2[0x1b18] == -1) {
        piVar2 = piVar1;
      }
      lVar9 = (**(code **)(*piVar2 + 8))(piVar2,piVar2[0x169],0xffffffff82001304);
      lVar15 = *(longlong *)(iVar3 + 0x50);
      lVar8 = *(longlong *)(iVar3 + 0x58);
      lVar11 = uVar7 - 0xd0;
      uStack_b0 = *(undefined8 *)((int)lVar9 + 0x30);
      uStack_a8 = *(undefined8 *)((int)lVar9 + 0x38);
      lVar13 = uVar7 - 0xc0;
      lVar12 = uVar7 - 0xc0;
      lVar9 = lVar9 + 0x30;
      altv207_13(in_vs32,in_vs37);
      altv207_13(in_vs32,in_vs41);
      pfVar4 = (float *)((int)&lStack_c0 + in_r0 & 0xfffffff0);
      *pfVar4 = in_register_00010340 - in_register_00010330;
      pfVar4[1] = in_register_00010344 - in_register_00010334;
      pfVar4[2] = in_register_00010348 - in_register_00010338;
      pfVar4[3] = in_vr52 - in_vr51;
      altv207_13(in_vs32,in_vs40);
      puVar5 = (undefined4 *)((int)&lStack_d0 + in_r0 & 0xfffffff0);
      *puVar5 = in_register_00010310;
      puVar5[1] = in_register_00010314;
      puVar5[2] = in_register_00010318;
      puVar5[3] = in_vr49;
      *(longlong *)lVar12 = lVar15;
      lStack_d0 = lVar15;
      lStack_b8 = lVar8;
      goto LAB_82cb8968;
    }
    lVar15 = *(longlong *)(iVar3 + 0x58);
    lVar13 = *(longlong *)(iVar3 + 0x50);
    lVar12 = uVar7 - 0xc0;
    altv207_13(in_vs32,in_vs40);
    altv207_13(in_vs32,in_vs38);
    pfVar4 = (float *)((int)&lStack_c0 + in_r0 & 0xfffffff0);
    *pfVar4 = in_register_00010300 - in_register_000102f0;
    pfVar4[1] = in_register_00010304 - in_register_000102f4;
    pfVar4[2] = in_register_00010308 - in_register_000102f8;
    pfVar4[3] = in_vr48 - in_vr47;
    altv207_13(in_vs32,in_vs36);
    puVar5 = (undefined4 *)((int)&lStack_d0 + in_r0 & 0xfffffff0);
    *puVar5 = in_register_000102d0;
    puVar5[1] = in_register_000102d4;
    puVar5[2] = in_register_000102d8;
    puVar5[3] = in_vr45;
    lStack_c0 = lVar13;
    lStack_b8 = lVar15;
  }
  else {
    lVar15 = *(longlong *)(iVar3 + 0x50);
    lVar13 = *(longlong *)(iVar3 + 0x58);
    lVar12 = 0x7740;
    altv207_13(in_vs32,in_vs41);
    altv207_13(auVar20,in_vs38);
    pfVar4 = (float *)((int)&lStack_c0 + in_r0 & 0xfffffff0);
    *pfVar4 = in_register_00010370 - in_register_00010380;
    pfVar4[1] = in_register_00010374 - in_register_00010384;
    pfVar4[2] = in_register_00010378 - in_register_00010388;
    pfVar4[3] = in_vr55 - in_vr56;
    altv207_13(in_vs32,in_vs36);
    puVar5 = (undefined4 *)((int)&lStack_d0 + in_r0 & 0xfffffff0);
    *puVar5 = in_register_00010350;
    puVar5[1] = in_register_00010354;
    puVar5[2] = in_register_00010358;
    puVar5[3] = in_vr53;
    lStack_c0 = lVar15;
    lStack_b8 = lVar13;
  }
  lVar11 = uVar7 - 0xc0;
  lVar9 = uVar7 - 0xd0;
  lVar8 = lVar8 + 0x50;
  lStack_d0 = lStack_c0;
LAB_82cb8968:
  lStack_c8 = lStack_b8;
  dVar16 = (double)FUN_82efda48((double)lStack_c0._0_4_,-(double)lStack_b8._0_4_,lVar9,lVar11,lVar11
                                ,lVar12,uVar7 - 0xd0,lVar13,lVar15,lVar8);
  dVar19 = 3.1415927410125732;
  dVar17 = (double)func_0x827a47f8((double)((float)dVar16 + 3.1415927));
  dVar18 = (double)*(float *)(iVar3 + 0x3dbc);
  dVar16 = (double)(float)(dVar18 - dVar17);
  if (dVar16 < 0.0) {
    dVar16 = -dVar16;
  }
  if (dVar19 < dVar16) {
    if (dVar17 <= dVar18) {
      dVar17 = (double)(float)(dVar17 + 6.2831854820251465);
    }
    else {
      dVar18 = (double)(float)(dVar18 + 6.2831854820251465);
    }
  }
  dVar16 = (double)fRam83335e64;
  if (-dVar16 <= (double)(float)(dVar18 - dVar17)) {
    if (dVar16 < (double)(float)(dVar18 - dVar17)) {
      dVar17 = (double)(float)(dVar18 - dVar16);
    }
    dVar16 = (double)func_0x827a47f8(dVar17);
    *(float *)(iVar3 + 0x3dbc) = (float)dVar16;
  }
  else {
    dVar16 = (double)func_0x827a47f8((double)(float)(dVar16 + dVar18));
    *(float *)(iVar3 + 0x3dbc) = (float)dVar16;
  }
  return;
}

