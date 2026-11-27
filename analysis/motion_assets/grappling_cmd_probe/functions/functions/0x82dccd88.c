// rea decompile_all
// name: FUN_82dccd88
// address: 0x82dccd88
// body: available
// range: 0x82dccd88-0x82dcd50f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 350d335f7103ffbedf14e6f3a6cfde9f96c65a21e992c809163c95f5696500be
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/grappling_cmd_probe/seeds.tsv (sha256 346865396e7ea6990ca2cfa40ae1ccf75a129a84f63a3c389f5bf9892a8c36c0: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8
FUN_82dccd88(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
            undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  float fVar1;
  short sVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  undefined8 uVar6;
  int iVar10;
  ulonglong uVar7;
  int iVar11;
  int iVar12;
  undefined8 uVar8;
  int iVar13;
  uint *puVar14;
  char cVar15;
  ulonglong uVar9;
  ulonglong uVar16;
  uint uVar17;
  bool bVar18;
  double dVar19;
  double dVar20;
  int iStack00000020;
  undefined8 in_stack_00000028;
  undefined8 in_stack_00000030;
  undefined8 in_stack_00000038;
  undefined8 in_stack_00000040;
  undefined8 in_stack_00000048;
  uint in_stack_00000074;
  int in_stack_0000007c;
  undefined1 auStack_160 [36];
  uint local_13c;
  int local_134;
  int local_130 [4];
  undefined4 local_120;
  undefined4 uStack_11c;
  undefined4 local_118;
  undefined4 uStack_114;
  undefined4 local_110;
  undefined4 uStack_10c;
  undefined4 local_108;
  undefined4 uStack_104;
  undefined4 local_100;
  undefined4 uStack_fc;
  undefined4 local_f8;
  undefined4 uStack_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  ulonglong local_d0 [2];
  undefined1 auStack_c0 [192];
  
  uVar6 = FUN_82efc8f0();
  dVar19 = 0.0;
  piVar5 = (int *)param_2;
  local_110 = 0;
  uStack_104 = 0;
  local_118 = 0;
  local_120 = 0xffffffff;
  uStack_11c = 2;
  uStack_114 = 0xffffffff;
  uStack_10c = 0;
  local_108 = 0;
  local_100 = 8;
  uStack_fc = 1;
  local_f8 = 0;
  uStack_f4 = 0xffffffff;
  local_f0 = 0;
  local_ec = 0;
  local_e8 = 0;
  local_e4 = 0xffffffff;
  local_e0 = 0xffffffff;
  local_dc = 0xffffffff;
  local_d8 = 0;
  local_d4 = 0;
  _iStack00000020 = param_3;
  in_stack_00000028 = param_4;
  in_stack_00000030 = param_5;
  in_stack_00000038 = param_6;
  in_stack_00000040 = param_7;
  in_stack_00000048 = param_8;
  iVar10 = func_0x82c8be48(piVar5[1]);
  uVar7 = func_0x82dc8830(param_2);
  iVar11 = func_0x82b9eba8(piVar5[1],0);
  uVar17 = in_stack_00000074;
  uVar16 = (ulonglong)in_stack_00000074;
  if (iVar11 == 0) {
    if (*(int *)(iVar10 + 0x184) != 0) goto LAB_82dcced4;
    iVar11 = (**(code **)(*piVar5 + 0x1a4))(param_2,uVar16);
    if ((iVar11 == 0) && (iVar11 = func_0x82dafba0(iVar10), iVar11 == 0)) {
      iVar11 = *(int *)(iVar10 + 200);
      goto LAB_82dccec8;
    }
LAB_82dccecc:
    bVar18 = true;
  }
  else {
    if (*(int *)(iVar10 + 0x184) == 0) {
      iVar11 = (**(code **)(*piVar5 + 0x1a4))(param_2,uVar16);
LAB_82dccec8:
      if (iVar11 != 0) goto LAB_82dccecc;
    }
LAB_82dcced4:
    bVar18 = false;
  }
  iVar11 = in_stack_0000007c;
  if (((uVar7 & 4) == 0) || (iVar12 = func_0x82d72028(param_2,uVar16), iVar12 == 0)) {
    if (((uVar7 & 0x40) == 0) || (iVar12 = func_0x82e983e8(param_2,uVar16), iVar12 == 0)) {
      if ((uVar7 & 2) != 0) {
        iVar12 = (**(code **)(*piVar5 + 0x1a8))(param_2,uVar16);
        if ((iVar12 != 0) || (bVar18)) {
          iVar12 = (**(code **)(*piVar5 + 0x1a8))(param_2,uVar16);
          uVar7 = 0xfffffffffffffffe;
          if (iVar12 != 0) {
            uVar7 = uVar16;
          }
          uVar9 = uVar7;
          if (bVar18) {
            iVar12 = func_0x82dafba0(iVar10);
            if (iVar12 == 0) {
              iVar12 = (**(code **)(*piVar5 + 0x1a4))(param_2,uVar16);
              uVar9 = uVar16;
              if (((iVar12 == 0) &&
                  (iVar12 = (**(code **)(*piVar5 + 0x1a8))(param_2,uVar16), iVar12 == 0)) &&
                 (uVar9 = uVar7, *(int *)(iVar10 + 200) != 0)) {
                uVar9 = func_0x82e61e20(iVar10 + 0xc0);
              }
            }
            else {
              uVar9 = func_0x82e62108(iVar10 + 0x120,piVar5[1]);
            }
          }
          iVar12 = func_0x82b9eba8(piVar5[1],0);
          if (iVar12 != 0) {
            if ((0x20 < *(int *)(*(int *)(piVar5[1] + 0x426c) + 0x3fc)) && ((uint)uVar9 != uVar17))
            {
              uVar16 = uVar9;
            }
            uVar9 = func_0x82dcf668(piVar5[1],uVar16);
          }
          uVar17 = (uint)uVar16;
          uVar8 = (**(code **)(*piVar5 + 0x5c))(auStack_c0,param_2,uVar9,0);
          FUN_82efcac0(&local_120,uVar8,0x50);
          cVar15 = func_0x82b6f5d8(&local_120);
          if ((cVar15 != '\0') && (iVar11 == 0)) {
            uVar16 = (ulonglong)(uint)piVar5[1];
            func_0x82c1cbc0(uVar16 + 0x5220);
            func_0x82c1cbc0(uVar16 + 0x524c);
            func_0x82c1cbc0(uVar16 + 0x5278);
            func_0x82e62020(iVar10 + 0x120);
            func_0x82e62310(iVar10 + 0xc0);
          }
        }
        else if (((uVar7 & 2) != 0) &&
                (iVar10 = (**(code **)(*piVar5 + 0x1b0))(param_2,uVar16), iVar10 != 0)) {
          uVar8 = (**(code **)(*piVar5 + 0x5c))(auStack_c0,param_2,uVar16,iVar11);
          FUN_82efcac0(&local_120,uVar8,0x50);
        }
      }
    }
    else {
      uVar8 = FUN_82d87218(auStack_c0,*(undefined4 *)(piVar5[1] + 0x552c),piVar5[1],0x424,0,1);
      FUN_82efcac0(&local_120,uVar8,0x50);
      cVar15 = func_0x82b6f5d8(&local_120);
      if ((cVar15 != '\0') && (iVar11 == 0)) {
        uVar16 = (ulonglong)(uint)piVar5[1];
        func_0x82c1cbc0(uVar16 + 0x5220);
        func_0x82c1cbc0(uVar16 + 0x524c);
        func_0x82c1cbc0(uVar16 + 0x5278);
      }
    }
  }
  else {
    iVar10 = func_0x82dc0950(param_2,piVar5[1],0);
    uVar8 = func_0x82ec55c0(param_2);
    iVar12 = func_0x82dc0950(param_2,uVar8,0);
    iVar13 = func_0x82b9a478(piVar5[1],0);
    if (iVar13 == 0) {
      fVar1 = *(float *)(piVar5[1] + 0x7300);
    }
    else {
      iVar13 = func_0x82ec55c0(param_2);
      fVar1 = *(float *)(iVar13 + 0x7300);
    }
    dVar20 = (double)fVar1;
    bVar18 = true;
    iVar13 = func_0x822c2840(piVar5[1]);
    if ((iVar13 == 0) || (*(short *)(iVar13 + 8) != 0x1f5)) {
      bVar18 = (ulonglong)*(uint *)(piVar5[1] + 0x72f0) == 0xffffffffffffffff;
    }
    else if ((dVar20 == dVar19) &&
            ((iVar10 != *(int *)(piVar5[1] + 0x72f0) ||
             (iVar10 = func_0x82ec55c0(param_2), iVar12 != *(int *)(iVar10 + 0x72f0))))) {
      bVar18 = false;
    }
    iVar10 = func_0x822c2840(piVar5[1]);
    if (((iVar10 == 0) ||
        ((((sVar2 = *(short *)(iVar10 + 2), sVar2 != 0x10 && (sVar2 != 0x11)) && (sVar2 != 7)) &&
         (sVar2 != 9)))) || (iVar10 = (**(code **)(*piVar5 + 0x1ec))(param_2), iVar10 != 0)) {
      if (!bVar18) goto LAB_82dcd4b4;
    }
    else {
      bVar18 = true;
    }
    func_0x82dc8048(auStack_c0,param_2,uVar16,0);
    iVar10 = func_0x822c1278(piVar5[1],auStack_c0);
    if (((iVar10 != 0) && (*(short *)(iVar10 + 8) == 0x20d)) &&
       (iVar10 = func_0x82b9c870(piVar5[1],auStack_c0), iVar10 != 0)) {
      if ((DAT_8335645c & 1) == 0) {
        DAT_8335645c = DAT_8335645c | 1;
        DAT_83356458 = 0xffffffff;
      }
      if ((DAT_8335645c & 1) == 0) {
        DAT_8335645c = DAT_8335645c | 1;
        DAT_83356458 = 0xffffffff;
      }
      iVar12 = *(int *)(piVar5[1] + 0x6ee4);
      iVar13 = *(int *)(iVar12 + 0x298);
      uVar3 = *(uint *)(iVar12 + 0x294);
      iVar12 = iVar13 / 10 + (iVar13 >> 0x1f);
      puVar14 = (uint *)func_0x82b9cb50(local_d0,piVar5[1],&stack0x00000020,local_130,0);
      if (((iStack00000020 != -1) &&
          (iVar4 = local_130[0] / 10 + (local_130[0] >> 0x1f),
          (((iVar13 + ((iVar12 - (iVar12 >> 0x1f)) * 5 & 0x7fffffffU) * -2) * 0x10 |
           iVar13 / 10 & 0xfU) << 0x18 | uVar3 & 0xffffff) !=
          (((local_130[0] + ((iVar4 - (iVar4 >> 0x1f)) * 5 & 0x7fffffffU) * -2) * 0x10 |
           local_130[0] / 10 & 0xfU) << 0x18 | *puVar14 & 0xffffff))) ||
         (local_d0[0] = (ulonglong)(*(uint *)(iVar10 + 0x94) >> 0x12) & 0x1f,
         *(float *)(*(int *)(piVar5[1] + 0x6ee4) + 0x30) < (float)local_d0[0])) {
        iVar10 = piVar5[1];
        *(uint *)(iVar10 + 0x3c04) = uVar17;
        *(undefined4 *)(iVar10 + 0x3c08) = 0;
        goto LAB_82dcd4b4;
      }
      bVar18 = true;
    }
    iVar10 = piVar5[1];
    puVar14 = (uint *)(iVar10 + 0x3c04);
    if (*puVar14 == uVar17) {
      *puVar14 = 0xffffffff;
      *(undefined4 *)(iVar10 + 0x3c08) = 0;
    }
    if (bVar18) {
      uVar8 = (**(code **)(*piVar5 + 0x58))(auStack_c0,param_2,uVar16,iVar11);
      FUN_82efcac0(&local_120,uVar8,0x50);
      cVar15 = func_0x82b6f5d8(&local_120);
      if ((cVar15 != '\0') && (iVar11 == 0)) {
        uVar16 = (ulonglong)(uint)piVar5[1];
        func_0x82c1cbc0(uVar16 + 0x5220);
        func_0x82c1cbc0(uVar16 + 0x524c);
        func_0x82c1cbc0(uVar16 + 0x5278);
      }
    }
  }
LAB_82dcd4b4:
  iVar10 = *piVar5;
  local_134 = iVar11;
  local_13c = uVar17;
  FUN_82efcac0(auStack_160,&local_f0,0x20);
  (**(code **)(iVar10 + 0x194))
            (uVar6,param_2,CONCAT44(local_120,uStack_11c),CONCAT44(local_118,uStack_114),
             CONCAT44(local_110,uStack_10c),CONCAT44(local_108,uStack_104),
             CONCAT44(local_100,uStack_fc),CONCAT44(local_f8,uStack_f4));
  return uVar6;
}

