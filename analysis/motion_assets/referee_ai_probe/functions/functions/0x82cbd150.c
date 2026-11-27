// rea decompile_all
// name: FUN_82cbd150
// address: 0x82cbd150
// body: available
// range: 0x82cbd150-0x82cbd673 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cbd150(void)

{
  float fVar1;
  short sVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined8 *puVar7;
  int iVar8;
  undefined4 uVar9;
  int *piVar10;
  float *pfVar11;
  double dVar12;
  undefined1 auStack_70 [16];
  undefined1 auStack_60 [16];
  undefined1 auStack_50 [16];
  undefined1 auStack_40 [64];
  
  iVar4 = FUN_82efc908();
  if (*(int *)(iVar4 + 0x76e0) != 0) {
    return;
  }
  iVar5 = *(int *)(iVar4 + 0x74e0);
  if (5 < iVar5 - 2U) {
    return;
  }
  if ((iVar5 != 3) && (iVar5 != 4)) {
    if ((iVar5 != 5) && (iVar5 == 6)) {
      *(undefined4 *)(iVar4 + 0x76e0) = 0xe;
      return;
    }
    uVar9 = *(undefined4 *)(DAT_83574a08 + 0x17c);
    iVar5 = func_0x822c2840(uVar9);
    uVar3 = *(undefined4 *)(DAT_83574a08 + 0x180);
    iVar6 = func_0x822c2840(uVar3);
    if (((iVar5 == 0) ||
        ((((sVar2 = *(short *)(iVar5 + 4), sVar2 != 0xd && (sVar2 != 4)) && (sVar2 != 0x195)) &&
         (sVar2 != 0xe)))) &&
       ((iVar6 == 0 ||
        (((sVar2 = *(short *)(iVar6 + 4), sVar2 != 0xd && (sVar2 != 4)) &&
         ((sVar2 != 0x195 && (sVar2 != 0xe)))))))) {
      if (iVar5 != 0) {
        sVar2 = *(short *)(iVar5 + 2);
        if ((sVar2 == 8) || (sVar2 == 9)) {
          uVar9 = 6;
          pfVar11 = &DAT_8333abac;
          goto LAB_82cbd2cc;
        }
        if (sVar2 == 0xe) {
          iVar5 = func_0x82cb6c28(uVar9,uVar3);
          if (iVar5 == 0) {
            uVar9 = 9;
            pfVar11 = &DAT_8333abb8;
            goto LAB_82cbd2cc;
          }
          uVar9 = 10;
          goto LAB_82cbd2c8;
        }
        if ((sVar2 == 6) || (sVar2 == 7)) {
          uVar9 = 4;
          pfVar11 = &DAT_8333aba0;
          goto LAB_82cbd2cc;
        }
      }
      uVar9 = 1;
    }
    else {
      uVar9 = 0xd;
    }
LAB_82cbd2c8:
    pfVar11 = &DAT_8333ab94;
LAB_82cbd2cc:
    *(undefined4 *)(iVar4 + 0x76e0) = uVar9;
    puVar7 = (undefined8 *)FUN_82cba9b0((double)*pfVar11,auStack_70,iVar4,0);
    *(undefined8 *)(iVar4 + 0x76f0) = *puVar7;
    *(undefined8 *)(iVar4 + 0x76f8) = puVar7[1];
    *(float *)(iVar4 + 0x7700) = pfVar11[1];
    fVar1 = pfVar11[2];
    *(undefined4 *)(iVar4 + 0x7664) = 0;
    *(undefined4 *)(iVar4 + 0x7668) = 0;
    *(float *)(iVar4 + 0x7704) = fVar1;
    *(undefined4 *)(iVar4 + 0x7660) = 0;
    return;
  }
  iVar5 = (iVar5 + -3) - (iVar5 + -4 + (uint)(iVar5 + -3 == 0));
  dVar12 = 0.0;
  *(int *)(iVar4 + 0x76c8) = iVar5;
  *(undefined4 *)(iVar4 + 0x7700) = 0;
  *(undefined4 *)(iVar4 + 0x7704) = 0;
  if ((iVar5 < 0) || (9 < iVar5)) {
    piVar10 = (int *)0x0;
  }
  else {
    piVar10 = *(int **)((iVar5 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar5 = (**(code **)(*piVar10 + 0xbc))(piVar10);
  if ((iVar5 < 0) || (9 < iVar5)) {
    iVar5 = 0;
  }
  else {
    iVar5 = *(int *)((iVar5 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar8 = func_0x822c2840(piVar10);
  iVar6 = *(int *)(iVar4 + 0x76cc);
  if (*(int *)(iVar5 + 0xefc) != 0) {
    iVar6 = 3;
  }
  if (iVar8 == 0) {
LAB_82cbd408:
    iVar5 = func_0x82b95fa0(iVar8);
    if (iVar5 != 0) {
LAB_82cbd548:
      puVar7 = (undefined8 *)FUN_82cba9b0((double)DAT_8333abb8,auStack_60,iVar4,6);
      *(undefined8 *)(iVar4 + 0x76f0) = *puVar7;
      *(undefined8 *)(iVar4 + 0x76f8) = puVar7[1];
      if (*(int *)(*(int *)(iVar4 + 0x7518) + 0x6c38) != 0) {
        uVar9 = FUN_82cb64d0(iVar4,*(int *)(*(int *)(iVar4 + 0x7518) + 0x6c60) == -1,iVar4 + 0x76f0,
                             iVar4 + 0x7708);
        *(undefined4 *)(iVar4 + 0x770c) = uVar9;
      }
      uVar9 = func_0x82cb61e0(iVar6,piVar10,*(undefined4 *)(iVar4 + 0x770c));
      *(undefined4 *)(iVar4 + 0x76e0) = uVar9;
      goto LAB_82cbd4a8;
    }
    if ((iVar8 != 0) && ((*(short *)(iVar8 + 2) == 6 || (*(short *)(iVar8 + 2) == 7)))) {
      uVar9 = 5;
      fVar1 = DAT_8333aba0;
      goto LAB_82cbd448;
    }
    *(uint *)(iVar4 + 0x76e0) = ((uint)LZCOUNT(iVar6 + -4) >> 5) + 2;
    fVar1 = DAT_8333ab94;
  }
  else {
    sVar2 = *(short *)(iVar8 + 2);
    if (((sVar2 != 8) && (sVar2 != 9)) && (*(short *)(iVar8 + 4) != 0xd)) {
      if (sVar2 != 0xe) goto LAB_82cbd408;
      goto LAB_82cbd548;
    }
    if ((iVar6 != 3) || (piVar10[0xc11] != 0x1a)) {
      puVar7 = (undefined8 *)FUN_82cba9b0((double)DAT_8333abac,auStack_50,iVar4,6);
      *(undefined8 *)(iVar4 + 0x76f0) = *puVar7;
      *(undefined8 *)(iVar4 + 0x76f8) = puVar7[1];
      if (*(int *)(*(int *)(iVar4 + 0x7518) + 0x6c38) != 0) {
        uVar9 = FUN_82cb64d0(iVar4,*(int *)(*(int *)(iVar4 + 0x7518) + 0x6c60) == -1,iVar4 + 0x76f0,
                             iVar4 + 0x7708);
        *(undefined4 *)(iVar4 + 0x770c) = uVar9;
      }
      uVar9 = func_0x82cb6010(iVar6,piVar10,*(undefined4 *)(iVar4 + 0x770c));
      *(undefined4 *)(iVar4 + 0x76e0) = uVar9;
      goto LAB_82cbd4a8;
    }
    uVar9 = 2;
    fVar1 = DAT_8333ab94;
LAB_82cbd448:
    *(undefined4 *)(iVar4 + 0x76e0) = uVar9;
  }
  if (dVar12 <= (double)fVar1) {
    puVar7 = (undefined8 *)FUN_82cba9b0(auStack_40,iVar4,6);
    *(undefined8 *)(iVar4 + 0x76f0) = *puVar7;
    *(undefined8 *)(iVar4 + 0x76f8) = puVar7[1];
    if (*(int *)(*(int *)(iVar4 + 0x7518) + 0x6c38) != 0) {
      uVar9 = FUN_82cb64d0(iVar4,*(int *)(*(int *)(iVar4 + 0x7518) + 0x6c60) == -1,iVar4 + 0x76f0,
                           iVar4 + 0x7708);
      *(undefined4 *)(iVar4 + 0x770c) = uVar9;
    }
  }
LAB_82cbd4a8:
  iVar5 = func_0x822c2840(iVar4);
  if (iVar5 == 0) {
    return;
  }
  if (*(short *)(iVar5 + 10) == 3) {
    return;
  }
  if (*(short *)(iVar5 + 10) == 4) {
    return;
  }
  if ((*(short *)(iVar5 + 8) != 0x1b) && (*(short *)(iVar5 + 8) != 0x1a)) {
    return;
  }
  iVar5 = FUN_82cbb230(dVar12,0x405e000000000000,iVar4);
  if (iVar5 == 0) {
    return;
  }
  *(undefined4 *)(iVar4 + 0x76c4) = 1;
  return;
}

