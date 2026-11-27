// rea decompile_all
// name: entry
// address: 0x82b65288
// body: available
// range: 0x82b65288-0x82b65d33 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b665e2492bc3102890e22d4231c89e4f4126628f7f3fbb8439a143fc73e1a9a4
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_caller_probe/seeds.tsv (sha256 b07477f9797e3211e489b578c8ac17c81cf23af459cc4be88b107afdafe39485: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,undefined8 param_2,ulonglong param_3,ulonglong param_4,
          undefined8 param_5,undefined8 param_6,int param_7,int param_8)

{
  bool bVar1;
  int *piVar6;
  undefined8 uVar2;
  int iVar7;
  undefined4 *puVar8;
  ulonglong uVar3;
  undefined8 uVar4;
  ulonglong uVar5;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  longlong lVar13;
  int iVar14;
  int *piVar15;
  longlong lVar16;
  double extraout_f1;
  double dVar17;
  undefined1 in_vs32 [16];
  undefined1 in_vs37 [16];
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  int iStack_80;
  undefined *puStack_7c;
  char *pcStack_78;
  undefined4 uStack_74;
  
  piVar6 = (int *)FUN_82efc8e8();
  dVar17 = extraout_f1;
  if ((int)param_5 == -1) {
    param_5 = func_0x82ed9998(piVar6[0x199]);
  }
  uVar2 = func_0x8279c6c8();
  func_0x8279d358(param_5);
  if ((param_4 & 0xffffffff) != 0) {
    dVar17 = (double)*(float *)((int)param_4 + 0x188);
  }
  iVar7 = func_0x8279c6c8();
  piVar6[0x344] = iVar7;
  piVar6[0x1a1] = param_7;
  iVar9 = (int)param_2;
  piVar6[0x1a3] = iVar9;
  func_0x82b603b0(piVar6);
  iVar7 = *(int *)(iVar9 + 0x1c);
  if ((((((iVar7 < 1) || (0x1f2 < iVar7)) && ((iVar7 < 0x578 || (0x5da < iVar7)))) &&
       (((iVar7 < 0x4b0 || (0x4d7 < iVar7)) && ((iVar7 < 700 || (0x3a1 < iVar7)))))) &&
      ((((iVar7 < 0x2d7 || (0x38d < iVar7)) && ((iVar7 < 0x3de || (0x3df < iVar7)))) &&
       (((iVar7 < 0x5d8 || (0x5d9 < iVar7)) && ((iVar7 < 0x56e || (0x56f < iVar7)))))))) &&
     ((iVar7 < 0x514 || (0x563 < iVar7)))) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
    func_0x82bce668(piVar6[0x1a3]);
  }
  func_0x82c32350(dVar17,piVar6,param_2);
  if (*(int *)(piVar6[0x1a3] + 0x8c0) != 0) {
    func_0x8310d328(*(int *)(piVar6[0x1a3] + 0x8c0),piVar6);
  }
  lVar13 = 1;
  iVar7 = 0x8c4;
  do {
    iVar14 = (int)lVar13;
    if ((((-1 < iVar14) && (iVar14 < 0x14)) && (*(int *)(piVar6[0x1a3] + iVar7) != 0)) &&
       ((lVar13 - 1U & 0xffffffff) < 5)) {
      if (iVar14 == 1) {
        iVar14 = piVar6[0x1a5];
      }
      else if (lVar13 == 2) {
        iVar14 = piVar6[0x1a6];
      }
      else if (lVar13 == 3) {
        iVar14 = piVar6[0x1a7];
      }
      else if (lVar13 == 4) {
        iVar14 = piVar6[0x1a8];
      }
      else {
        iVar14 = piVar6[0x1a9];
      }
      func_0x8310d328(*(int *)(piVar6[0x1a3] + iVar7),iVar14);
    }
    iVar7 = iVar7 + 4;
    lVar13 = lVar13 + 1;
  } while (iVar7 < 0x8d8);
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    puVar8 = (undefined4 *)func_0x8279dd90(7,1);
  }
  else {
    puVar8 = (undefined4 *)func_0x8279cf88(0x68);
  }
  if (puVar8 == (undefined4 *)0x0) {
    puVar8 = (undefined4 *)0x0;
  }
  else {
    func_0x82be7e28();
    puVar8[0x19] = piVar6;
    puVar8[0x18] = 0xffffffff;
    *puVar8 = &UNK_82134afc;
  }
  piVar6[0x1a4] = (int)puVar8;
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    uVar3 = func_0x8279dd90(0x1b,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x1a4);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    uVar4 = 0;
  }
  else {
    uVar4 = func_0x82b5dd98(uVar3,piVar6);
  }
  piVar6[0x1e3] = (int)uVar4;
  func_0x82b5e010(uVar4,0);
  iVar7 = func_0x82d50cd0(piVar6);
  piVar6[0x3b2] = iVar7;
  if ((int)param_5 == -1) {
    param_5 = func_0x82ed9998(piVar6[0x199]);
  }
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    uVar3 = func_0x8279dd90(2,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x14);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar7 = 0;
  }
  else {
    iVar7 = func_0x82c7ee90(uVar3,piVar6);
  }
  piVar6[0x3b0] = iVar7;
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    uVar3 = func_0x8279dd90(8,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x74);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar7 = 0;
  }
  else {
    iVar7 = func_0x82c7e3f8(uVar3,piVar6);
  }
  piVar6[0x3b3] = iVar7;
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    uVar3 = func_0x8279dd90(2,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x20);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar7 = 0;
  }
  else {
    iVar7 = func_0x82c7e7b8(uVar3,piVar6,piVar6[0x1a8]);
  }
  piVar6[0x3b4] = iVar7;
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    uVar3 = func_0x8279dd90(0x31,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x310);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar7 = 0;
  }
  else {
    iVar7 = func_0x82c33860(uVar3,piVar6);
  }
  piVar6[0x3b5] = iVar7;
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    uVar3 = func_0x8279dd90(7,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x70);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar7 = 0;
  }
  else {
    iVar7 = func_0x82c32e50(uVar3,piVar6);
  }
  piVar6[0x3b6] = iVar7;
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    uVar3 = func_0x8279dd90(5,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x4c);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    iVar7 = 0;
  }
  else {
    iVar7 = func_0x82c7f228(uVar3,piVar6);
  }
  piVar6[0x3b7] = iVar7;
  if (param_8 == 0) {
    iVar7 = func_0x8279d3b0();
    if (iVar7 == 0) {
      uVar3 = func_0x8279dd90(0x15,1);
    }
    else {
      uVar3 = func_0x8279cf88(0x148);
    }
    if ((uVar3 & 0xffffffff) == 0) goto LAB_82b656f4;
    iVar7 = func_0x82c16ce0(uVar3,piVar6,param_5);
  }
  else {
LAB_82b656f4:
    iVar7 = 0;
  }
  piVar6[0x3b1] = iVar7;
  func_0x82c7ee28(0,piVar6[0x3b0]);
  if ((piVar6[0x3b1] != 0) && (bVar1)) {
    func_0x82c16ff8(piVar6[0x3b1],piVar6[0x1e6],*(undefined4 *)(iVar9 + 0x1c));
    func_0x82c172f8(piVar6[0x3b1]);
  }
  uVar3 = (**(code **)(**(int **)(iVar9 + 0x978) + 0x4c))();
  if ((uVar3 & 0xffffffff) != 0) {
    uStack_74 = 0;
    puStack_7c = &UNK_82134cac;
    pcStack_78 = "g_fSpecLev";
    iVar7 = func_0x8279d3b0();
    if (iVar7 == 0) {
      uVar5 = func_0x8279dd90(2,1);
    }
    else {
      uVar5 = func_0x8279cf88(0x14);
    }
    if ((uVar5 & 0xffffffff) == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = func_0x82d464e8(uVar5,uVar3,0xffffffff820ea854,&iStack_80,0xffffffffffffffff,
                              0xffffffffffffffff,1);
    }
    piVar6[0xb6f] = (int)uVar4;
    dVar17 = (double)func_0x82d45778(uVar4,2,0xfffffffffffe7960);
    piVar6[0xb70] = (int)(float)dVar17;
    piVar6[0x197] = (int)(float)dVar17;
  }
  lVar16 = -1;
  lVar13 = ((ulonglong)(uint)piVar6[0x2f] & 0xfffffff) << 4;
  if (0xfffffff < (uint)piVar6[0x2f]) {
    lVar13 = -1;
  }
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    iVar7 = func_0x8279dd90((lVar13 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar7 = func_0x8279cf88(lVar13);
  }
  piVar6[0x310] = iVar7;
  lVar13 = ((ulonglong)(uint)piVar6[0x2f] & 0x3fffffff) << 2;
  if (0x3fffffff < (uint)piVar6[0x2f]) {
    lVar13 = -1;
  }
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    iVar7 = func_0x8279dd90((lVar13 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar7 = func_0x8279cf88(lVar13);
  }
  piVar6[0x30f] = iVar7;
  lVar13 = ((ulonglong)(uint)piVar6[0x2f] & 0x3fffffff) << 2;
  if (0x3fffffff < (uint)piVar6[0x2f]) {
    lVar13 = -1;
  }
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    iVar7 = func_0x8279dd90((lVar13 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar7 = func_0x8279cf88(lVar13);
  }
  piVar6[0x311] = iVar7;
  lVar13 = ((ulonglong)(uint)piVar6[0x2f] & 0xfffffff) << 4;
  if (0xfffffff < (uint)piVar6[0x2f]) {
    lVar13 = -1;
  }
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    iVar7 = func_0x8279dd90((lVar13 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar7 = func_0x8279cf88(lVar13);
  }
  piVar6[0x312] = iVar7;
  if ((uint)piVar6[0x2f] < 0x4000000) {
    lVar16 = ((ulonglong)(uint)piVar6[0x2f] & 0x3ffffff) << 6;
  }
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    iVar7 = func_0x8279dd90((lVar16 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar7 = func_0x8279cf88(lVar16);
  }
  piVar6[0x340] = iVar7;
  piVar15 = piVar6 + 0x333;
  lVar13 = 5;
  do {
    iVar7 = func_0x8279d3b0();
    if (iVar7 == 0) {
      iVar7 = func_0x8279dd90(3,1);
    }
    else {
      iVar7 = func_0x8279cf88(0x24);
    }
    if (iVar7 == 0) {
      iVar7 = 0;
    }
    else {
      iVar7 = func_0x82d47e48();
    }
    lVar13 = lVar13 + -1;
    piVar15 = piVar15 + 1;
    *piVar15 = iVar7;
  } while (lVar13 != 0);
  iVar7 = 0;
  if (0 < piVar6[0x2f]) {
    iVar12 = 0;
    iVar14 = 0;
    iVar10 = 0;
    do {
      iVar7 = iVar7 + 1;
      *(undefined4 *)(piVar6[0x310] + iVar12) = 0x3f800000;
      *(undefined4 *)(piVar6[0x310] + iVar12 + 4) = 0x3f800000;
      *(undefined4 *)(piVar6[0x310] + iVar12 + 8) = 0x3f800000;
      *(undefined4 *)(iVar10 + piVar6[0x30f]) = 0;
      *(undefined4 *)(iVar10 + piVar6[0x311]) = *(undefined4 *)(piVar6[0x2e] + iVar14 + 0x34);
      iVar11 = piVar6[0x2e] + iVar14;
      iVar10 = iVar10 + 4;
      iVar14 = iVar14 + 0x50;
      uStack_74 = *(undefined4 *)(iVar11 + 0x1c);
      iStack_80 = *(int *)(iVar11 + 0x10);
      puStack_7c = *(undefined **)(iVar11 + 0x14);
      pcStack_78 = *(char **)(iVar11 + 0x18);
      altv207_13(in_vs32,in_vs37);
      puVar8 = (undefined4 *)(iVar12 + piVar6[0x312] & 0xfffffff0);
      *puVar8 = in_register_000103f0;
      puVar8[1] = in_register_000103f4;
      puVar8[2] = in_register_000103f8;
      puVar8[3] = in_vr63;
      iVar12 = iVar12 + 0x10;
    } while (iVar7 < piVar6[0x2f]);
  }
  func_0x82b61250(piVar6);
  if ((param_3 & 0xffffffff) != 0) {
    iVar7 = func_0x8279d3b0();
    if (iVar7 == 0) {
      uVar3 = func_0x8279dd90(0x15,1);
    }
    else {
      uVar3 = func_0x8279cf88(0x150);
    }
    if ((uVar3 & 0xffffffff) == 0) {
      iVar7 = 0;
    }
    else {
      iVar7 = func_0x82b5a240(uVar3,piVar6,param_3);
    }
    piVar6[0x2ec] = iVar7;
  }
  (**(code **)(*piVar6 + 0x168))(piVar6);
  if ((param_4 & 0xffffffff) == 0) {
    func_0x82ed1858(piVar6[0x19b] / 100,piVar6 + 0x345);
  }
  else {
    FUN_82efcac0(piVar6 + 0x345,param_4,0x18c);
  }
  if (cRam83574906 == '\x02') {
    func_0x82ee7020(piVar6 + 0x36c);
    func_0x82ee70e0(piVar6 + 0x36d);
  }
  (**(code **)(*piVar6 + 0xb0))(piVar6);
  func_0x82c71778(piVar6[0x3bb]);
  func_0x82b62228(piVar6);
  if ((piVar6[0x199] == 0) || (piVar6[0x199] == 1)) {
    pcStack_78 = *(char **)(iVar9 + 0x974);
    iVar7 = piVar6[0x19b] / 100;
    puStack_7c = (undefined *)0x0;
    uStack_74 = 0;
    if (((iVar7 < 0x4b0) || (0x4d7 < iVar7)) && ((iVar7 < 0x56e || (0x56f < iVar7)))) {
      puStack_7c = (undefined *)((uint)piVar6[0x375] >> 0xe & 0xf);
      piVar6[0x3af] = (uint)piVar6[0x375] >> 0x12 & 0xf;
    }
    else {
      piVar6[0x3af] = 0;
    }
    iVar7 = piVar6[0x1de];
    piVar6[0x1df] = iStack_80;
    piVar6[0x1e0] = (int)puStack_7c;
    piVar6[0x1e1] = (int)pcStack_78;
    piVar6[0x1e2] = 0;
    if (iVar7 != 0) {
      *(int *)(iVar7 + 4) = iStack_80;
      *(undefined **)(iVar7 + 8) = puStack_7c;
      *(char **)(iVar7 + 0xc) = pcStack_78;
      *(undefined4 *)(iVar7 + 0x10) = 0;
    }
  }
  func_0x82b63bf0(piVar6);
  func_0x82b62140(piVar6);
  func_0x82b64b90(piVar6);
  func_0x82b5d370(piVar6);
  iVar7 = piVar6[0x19b] / 100;
  if (((((((0x4af < iVar7) && (iVar7 < 0x4d8)) || ((0x56d < iVar7 && (iVar7 < 0x570)))) ||
        ((699 < iVar7 && (iVar7 < 0x3a2)))) || ((0x2d6 < iVar7 && (iVar7 < 0x38e)))) ||
      (((0x3dd < iVar7 && (iVar7 < 0x3e0)) || ((0x5d7 < iVar7 && (iVar7 < 0x5da)))))) &&
     ((iVar7 = func_0x82bcdec8(param_2), iVar7 != 0 && (iVar7 = *(int *)(iVar7 + 0xe8), iVar7 != 0))
     )) {
    iVar9 = func_0x827eab00(*(undefined2 *)(iVar7 + 0x38));
    if (iVar9 == 0) {
      iVar9 = func_0x827eab08(*(undefined2 *)(iVar7 + 0x38));
      if (iVar9 == 0) {
        iVar9 = func_0x827eab10(*(undefined2 *)(iVar7 + 0x38));
        if (iVar9 == 0) {
          iVar7 = func_0x827eab18(*(undefined2 *)(iVar7 + 0x38));
          if (iVar7 == 0) goto LAB_82b65d00;
          iVar7 = 2;
        }
        else {
          iVar7 = 3;
        }
        piVar6[0x1d7] = iVar7;
      }
      else {
        piVar6[0x1d7] = 0;
      }
    }
    else {
      piVar6[0x1d7] = 1;
    }
  }
LAB_82b65d00:
  if ((*(int *)(piVar6[0x1a3] + 0x1c) == 0x3e0) || (*(int *)(piVar6[0x1a3] + 0x1c) == 0x3e1)) {
    piVar6[0x1e9] = 0;
  }
  piVar6[0x198] = 1;
  func_0x8279d358(uVar2);
  return;
}

