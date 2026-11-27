// rea decompile_all
// name: FUN_82dba2b8
// address: 0x82dba2b8
// body: available
// range: 0x82dba2b8-0x82dba7a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5b489a343fee508b84f43cc9fefc0b21346b18e9a63425149929e3aa6fec67fd
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_ls_probe/seeds.tsv (sha256 23bba5afdc26a51d9a08bf558a7158f2a0323b0a60f9018ba1cecc50446612bb: 16 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 15 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8
FUN_82dba2b8(undefined8 param_1,undefined8 param_2,longlong param_3,ulonglong param_4,
            undefined8 param_5)

{
  uint uVar1;
  int *piVar2;
  bool bVar3;
  bool bVar4;
  undefined8 uVar5;
  int iVar7;
  int iVar8;
  undefined8 uVar6;
  bool bVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  ulonglong uVar12;
  double dVar13;
  undefined1 auStack_150 [36];
  undefined4 local_12c;
  int local_124;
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
  undefined1 auStack_d0 [208];
  
  uVar5 = FUN_82efc8f0();
  piVar2 = (int *)param_2;
  bVar3 = false;
  local_118 = 0;
  local_120 = 0xffffffff;
  dVar13 = 0.0;
  local_110 = 0;
  uStack_104 = 0;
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
  if (piVar2[0x19] == -1) goto LAB_82dba748;
  if (((param_4 & 8) == 0) || (iVar7 = (**(code **)(*piVar2 + 0x11c))(param_2), iVar7 == 0)) {
    if (((param_4 & 4) != 0) && (iVar7 = (**(code **)(*piVar2 + 0x114))(param_2), iVar7 != 0)) {
      uVar1 = piVar2[0x19];
      if (uVar1 < 4) {
        if (uVar1 == 1) {
          param_3 = 0x7d4;
        }
        else if (uVar1 == 2) {
          param_3 = 0x7d2;
        }
        else if (uVar1 == 0) {
          param_3 = 0x7d1;
        }
        else {
          param_3 = 0x7d3;
        }
      }
      else {
        param_3 = -1;
      }
      uVar6 = func_0x82d85540(*(undefined4 *)(piVar2[1] + 0x552c),param_3);
      func_0x82b7fe00(auStack_d0,&local_120,uVar6);
    }
    goto LAB_82dba748;
  }
  bVar4 = false;
  iVar7 = func_0x82d72898(param_3,0xd80000);
  if ((iVar7 != 0) &&
     ((iVar7 = func_0x82d71d70(param_3,0xd80000), iVar7 == 0 &&
      (iVar7 = func_0x82d72a08(param_3), iVar7 == 2000)))) {
    bVar4 = true;
  }
  iVar7 = (**(code **)(*piVar2 + 0x10c))(param_2);
  if (iVar7 == 0) {
    uVar1 = piVar2[0x19];
  }
  else {
    uVar1 = piVar2[0x1b];
  }
  if (uVar1 < 4) {
    if (uVar1 == 1) {
      param_3 = 0x7d4;
    }
    else if (uVar1 == 2) {
      param_3 = 0x7d2;
    }
    else if (uVar1 == 0) {
      param_3 = 0x7d1;
    }
    else {
      param_3 = 0x7d3;
    }
  }
  else {
    param_3 = -1;
  }
  iVar7 = (**(code **)(*(int *)piVar2[1] + 0x180))();
  if (iVar7 != 0) {
    param_3 = (**(code **)(*piVar2 + 4))(param_2,param_3);
  }
  iVar8 = FUN_82b9a478(piVar2[1],0);
  if (iVar8 == 0) {
    uVar6 = 0;
  }
  else {
    uVar6 = func_0x82db0a28(param_2,0);
  }
  func_0x82d87218(auStack_d0,*(undefined4 *)(piVar2[1] + 0x552c),piVar2[1],param_3,uVar6,0);
  iVar8 = entry(piVar2[1],auStack_d0);
  if ((iVar8 == 0) || (*(short *)(iVar8 + 10) != 0x25b)) {
    if ((int)param_5 == 0) {
      iVar7 = piVar2[1];
      *(undefined4 *)(iVar7 + 0x3c1c) = 0;
      *(float *)(iVar7 + 0x3c30) = (float)dVar13;
      *(float *)(iVar7 + 0x3c3c) = (float)dVar13;
      *(undefined4 *)(iVar7 + 0x3c20) = 0xffffffff;
      *(undefined4 *)(iVar7 + 0x3c24) = 2;
      *(undefined4 *)(iVar7 + 0x3c28) = 0;
      *(undefined4 *)(iVar7 + 0x3c2c) = 0xffffffff;
      *(undefined4 *)(iVar7 + 0x3c48) = 0;
      *(undefined4 *)(iVar7 + 0x3c54) = 0;
      *(undefined4 *)(iVar7 + 0x3c4c) = 0xffffffff;
      *(undefined4 *)(iVar7 + 0x3c50) = 0;
      *(undefined4 *)(iVar7 + 0x3c58) = 0;
      *(undefined4 *)(iVar7 + 0x3c5c) = 0xffffffff;
      *(undefined4 *)(iVar7 + 0x3c60) = 0xffffffff;
      *(undefined4 *)(iVar7 + 0x3c64) = 0xffffffff;
      *(undefined4 *)(iVar7 + 0x3c70) = 0xfffffffe;
    }
    goto LAB_82dba748;
  }
  iVar8 = (**(code **)(*piVar2 + 0xfc))(param_2);
  if (iVar8 == 0) {
    uVar11 = 0;
  }
  else {
    uVar11 = (ulonglong)*(uint *)(piVar2[1] + 0x3c14);
  }
  uVar10 = param_3 - 0x7d1;
  uVar12 = 0;
  if ((((uVar10 & 0xffffffff) < 4) && (uVar12 = uVar11, (int)uVar10 != 0)) &&
     (uVar12 = uVar11 + 0x14, param_3 != 0x7d2)) {
    uVar12 = uVar11 + 0x1e;
    if (uVar10 == 2) {
      if (iVar7 != 0) {
LAB_82dba52c:
        uVar12 = uVar11 + 10;
      }
    }
    else if (iVar7 == 0) goto LAB_82dba52c;
  }
  iVar7 = func_0x82ba1240(piVar2[1],auStack_d0,uVar12);
  if (iVar7 == 0) {
    uVar12 = uVar11;
  }
  if (*(int *)(piVar2[1] + 0x3c1c) == 0) {
    iVar7 = func_0x82db4388(piVar2[1],0,1);
    bVar9 = false;
    if (iVar7 != 0) goto LAB_82dba594;
  }
  else {
LAB_82dba594:
    bVar9 = true;
  }
  iVar7 = *(int *)(piVar2[1] + 0x3c28);
  iVar8 = iVar7 / 10 + (iVar7 >> 0x1f);
  iVar7 = iVar7 + (iVar8 - (iVar8 >> 0x1f)) * -10;
  if ((iVar7 == 3) || (iVar7 == 4)) {
    bVar3 = true;
  }
  uVar10 = uVar12;
  if ((!bVar4) && ((!bVar9 || (bVar3)))) {
    uVar1 = (int)uVar12 / 10;
    uVar10 = ((longlong)(int)uVar1 + ((ulonglong)uVar1 & 0x3fffffff) * 4 & 0x7fffffff) * 2 + 3;
    iVar7 = func_0x82ba1240(piVar2[1],auStack_d0,uVar10);
    if ((iVar7 == 0) &&
       ((uVar10 = uVar12, (int)uVar12 != (int)uVar11 &&
        (iVar7 = func_0x82ba1240(piVar2[1],auStack_d0,3), iVar7 != 0)))) {
      uVar10 = 3;
    }
  }
  FUN_82efcac0(&local_120,auStack_d0,0x50);
  local_118 = (undefined4)uVar10;
LAB_82dba748:
  local_12c = (undefined4)param_3;
  local_124 = (int)param_5;
  FUN_82efcac0(auStack_150,&local_f0,0x20);
  uVar6 = func_0x82db60f8(auStack_d0,param_2,CONCAT44(local_120,uStack_11c),
                          CONCAT44(local_118,uStack_114),CONCAT44(local_110,uStack_10c),
                          CONCAT44(local_108,uStack_104),CONCAT44(local_100,uStack_fc),
                          CONCAT44(local_f8,uStack_f4));
  func_0x82db3680(uVar5,param_2,uVar6,param_5);
  return uVar5;
}

