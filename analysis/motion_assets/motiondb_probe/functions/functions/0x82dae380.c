// rea decompile_all
// name: FUN_82dae380
// address: 0x82dae380
// body: available
// range: 0x82dae380-0x82dae43f inclusive
// range: 0x82dae6a0-0x82dafb4b inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c01ff6c2f3c1dd81dbd71c743edda4fb2f8b9ac5179bb0c4bc955e4e440a8ed
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motiondb_probe/seeds.tsv (sha256 161fb56e5fec87923707d187b50c28ab72b710e08fd8e14d240364e6bbed9a96: 31 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 30 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82dae380(undefined8 param_1,ulonglong param_2,ulonglong param_3,int param_4)

{
  float fVar1;
  ulonglong uVar2;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined2 uVar11;
  undefined8 uVar3;
  undefined4 *puVar7;
  int *piVar8;
  undefined1 *puVar9;
  int iVar10;
  byte bVar13;
  undefined8 uVar12;
  int *piVar14;
  undefined1 *puVar15;
  ulonglong uVar16;
  longlong lVar17;
  undefined4 uVar18;
  uint uVar19;
  longlong lVar20;
  undefined2 uVar21;
  uint uVar22;
  short sVar23;
  ulonglong uVar24;
  double dVar25;
  double dVar26;
  undefined1 uStack_6f1;
  undefined1 local_6f0 [16];
  int *local_6e0;
  int local_6dc;
  undefined4 local_6d8;
  undefined1 local_6d0 [16];
  undefined4 local_6c0;
  undefined4 local_6bc;
  undefined4 local_6b8;
  undefined4 local_6b4;
  undefined4 local_6b0;
  undefined4 local_6ac;
  undefined4 local_6a8;
  undefined4 local_6a4;
  undefined4 local_6a0;
  undefined4 local_69c;
  undefined4 local_698;
  undefined4 local_694;
  undefined4 local_690;
  undefined4 local_68c;
  undefined4 local_688;
  undefined4 local_684;
  undefined4 local_680;
  undefined4 local_67c;
  undefined4 local_678;
  undefined4 local_674;
  undefined4 local_670;
  undefined4 local_66c;
  undefined4 local_668;
  undefined4 local_664;
  undefined4 local_660;
  undefined4 local_65c;
  undefined4 local_658;
  undefined4 local_654;
  undefined4 local_650;
  undefined4 local_64c;
  undefined4 local_648;
  undefined4 local_644;
  undefined4 local_640;
  undefined4 local_63c;
  undefined4 local_638;
  undefined4 local_634;
  undefined4 local_630;
  undefined4 local_62c;
  undefined4 local_628;
  undefined4 local_624;
  undefined4 local_620;
  undefined4 local_61c;
  undefined4 local_618;
  undefined4 local_614;
  undefined4 local_610;
  undefined4 local_60c;
  undefined4 local_608;
  undefined4 local_604;
  undefined4 local_600;
  undefined4 local_5fc;
  undefined4 local_5f8;
  undefined4 local_5f4;
  undefined4 local_5f0;
  undefined4 local_5ec;
  undefined4 local_5e8;
  undefined4 local_5e4;
  undefined4 local_5e0;
  undefined4 local_5dc;
  undefined4 local_5d8;
  undefined4 local_5d4;
  undefined4 local_5d0;
  undefined4 local_5cc;
  undefined4 local_5c8;
  undefined4 local_5c4;
  undefined4 local_5c0;
  undefined4 local_5bc;
  undefined4 local_5b8;
  undefined4 local_5b4;
  undefined4 local_5b0;
  undefined4 local_5ac;
  undefined4 local_5a8;
  undefined4 local_5a4;
  undefined4 local_5a0;
  undefined4 local_59c;
  undefined4 local_598;
  undefined4 local_594;
  undefined4 local_590;
  undefined4 local_58c;
  undefined4 local_588;
  undefined4 local_584;
  undefined4 local_580;
  undefined4 local_57c;
  undefined4 local_578;
  undefined4 local_574;
  undefined4 local_570;
  undefined4 local_56c;
  undefined4 local_568;
  undefined4 local_564;
  undefined4 local_560;
  undefined4 local_55c;
  undefined4 local_558;
  undefined4 local_554;
  undefined4 local_550;
  undefined4 local_54c;
  undefined4 local_548;
  undefined4 local_544;
  undefined4 local_540;
  undefined4 local_53c;
  undefined4 local_538;
  undefined4 local_534;
  undefined1 auStack_530 [8];
  undefined1 auStack_528 [8];
  undefined1 auStack_520 [8];
  undefined1 auStack_518 [8];
  undefined1 auStack_510 [8];
  undefined1 auStack_508 [8];
  undefined1 auStack_500 [8];
  undefined1 auStack_4f8 [8];
  undefined1 auStack_4f0 [8];
  undefined1 auStack_4e8 [8];
  undefined1 auStack_4e0 [8];
  undefined1 auStack_4d8 [8];
  undefined1 auStack_4d0 [16];
  undefined1 auStack_4c0 [16];
  undefined1 auStack_4b0 [16];
  undefined1 auStack_4a0 [16];
  undefined1 auStack_490 [16];
  undefined1 auStack_480 [80];
  undefined1 auStack_430 [80];
  undefined1 auStack_3e0 [80];
  undefined1 auStack_390 [80];
  undefined1 auStack_340 [80];
  undefined1 auStack_2f0 [80];
  undefined1 auStack_2a0 [80];
  undefined1 auStack_250 [80];
  undefined1 auStack_200 [80];
  undefined1 auStack_1b0 [80];
  undefined1 auStack_160 [80];
  undefined1 auStack_110 [80];
  undefined1 auStack_c0 [192];
  
  uVar2 = FUN_82efc8f0();
  piVar14 = (int *)param_3;
  iVar10 = piVar14[0x199];
  uVar24 = 0;
  if ((iVar10 < 0) || (1 < iVar10)) {
    iVar10 = 0;
  }
  else {
    iVar10 = *(int *)((iVar10 + 1) * 4 + DAT_83574a68);
  }
  iVar4 = (**(code **)(*piVar14 + 0xbc))(param_3);
  uVar16 = (ulonglong)DAT_83574a68;
  if ((iVar4 < 0) || (1 < iVar4)) {
    iVar4 = 0;
  }
  else {
    iVar4 = *(int *)((iVar4 + 1) * 4 + DAT_83574a68);
  }
  uVar19 = *(uint *)(iVar10 + 0x7c4);
  iVar5 = (int)uVar2;
  uVar22 = (uint)param_2;
  switch(iVar5) {
  case 0:
  case 4:
    goto switchD_82dae43c_caseD_0;
  case 1:
    local_6e0 = (int *)0x0;
    local_6dc = 0;
    local_6d8 = 0;
    uVar3 = func_0x82d9e1f0(auStack_4a0,iVar10 + 0x6a4,*(undefined2 *)(iVar10 + 0xdee),param_2,0);
    func_0x82bb3cc8(&local_6e0,uVar3);
    func_0x82bb38a0(auStack_4a0);
    piVar14 = local_6e0;
    if (local_6dc - (int)local_6e0 >> 2 != 0) {
      do {
        sVar23 = *(short *)(*piVar14 + 2);
        if (((-1 < sVar23) &&
            ((int)sVar23 < *(int *)(iVar10 + 0x6d4) - *(int *)(iVar10 + 0x6d0) >> 5)) &&
           (piVar8 = (int *)(sVar23 * 0x20 + *(int *)(iVar10 + 0x6d0)), piVar8 != (int *)0x0)) {
          iVar4 = *piVar8;
          if ((99 < iVar4) && (iVar4 < 0x78)) {
            func_0x82bb38a0(&local_6e0);
            return 0;
          }
          if (0xc9 < iVar4) {
            func_0x82bb38a0(&local_6e0);
            goto LAB_82dae7bc;
          }
        }
        uVar24 = uVar24 + 1;
        piVar14 = piVar14 + 1;
      } while ((int)uVar24 < 1);
    }
LAB_82dae77c:
    func_0x82bb38a0(&local_6e0);
  default:
    goto switchD_82dae43c_caseD_2;
  case 3:
    sVar23 = (short)param_2;
    if (0xe < sVar23) {
      if (0x77 < sVar23) {
        if (sVar23 < 0xfe) {
          return 2;
        }
        return 3;
      }
      goto LAB_82dae7bc;
    }
    goto switchD_82dae43c_caseD_0;
  case 5:
    uVar24 = 0xffffffffffffffff;
    break;
  case 6:
    local_6e0 = (int *)0x0;
    local_6dc = 0;
    local_6d8 = 0;
    uVar3 = func_0x82d9e1f0(auStack_4b0,iVar10 + 0x6a4,*(undefined2 *)(iVar10 + 0xdee),param_2,0);
    func_0x82bb3cc8(&local_6e0,uVar3);
    func_0x82bb38a0(auStack_4b0);
    uVar24 = (ulonglong)((local_6dc - (int)local_6e0 & 0xfffffffcU) != 0);
    func_0x82bb38a0(&local_6e0);
    break;
  case 7:
    iVar10 = piVar14[0x109b];
    if (uVar22 == 1) {
      uVar24 = (ulonglong)(*(uint *)(iVar10 + 0x2a8) >> 0x1d) & 1;
    }
    else if (uVar22 == 2) {
      uVar24 = (ulonglong)(*(uint *)(iVar10 + 0x2a8) >> 0x1c) & 1;
    }
    else if (((*(uint *)(iVar10 + 0x2a8) & 0x20000000) != 0) ||
            (uVar24 = 0, (*(uint *)(iVar10 + 0x2a8) & 0x10000000) != 0)) {
      uVar24 = 1;
    }
    break;
  case 8:
    if (((uVar22 == 0) || (uVar22 == 1)) || (uVar22 == 2)) {
      return (ulonglong)
             (uint)(int)(((float)(longlong)
                                 *(int *)((int)((param_2 + 0xc59 & 0xffffffff) << 2) + iVar10) /
                         ((float)(longlong)*(int *)(iVar10 + 0x316c) +
                          (float)(longlong)*(int *)(iVar10 + 0x3168) +
                         (float)(longlong)*(int *)(iVar10 + 0x3164))) * 100.0);
    }
    goto switchD_82dae43c_caseD_2;
  case 9:
    uVar24 = func_0x82dadd78(param_2,param_3);
    break;
  case 10:
    iVar4 = *(int *)(DAT_83574a68 + 0x7c);
    if ((iVar4 != 0) && (iVar5 = func_0x82d9ad40(iVar4,param_2), iVar5 != 0)) {
      iVar4 = func_0x82d9ad40(iVar4,param_2);
      sVar23 = *(short *)(iVar4 + 2);
      if (sVar23 == -1) {
        return 0xffffffffffffffff;
      }
      if ((*(uint *)(iVar10 + 0xde0) & 0x40) != 0) {
        return (longlong)sVar23 + 1;
      }
      return (longlong)sVar23;
    }
    goto switchD_82dae43c_caseD_2;
  case 0xb:
    uVar24 = (ulonglong)*(uint *)((int)((param_2 + 0xe4f & 0xffffffff) << 2) + iVar10);
    break;
  case 0xc:
    uVar24 = 0;
    *(undefined4 *)((int)((param_2 + 0xe4f & 0xffffffff) << 2) + iVar10) = 0;
    break;
  case 0xd:
    uVar24 = func_0x82da90b8(param_2,param_3);
    break;
  case 0xe:
    iVar10 = func_0x82d9a888(*(undefined4 *)(DAT_83574a68 + 0x48),param_2);
    uVar24 = (ulonglong)*(byte *)(iVar10 + 2);
    break;
  case 0xf:
    if (uVar16 != 0xffffffffffffffdc) {
      iVar10 = func_0x82d9a888(*(undefined4 *)(DAT_83574a68 + 0x48),param_2);
      uVar2 = 0;
      while( true ) {
        if (iVar10 == 0) {
          return uVar2;
        }
        if (*(char *)((int)uVar24 + iVar10 + 3) == 'd') break;
        uVar24 = uVar24 + 1;
        uVar2 = uVar2 + 1;
        if (4 < (int)uVar24) {
          return uVar2;
        }
      }
      return uVar2;
    }
    goto switchD_82dae43c_caseD_0;
  case 0x10:
    uVar24 = func_0x82bad4f0(iVar10,param_2);
    break;
  case 0x11:
    *(uint *)(iVar10 + 0x30d0) = uVar22;
    uVar24 = 0;
    break;
  case 0x12:
    if ((int)uVar22 < 1) {
      *(undefined4 *)(iVar10 + 0x7e8) = 0;
      uVar24 = 0;
    }
    else {
      uVar24 = 0;
      *(uint *)(iVar10 + 0x7e8) = *(int *)(iVar10 + 0x7e8) + uVar22;
    }
    break;
  case 0x13:
    *(uint *)(iVar10 + 0x30d4) = uVar22;
    uVar24 = 0;
    break;
  case 0x14:
    uVar24 = func_0x82dadea8(param_2,iVar10,param_3,(ulonglong)uVar19);
    break;
  case 0x15:
    if (uVar22 == 0) {
      *(undefined4 *)(iVar10 + 0x2fc8) = 1;
      return (ulonglong)*(uint *)(iVar10 + 0x2ef0);
    }
    uVar24 = func_0x827a89e8(0);
    if ((uVar24 & 1) == 0) {
      uVar18 = 1;
    }
    else {
      uVar18 = 0xffffffff;
    }
    *(undefined4 *)(iVar10 + 0x2fc8) = uVar18;
  case 0x16:
    if (uVar22 == 0) {
      uVar24 = (ulonglong)*(uint *)(iVar10 + 0x2ef0);
    }
    else {
      uVar24 = (ulonglong)*(uint *)(iVar4 + 0x2ef4);
    }
    break;
  case 0x17:
    if (0 < (int)uVar22) {
      param_2 = param_2 + 1;
    }
    if (param_4 == 0) {
      iVar4 = (int)((param_2 + 0xc87 & 0xffffffff) << 2);
      uVar24 = (ulonglong)*(uint *)(iVar4 + iVar10);
      *(undefined4 *)(iVar4 + iVar10) = 0;
    }
    else {
      iVar10 = (int)((param_2 + 0xc95 & 0xffffffff) << 2);
      uVar24 = (ulonglong)*(uint *)(iVar10 + iVar4);
      *(undefined4 *)(iVar10 + iVar4) = 0;
    }
    break;
  case 0x18:
    uVar3 = func_0x82d9e378(param_2);
    func_0x82ef1160(auStack_528);
    func_0x82d83ce8(auStack_530);
    local_580 = 0;
    local_57c = 0;
    local_578 = 0;
    local_574 = 0xffffffff;
    local_56c = 0;
    local_570 = 0;
    local_568 = 0;
    local_564 = 0;
    local_560 = 8;
    local_55c = 1;
    local_558 = 0;
    local_554 = 0xffffffff;
    local_550 = 0;
    local_54c = 0;
    local_548 = 0;
    local_544 = 0xffffffff;
    local_540 = 0xffffffff;
    local_53c = 0xffffffff;
    local_538 = 0;
    local_534 = 0;
    if ((int)uVar22 < 0x90) {
      uVar12 = 0;
    }
    else if ((int)uVar22 < 0x9c) {
      uVar12 = 3;
    }
    else {
      uVar12 = 0xd;
    }
    uVar3 = func_0x82d86ed0(auStack_480,piVar14[0x154b],uVar3,auStack_530,uVar12,0,1,0);
    FUN_82efcac0(&local_580,uVar3,0x50);
    iVar10 = func_0x82b9c7e8(param_3,&local_580);
    if (iVar10 != 0) {
      return (ulonglong)*(ushort *)(iVar10 + 0x80);
    }
    goto switchD_82dae43c_caseD_0;
  case 0x19:
    iVar10 = func_0x82c8be68(param_3);
    uVar24 = param_3;
    if (*(int *)(iVar10 + 0x130) == 0) {
      uVar24 = (ulonglong)uVar19;
    }
    iVar10 = func_0x82c8be68(uVar24);
    if (iVar10 != 0) {
      dVar26 = (double)*(float *)(iVar10 + 0xa8);
      dVar25 = (double)*(float *)(iVar10 + 0xdc);
      iVar10 = func_0x82c8be68(param_3);
      if (*(int *)(iVar10 + 0x130) == 0) {
        dVar26 = dVar25 - dVar26;
      }
      else {
        dVar26 = dVar26 - dVar25;
      }
      fVar1 = (float)dVar26;
      if (0.0 <= fVar1) {
        if ((uVar22 != 0xffffffff) && (uVar22 == 1)) {
          fVar1 = 360.0 - fVar1;
        }
      }
      else if (uVar22 == 0xffffffff) {
        fVar1 = fVar1 + 360.0;
      }
      else if (uVar22 == 1) {
        fVar1 = fVar1 * -1.0;
      }
      return (ulonglong)(uint)(int)(fVar1 * 0.5555556);
    }
    goto switchD_82dae43c_caseD_0;
  case 0x1a:
    uVar24 = func_0x82dadd78(*(undefined2 *)
                              (*(int *)(iVar10 + 0x3954) + (int)((param_2 & 0xffffffff) << 1) + -2),
                             param_3);
    break;
  case 0x1b:
  case 0x28:
    iVar4 = *(int *)(DAT_83574a68 + 0x7c);
    if (iVar4 != 0) {
      iVar6 = func_0x82d9ad40(iVar4,param_2);
      if (iVar6 == 0) {
        uVar21 = 0xffff;
      }
      else {
        iVar6 = func_0x82d9ad40(iVar4,param_2);
        uVar21 = *(undefined2 *)(iVar6 + 2);
      }
      local_6e0 = (int *)0x0;
      local_6dc = 0;
      local_6d8 = 0;
      if (iVar5 == 0x28) {
        uVar11 = func_0x82c5d3e8(param_3);
        uVar3 = func_0x82d9e1f0(auStack_490,iVar10 + 0x6a4,uVar11,uVar21,1);
        func_0x82bb3cc8(&local_6e0,uVar3);
        puVar9 = auStack_490;
      }
      else {
        uVar11 = func_0x82c5d3e8(param_3);
        uVar3 = func_0x82d9e1f0(auStack_4c0,iVar10 + 0x6a4,uVar11,uVar21,0);
        func_0x82bb3cc8(&local_6e0,uVar3);
        puVar9 = auStack_4c0;
      }
      func_0x82bb38a0(puVar9);
      if (local_6dc - (int)local_6e0 >> 2 != 0) {
        iVar10 = func_0x82d9ad40(iVar4,param_2);
        sVar23 = *(short *)(iVar10 + 2);
        func_0x82bb38a0(&local_6e0);
        return (longlong)sVar23;
      }
      goto LAB_82dae77c;
    }
    goto switchD_82dae43c_caseD_2;
  case 0x1c:
    uVar24 = func_0x82da98a8(param_3,param_2);
    break;
  case 0x1d:
    func_0x82ef1160(auStack_4e8);
    func_0x82d83ce8(auStack_4f0);
    local_670 = 0;
    local_66c = 0;
    local_668 = 0;
    local_664 = 0xffffffff;
    local_660 = 0;
    local_65c = 0;
    local_654 = 0;
    local_658 = 0;
    local_650 = 8;
    local_64c = 1;
    local_648 = 0;
    local_644 = 0xffffffff;
    local_640 = 0;
    local_63c = 0;
    local_638 = 0;
    local_634 = 0xffffffff;
    local_630 = 0xffffffff;
    local_62c = 0xffffffff;
    local_628 = 0;
    local_624 = 0;
    if (piVar14[0xe65] == 0) {
      if (((iVar10 == -0xe88) ||
          (((*(short *)(iVar10 + 0xe8a) != 8 && (*(short *)(iVar10 + 0xe8a) != 9)) ||
           (piVar14[0x154a] == 0)))) ||
         ((piVar8 = (int *)func_0x82dbc6d0(), piVar8 == (int *)0x0 ||
          (iVar4 = (**(code **)(*piVar8 + 0x104))(), iVar4 != 0)))) {
        bVar13 = 0;
      }
      else {
        lVar20 = (**(code **)(*piVar8 + 0x110))(piVar8);
        bVar13 = -(lVar20 != 0) & 0x14;
      }
      if ((iVar10 == -0xe88) ||
         ((*(short *)(iVar10 + 0xe8a) != 6 && (*(short *)(iVar10 + 0xe8a) != 7)))) {
        uVar3 = 0;
      }
      else {
        uVar3 = 1;
      }
      uVar3 = func_0x82d86ed0(auStack_250,piVar14[0x154b],
                              ((-(ulonglong)(param_2 != 0) & 0xe) << 0x20 |
                              -(ulonglong)(param_2 != 0) & 10) + 1000,auStack_4f0,bVar13,uVar3,1,0);
    }
    else {
      func_0x82ef1160(local_6f0);
      if (uVar22 == 0) {
        iVar10 = func_0x82ef11a8(auStack_4e0,0xffffffff82151ac4);
        puVar15 = &uStack_6f1;
        puVar9 = (undefined1 *)(iVar10 + -1);
        lVar20 = 6;
        do {
          puVar9 = puVar9 + 1;
          puVar15 = puVar15 + 1;
          *puVar15 = *puVar9;
          lVar20 = lVar20 + -1;
        } while (lVar20 != 0);
      }
      else {
        iVar10 = func_0x82ef11a8(auStack_4d0,0xffffffff82151abc);
        puVar15 = &uStack_6f1;
        puVar9 = (undefined1 *)(iVar10 + -1);
        lVar20 = 6;
        do {
          puVar9 = puVar9 + 1;
          puVar15 = puVar15 + 1;
          *puVar15 = *puVar9;
          lVar20 = lVar20 + -1;
        } while (lVar20 != 0);
      }
      if (piVar14[0xf41] == 0) {
        if ((piVar14[0xe6e] == 0) && (*(int *)(uVar19 + 0x39b8) == 0)) {
          func_0x8279fe68(&local_6e0,8,0xffffffff82151c10);
          puVar9 = auStack_2f0;
        }
        else {
          func_0x8279fe68(&local_6e0,8,0xffffffff82151c08);
          puVar9 = auStack_1b0;
        }
      }
      else if ((piVar14[0xe6e] == 0) && (*(int *)(uVar19 + 0x39b8) == 0)) {
        func_0x8279fe68(&local_6e0,8,0xffffffff82151c20);
        puVar9 = auStack_390;
      }
      else {
        func_0x8279fe68(&local_6e0,8,0xffffffff82151c18);
        puVar9 = auStack_110;
      }
      uVar3 = FUN_82d84de8(puVar9,piVar14[0x154b],local_6f0,&local_6e0,0,1,0);
    }
    FUN_82efcac0(&local_670,uVar3,0x50);
    puVar7 = (undefined4 *)func_0x82b9c7e8(param_3,&local_670);
    if ((puVar7 != (undefined4 *)0x0) && (piVar14[0x154b] != 0)) {
      func_0x82d847a8(param_3,&local_6e0);
      iVar10 = FUN_82ef1920(DAT_83577768,&local_6e0,*puVar7,piVar14[0x1c92]);
      if (iVar10 != 0) {
        lVar20 = FUN_82efe768(local_6f0);
        uVar24 = lVar20 + 1;
      }
    }
    break;
  case 0x1e:
    func_0x82ef1160(auStack_4f8);
    func_0x82d83ce8(auStack_500);
    local_6c0 = 0;
    local_6bc = 0;
    local_6b8 = 0;
    local_6b4 = 0xffffffff;
    local_6b0 = 0;
    local_6ac = 0;
    local_6a4 = 0;
    local_6a8 = 0;
    local_6a0 = 8;
    local_69c = 1;
    local_698 = 0;
    local_694 = 0xffffffff;
    local_690 = 0;
    local_68c = 0;
    local_688 = 0;
    local_684 = 0xffffffff;
    local_680 = 0xffffffff;
    local_67c = 0xffffffff;
    local_678 = 0;
    local_674 = 0;
    if (piVar14[0xe65] == 0) {
      if (((iVar10 == -0xe88) ||
          (((((*(short *)(iVar10 + 0xe8a) != 8 && (*(short *)(iVar10 + 0xe8a) != 9)) ||
             (piVar14[0x154a] == 0)) ||
            ((piVar8 = (int *)func_0x82dbc6d0(), piVar8 == (int *)0x0 ||
             (iVar4 = (**(code **)(*piVar8 + 0x104))(), iVar4 != 0)))) || (piVar14[0xb25] != 0))))
         || (((piVar14[0xb26] != 0 || (*(int *)(uVar19 + 0x2c94) != 0)) ||
             (*(int *)(uVar19 + 0x2c98) != 0)))) {
LAB_82daf510:
        uVar3 = 0;
      }
      else {
        iVar4 = (**(code **)(*piVar8 + 0x110))(piVar8);
        uVar3 = 0x14;
        if (iVar4 == 0) goto LAB_82daf510;
      }
      if ((iVar10 == -0xe88) ||
         ((*(short *)(iVar10 + 0xe8a) != 6 && (*(short *)(iVar10 + 0xe8a) != 7)))) {
        uVar12 = 0;
      }
      else {
        uVar12 = 1;
      }
      uVar3 = func_0x82d86ed0(auStack_430,piVar14[0x154b],
                              ((-(ulonglong)(param_2 != 0) & 0xe) << 0x20 |
                              -(ulonglong)(param_2 != 0) & 10) + 1000,auStack_500,uVar3,uVar12,1,0);
    }
    else {
      func_0x82ef1160(local_6f0);
      if (uVar22 == 0) {
        iVar10 = func_0x82ef11a8(local_6d0,0xffffffff82151ac4);
        puVar15 = &uStack_6f1;
        puVar9 = (undefined1 *)(iVar10 + -1);
        lVar20 = 6;
        do {
          puVar9 = puVar9 + 1;
          puVar15 = puVar15 + 1;
          *puVar15 = *puVar9;
          lVar20 = lVar20 + -1;
        } while (lVar20 != 0);
      }
      else {
        iVar10 = func_0x82ef11a8(auStack_4d8,0xffffffff82151abc);
        puVar15 = &uStack_6f1;
        puVar9 = (undefined1 *)(iVar10 + -1);
        lVar20 = 6;
        do {
          puVar9 = puVar9 + 1;
          puVar15 = puVar15 + 1;
          *puVar15 = *puVar9;
          lVar20 = lVar20 + -1;
        } while (lVar20 != 0);
      }
      if (piVar14[0xf41] == 0) {
        if ((piVar14[0xe6e] == 0) && (*(int *)(uVar19 + 0x39b8) == 0)) {
          func_0x8279fe68(&local_6e0,8,0xffffffff82151c10);
          puVar9 = auStack_2a0;
        }
        else {
          func_0x8279fe68(&local_6e0,8,0xffffffff82151c08);
          puVar9 = auStack_200;
        }
      }
      else if ((piVar14[0xe6e] == 0) && (*(int *)(uVar19 + 0x39b8) == 0)) {
        func_0x8279fe68(&local_6e0,8,0xffffffff82151c20);
        puVar9 = auStack_3e0;
      }
      else {
        func_0x8279fe68(&local_6e0,8,0xffffffff82151c18);
        puVar9 = auStack_340;
      }
      uVar3 = FUN_82d84de8(puVar9,piVar14[0x154b],local_6f0,&local_6e0,0,1,0);
    }
    FUN_82efcac0(&local_6c0,uVar3,0x50);
    iVar10 = func_0x82b9c7e8(param_3,&local_6c0);
    if (iVar10 != 0) {
      iVar10 = func_0x82ef14c8(DAT_83577770,*(undefined2 *)(iVar10 + 0x34));
      return (longlong)*(short *)(iVar10 + 0xc);
    }
    goto switchD_82dae43c_caseD_2;
  case 0x1f:
    uVar24 = func_0x82d9b038(uVar16 + 0x24,piVar14[0x199]);
    if ((((uVar24 & 0xffffffff) != 0) &&
        (iVar4 = func_0x82d9aa40(uVar24,*(undefined4 *)(iVar10 + 0x824),piVar14[0x199]), iVar4 != 0)
        ) && (0 < (int)uVar22)) {
      *(uint *)((int)((param_2 + 0xcc3 & 0xffffffff) << 2) + iVar10) =
           (uint)*(byte *)(iVar4 + uVar22 + 3);
      return 0;
    }
    goto switchD_82dae43c_caseD_2;
  case 0x20:
    uVar24 = func_0x82d9b038(uVar16 + 0x24,piVar14[0x199]);
    if ((((uVar24 & 0xffffffff) != 0) &&
        (iVar4 = func_0x82d9aa40(uVar24,*(undefined4 *)(iVar10 + 0x824),piVar14[0x199]), iVar4 != 0)
        ) && (0 < (int)uVar22)) {
      iVar5 = (int)((param_2 + 0xcc3 & 0xffffffff) << 2);
      uVar19 = (uint)*(byte *)(iVar4 + uVar22 + 3) + *(int *)(iVar5 + iVar10);
      *(uint *)(iVar5 + iVar10) = ((int)uVar19 >> 1) + (uint)((int)uVar19 < 0 && (uVar19 & 1) != 0);
      return 0;
    }
    goto switchD_82dae43c_caseD_2;
  case 0x21:
    iVar5 = 0x1f;
    iVar4 = *(int *)(iVar10 + 0x3954) + 0x1f;
    do {
      if (*(byte *)(iVar4 + 0x13) == uVar22) goto LAB_82dae7bc;
      iVar5 = iVar5 + 1;
      iVar4 = iVar5 + *(int *)(iVar10 + 0x3954);
    } while (iVar5 < 0x27);
    uVar24 = 0;
    break;
  case 0x22:
    uVar24 = func_0x82da9678(param_3,param_2);
    break;
  case 0x23:
    if (*(int *)(iVar10 + 0xcb0) != 1) {
      if (piVar14[0x3dd] == 1) goto switchD_82dae43c_caseD_0;
      uVar24 = func_0x827a89e8(0);
      trapWord(6,param_2,0);
      if (uVar24 == (longlong)(int)((uVar24 & 0xffffffff) / (param_2 & 0xffffffff)) *
                    (longlong)(int)uVar22) {
        return 0;
      }
    }
    goto LAB_82dae7bc;
  case 0x24:
    if (*(int *)(iVar10 + 0xcb0) != 0) {
      if (piVar14[0x3dd] != 1) goto switchD_82dae43c_caseD_0;
      uVar24 = func_0x827a89e8(0);
      trapWord(6,param_2,0);
      if (uVar24 == (longlong)(int)((uVar24 & 0xffffffff) / (param_2 & 0xffffffff)) *
                    (longlong)(int)uVar22) {
        return 0;
      }
    }
LAB_82dae7bc:
    uVar24 = 1;
    break;
  case 0x25:
    uVar3 = func_0x82d9e378(param_2 + 100);
    func_0x82ef1160(auStack_508);
    func_0x82d83ce8(auStack_510);
    local_620 = 0;
    local_61c = 0;
    local_618 = 0;
    local_614 = 0xffffffff;
    local_60c = 0;
    local_610 = 0;
    local_608 = 0;
    local_604 = 0;
    local_600 = 8;
    local_5fc = 1;
    local_5f8 = 0;
    local_5f4 = 0xffffffff;
    local_5f0 = 0;
    local_5ec = 0;
    local_5e8 = 0;
    local_5e4 = 0xffffffff;
    local_5e0 = 0xffffffff;
    local_5dc = 0xffffffff;
    local_5d8 = 0;
    local_5d4 = 0;
    if ((int)uVar22 < 0x90) {
      uVar12 = 0;
    }
    else if ((int)uVar22 < 0x9c) {
      uVar12 = 3;
    }
    else {
      uVar12 = 0xd;
    }
    uVar3 = func_0x82d86ed0(auStack_160,piVar14[0x154b],uVar3,auStack_510,uVar12,0,1,0);
    FUN_82efcac0(&local_620,uVar3,0x50);
    iVar10 = func_0x82b9c7e8(param_3,&local_620);
    if (iVar10 != 0) {
      iVar10 = func_0x82ef14c8(DAT_83577770,*(undefined2 *)(iVar10 + 0x54));
      if (*(short *)(iVar10 + 4) != 0x1d) goto switchD_82dae43c_caseD_0;
      uVar19 = (uint)*(ushort *)(iVar10 + 6);
      if (uVar19 - 0x15 < 7) {
        if (uVar19 == 0x15) goto LAB_82dae7bc;
        if (uVar19 != 0x16) {
          if (uVar19 == 0x17) {
            return 4;
          }
          if (uVar19 != 0x18) {
            if (uVar19 == 0x19) {
              return 2;
            }
            if (uVar19 != 0x1a) {
              return 3;
            }
          }
        }
      }
    }
    goto switchD_82dae43c_caseD_2;
  case 0x26:
    uVar3 = func_0x82d9e378(param_2 + 100);
    func_0x82ef1160(auStack_518);
    func_0x82d83ce8(auStack_520);
    local_5d0 = 0;
    local_5cc = 0;
    local_5c8 = 0;
    local_5c4 = 0xffffffff;
    local_5bc = 0;
    local_5c0 = 0;
    local_5b8 = 0;
    local_5b4 = 0;
    local_5b0 = 8;
    local_5ac = 1;
    local_5a8 = 0;
    local_5a4 = 0xffffffff;
    local_5a0 = 0;
    local_59c = 0;
    local_598 = 0;
    local_594 = 0xffffffff;
    local_590 = 0xffffffff;
    local_58c = 0xffffffff;
    local_588 = 0;
    local_584 = 0;
    if ((int)uVar22 < 0x90) {
      uVar12 = 0;
    }
    else if ((int)uVar22 < 0x9c) {
      uVar12 = 3;
    }
    else {
      uVar12 = 0xd;
    }
    uVar3 = func_0x82d86ed0(auStack_c0,piVar14[0x154b],uVar3,auStack_520,uVar12,0,1,0);
    FUN_82efcac0(&local_5d0,uVar3,0x50);
    iVar10 = func_0x82b9c7e8(param_3,&local_5d0);
    if (iVar10 != 0) {
      return (ulonglong)*(uint *)(iVar10 + 0x18) & 0x1f;
    }
switchD_82dae43c_caseD_2:
    uVar24 = 0xffffffffffffffff;
    break;
  case 0x27:
    iVar10 = *(int *)(iVar10 + 0x397c);
    if (uVar22 == 1) {
      uVar24 = (ulonglong)(iVar10 == 1);
    }
    else if (uVar22 == 2) {
      uVar24 = (ulonglong)(iVar10 == 2);
    }
    else if ((iVar10 == 1) || (uVar24 = 0, iVar10 == 2)) {
      uVar24 = 1;
    }
    break;
  case 0x29:
    iVar10 = func_0x82b9c870(param_3,(ulonglong)(uint)piVar14[0x1bb9] + 0x330);
    if (iVar10 != 0) {
      iVar10 = func_0x82bfeb78(DAT_8344fb90,*(undefined2 *)(iVar10 + 0x34),0);
      uVar24 = (ulonglong)((int)*(short *)((int)((param_2 + 2 & 0xffffffff) << 1) + iVar10) / 100);
      return ((~uVar24 & 0xffffffff) >> 0x1f) + (ulonglong)(1 < uVar24) & 1;
    }
switchD_82dae43c_caseD_0:
    uVar24 = 0;
    break;
  case 100:
  case 0x65:
  case 0x66:
  case 0x67:
  case 0x68:
  case 0x69:
  case 0x6a:
  case 0x6b:
  case 0x6c:
  case 0x6d:
  case 0x6e:
  case 0x6f:
  case 0x70:
  case 0x71:
  case 0x72:
  case 0x73:
  case 0x74:
  case 0x75:
  case 0x76:
  case 0x77:
  case 0x78:
  case 0x79:
  case 0x7a:
  case 0x7b:
  case 0x7c:
  case 0x7d:
  case 0x7e:
  case 0x7f:
  case 0x84:
  case 0x85:
  case 0x86:
  case 0x87:
  case 0x90:
  case 0x91:
  case 0x92:
  case 0x93:
  case 0x94:
  case 0x95:
  case 0x96:
  case 0x97:
    lVar20 = uVar2 - 100;
    if (piVar14[0x3dc] == 1) {
      lVar17 = uVar2 + ((longlong)(iVar5 >> 1) + (ulonglong)(iVar5 < 0 && (uVar2 & 1) != 0) &
                       0x7fffffff) * -2;
      if (lVar17 == 0) {
        lVar20 = uVar2 - 99;
      }
      else if ((int)lVar17 == 1) {
        lVar20 = uVar2 - 0x65;
      }
    }
    iVar4 = func_0x82b97298(param_3);
    if (iVar4 != 0) {
      lVar17 = uVar2 + ((longlong)(iVar5 >> 1) + (ulonglong)(iVar5 < 0 && (uVar2 & 1) != 0) &
                       0x7fffffff) * -2;
      if (lVar17 == 0) {
        lVar20 = lVar20 + 1;
      }
      else if ((int)lVar17 == 1) {
        lVar20 = lVar20 + -1;
      }
    }
    uVar24 = 0;
    if ((int)lVar20 < 0x34) {
      uVar24 = (ulonglong)
               (uint)(int)*(float *)((int)((param_2 * 0x34 + lVar20 + 0xd7f & 0xffffffff) << 2) +
                                    iVar10);
    }
  }
  return uVar24;
}

