// rea decompile_all
// name: FUN_82db9db8
// address: 0x82db9db8
// body: available
// range: 0x82db9db8-0x82dba2b3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e777e37d4d34669d369abb5f222af39f92465c7d54dec84727be97bc6f8813c1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stand_clinch_stamina_probe/seeds.tsv (sha256 d670df2587af8120b1eeddd619446942c6b1c349362354250199478f68fbc63f: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8
FUN_82db9db8(undefined8 param_1,undefined8 param_2,undefined8 param_3,ulonglong param_4,
            undefined8 param_5)

{
  int *piVar1;
  bool bVar2;
  undefined8 uVar3;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined8 uVar4;
  char cVar8;
  uint uVar9;
  ulonglong uVar10;
  undefined1 auStack_130 [36];
  undefined4 local_10c;
  int local_104;
  undefined4 local_100;
  undefined4 uStack_fc;
  undefined4 local_f8;
  undefined4 uStack_f4;
  undefined4 local_f0;
  undefined4 uStack_ec;
  undefined4 local_e8;
  undefined4 uStack_e4;
  undefined4 local_e0;
  undefined4 uStack_dc;
  undefined4 local_d8;
  undefined4 uStack_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined1 auStack_b0 [176];
  
  uVar3 = FUN_82efc8f8();
  piVar1 = (int *)param_2;
  iVar5 = func_0x82c8be48(piVar1[1]);
  local_f8 = 0;
  local_100 = 0xffffffff;
  local_f0 = 0;
  uStack_e4 = 0;
  uStack_fc = 2;
  uStack_f4 = 0xffffffff;
  uStack_ec = 0;
  local_e8 = 0;
  local_e0 = 8;
  uStack_dc = 1;
  local_d8 = 0;
  uStack_d4 = 0xffffffff;
  local_d0 = 0;
  local_cc = 0;
  local_c8 = 0;
  local_c4 = 0xffffffff;
  local_c0 = 0xffffffff;
  local_bc = 0xffffffff;
  local_b8 = 0;
  local_b4 = 0;
  iVar6 = func_0x82b9eba8(piVar1[1],0);
  if (iVar6 == 0) {
    if (*(int *)(iVar5 + 0x184) == 0) {
      iVar6 = (**(code **)(*piVar1 + 0x28))(param_2,param_3);
      if ((iVar6 == 0) && (iVar6 = func_0x82dafba0(iVar5), iVar6 == 0)) {
        iVar6 = *(int *)(iVar5 + 200);
        goto LAB_82db9ed4;
      }
LAB_82db9ed8:
      bVar2 = true;
      goto LAB_82db9ee4;
    }
  }
  else if (*(int *)(iVar5 + 0x184) == 0) {
    iVar6 = (**(code **)(*piVar1 + 0x28))(param_2,param_3);
LAB_82db9ed4:
    if (iVar6 != 0) goto LAB_82db9ed8;
  }
  bVar2 = false;
LAB_82db9ee4:
  iVar6 = (int)param_5;
  if (((param_4 & 2) == 0) || (iVar7 = func_0x82d72028(param_2,param_3), iVar7 == 0)) {
    if (((param_4 & 0x10) == 0) || (iVar7 = func_0x82e983e8(param_2,param_3), iVar7 == 0)) {
      if ((param_4 & 1) != 0) {
        iVar7 = (**(code **)(*piVar1 + 0x2c))(param_2,param_3);
        if (iVar7 == 0) {
          if (((param_4 & 1) != 0) && (bVar2)) {
            iVar7 = func_0x82dafba0(iVar5);
            if (iVar7 == 0) {
              iVar7 = (**(code **)(*piVar1 + 0x28))(param_2,param_3);
              uVar4 = param_3;
              if ((iVar7 == 0) && (uVar4 = 0xfffffffffffffffe, *(int *)(iVar5 + 200) != 0)) {
                uVar4 = func_0x82e61e20(iVar5 + 0xc0);
              }
            }
            else {
              uVar4 = func_0x82e62108(iVar5 + 0x120,piVar1[1]);
            }
            iVar7 = func_0x82b9eba8(piVar1[1],0);
            if (iVar7 != 0) {
              if ((0x20 < *(int *)(*(int *)(piVar1[1] + 0x426c) + 0x3fc)) &&
                 ((int)uVar4 != (int)param_3)) {
                param_3 = uVar4;
              }
              uVar4 = func_0x82dcf668(piVar1[1],uVar4);
            }
            uVar4 = (**(code **)(*piVar1 + 0x5c))(auStack_b0,param_2,uVar4,param_5);
            FUN_82efcac0(&local_100,uVar4,0x50);
            cVar8 = func_0x82b6f5d8(&local_100);
            if ((cVar8 != '\0') && (iVar6 == 0)) {
              uVar10 = (ulonglong)(uint)piVar1[1];
              func_0x82c1cbc0(uVar10 + 0x5220);
              func_0x82c1cbc0(uVar10 + 0x524c);
              func_0x82c1cbc0(uVar10 + 0x5278);
              func_0x82e62020(iVar5 + 0x120);
              func_0x82e62310(iVar5 + 0xc0);
            }
          }
        }
        else {
          uVar4 = (**(code **)(*piVar1 + 0x5c))(auStack_b0,param_2,param_3,param_5);
          FUN_82efcac0(&local_100,uVar4,0x50);
          cVar8 = func_0x82b6f5d8(&local_100);
          if ((cVar8 != '\0') && (iVar6 == 0)) {
            uVar10 = (ulonglong)(uint)piVar1[1];
            func_0x82c1cbc0(uVar10 + 0x5220);
            func_0x82c1cbc0(uVar10 + 0x524c);
            func_0x82c1cbc0(uVar10 + 0x5278);
          }
        }
      }
    }
    else {
      uVar4 = func_0x82db0a28(param_2,0);
      uVar4 = entry(auStack_b0,*(undefined4 *)(piVar1[1] + 0x552c),piVar1[1],0x424,uVar4,0);
      FUN_82efcac0(&local_100,uVar4,0x50);
      cVar8 = func_0x82b6f5d8(&local_100);
      if ((cVar8 != '\0') && (iVar6 == 0)) {
        uVar10 = (ulonglong)(uint)piVar1[1];
        func_0x82c1cbc0(uVar10 + 0x5220);
        func_0x82c1cbc0(uVar10 + 0x524c);
        func_0x82c1cbc0(uVar10 + 0x5278);
      }
    }
  }
  else {
    iVar5 = (**(code **)(*piVar1 + 0x10c))(param_2);
    if (iVar5 == 0) {
      uVar9 = piVar1[0x19];
    }
    else {
      uVar9 = piVar1[0x1b];
    }
    iVar5 = (**(code **)(*(int *)piVar1[1] + 0x180))();
    if ((iVar5 != 0) && (uVar9 < 4)) {
      if (uVar9 == 1) {
        uVar9 = 3;
      }
      else if (uVar9 == 2) {
        uVar9 = 0;
      }
      else if (uVar9 == 0) {
        uVar9 = 2;
      }
      else {
        uVar9 = 1;
      }
    }
    uVar4 = func_0x82d72278(param_3);
    param_3 = func_0x82d721d8(uVar4,uVar9);
    uVar4 = (**(code **)(*piVar1 + 0x58))(auStack_b0,param_2,param_3,param_5);
    FUN_82efcac0(&local_100,uVar4,0x50);
    cVar8 = func_0x82b6f5d8(&local_100);
    if ((cVar8 != '\0') && (iVar6 == 0)) {
      uVar10 = (ulonglong)(uint)piVar1[1];
      func_0x82c1cbc0(uVar10 + 0x5220);
      func_0x82c1cbc0(uVar10 + 0x524c);
      func_0x82c1cbc0(uVar10 + 0x5278);
    }
  }
  local_10c = (undefined4)param_3;
  local_104 = iVar6;
  FUN_82efcac0(auStack_130,&local_d0,0x20);
  uVar4 = func_0x82db60f8(auStack_b0,param_2,CONCAT44(local_100,uStack_fc),
                          CONCAT44(local_f8,uStack_f4),CONCAT44(local_f0,uStack_ec),
                          CONCAT44(local_e8,uStack_e4),CONCAT44(local_e0,uStack_dc),
                          CONCAT44(local_d8,uStack_d4));
  func_0x82db3680(uVar3,param_2,uVar4,param_5);
  return uVar3;
}

