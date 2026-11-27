// rea decompile_all
// name: FUN_82e42468
// address: 0x82e42468
// body: available
// range: 0x82e42468-0x82e42997 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82e42468(undefined8 param_1,int param_2,int param_3,undefined4 param_4)

{
  undefined4 *puVar3;
  int iVar4;
  short sVar9;
  int iVar5;
  longlong lVar1;
  undefined8 uVar2;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  undefined8 uVar10;
  int iVar11;
  int *piVar12;
  undefined8 uVar13;
  undefined1 auStack_100 [36];
  int local_dc;
  undefined4 *local_cc;
  undefined1 auStack_c0 [16];
  undefined8 local_b0;
  undefined8 local_a8;
  undefined8 local_a0;
  undefined8 local_98;
  undefined8 local_90;
  undefined8 local_88;
  undefined1 auStack_80 [128];
  
  puVar3 = (undefined4 *)FUN_82efc8f4();
  iVar4 = (**(code **)(**(int **)(param_2 + 4) + 0xbc))();
  piVar12 = (int *)0x0;
  if ((iVar4 < 0) || (9 < iVar4)) {
    iVar4 = 0;
  }
  else {
    iVar4 = *(int *)((iVar4 + 0x5f) * 4 + DAT_83574a08);
  }
  puVar3[2] = 0;
  puVar3[5] = 0;
  puVar3[6] = 0;
  *puVar3 = 0xffffffff;
  puVar3[3] = 0xffffffff;
  uVar13 = 0;
  puVar3[1] = 2;
  puVar3[4] = 0;
  puVar3[8] = 8;
  puVar3[7] = 0;
  puVar3[9] = 1;
  puVar3[10] = 0;
  puVar3[0xb] = 0xffffffff;
  puVar3[0xc] = 0;
  puVar3[0xd] = 0;
  puVar3[0xe] = 0;
  puVar3[0xf] = 0xffffffff;
  puVar3[0x10] = 0xffffffff;
  puVar3[0x11] = 0xffffffff;
  puVar3[0x12] = 0;
  puVar3[0x13] = 0;
  if (iVar4 == 0) {
    iVar11 = 0;
  }
  else {
    iVar5 = func_0x82ba4bd8(iVar4);
    if ((((iVar5 == 0) || (*(int *)(iVar5 + 0x580) != 0)) || (*(int *)(iVar5 + 0x57c) != 0)) ||
       (iVar11 = 1, *(int *)(iVar5 + 0x88) != 0)) {
      iVar11 = 0;
    }
    if ((*(int *)(iVar4 + 0x3084) != -1) && (iVar11 == 0)) {
      lVar1 = (ulonglong)*(uint *)(*(int *)(param_2 + 4) + 0x6ee4) + 0x330;
      iVar4 = func_0x82ba1240(*(int *)(param_2 + 4),lVar1,0x14);
      if (iVar4 != 0) {
        FUN_82efcac0(puVar3,lVar1,0x50);
        puVar3[2] = 0x14;
        puVar3[3] = *(undefined4 *)(*(int *)(param_2 + 4) + 0x664);
        uVar8 = func_0x82b9a478(*(undefined4 *)(param_2 + 4),0);
        puVar3[5] = uVar8;
        puVar3[6] = param_4;
      }
      iVar4 = *(int *)(*(int *)(param_2 + 4) + 0x664);
      if (((-1 < iVar4) && (iVar4 < 2)) &&
         (iVar4 = *(int *)((iVar4 + 1) * 4 + DAT_83574a68), iVar4 != 0)) {
        func_0x82bb59f8(iVar4,0x14,0);
      }
      iVar4 = (**(code **)(**(int **)(param_2 + 4) + 0xbc))();
      if (iVar4 < 0) {
        return puVar3;
      }
      if (1 < iVar4) {
        return puVar3;
      }
      iVar4 = *(int *)((iVar4 + 1) * 4 + DAT_83574a68);
      if (iVar4 == 0) {
        return puVar3;
      }
      func_0x82bb59f8(iVar4,0x14,0);
      return puVar3;
    }
  }
  if ((*(int *)(*(int *)(param_2 + 4) + 0x3994) == 0) ||
     (((((sVar9 = func_0x82c5d490(), sVar9 != 4 && (sVar9 != 0xb)) && (sVar9 != 0xc)) &&
       ((sVar9 != 0xd && (sVar9 != 0xe)))) || (param_3 != 3)))) {
    FUN_82efcac0(puVar3,(ulonglong)*(uint *)(*(int *)(param_2 + 4) + 0x6ee4) + 0x330,0x50);
    puVar3[2] = 0;
    puVar3[3] = *(undefined4 *)(*(int *)(param_2 + 4) + 0x664);
    uVar8 = func_0x82b9a478(*(undefined4 *)(param_2 + 4),0);
    puVar3[5] = uVar8;
    puVar3[6] = param_4;
    goto LAB_82e428b0;
  }
  iVar5 = (**(code **)(**(int **)(param_2 + 4) + 0xbc))();
  if ((-1 < iVar5) && (iVar5 < 10)) {
    piVar12 = *(int **)((iVar5 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar5 = func_0x82b994e8(*(int *)(param_2 + 4),
                          (ulonglong)*(uint *)(*(int *)(param_2 + 4) + 0x6ee4) + 0x330);
  if ((iVar5 != 0) && (*(int *)(iVar5 + 0x14) != 0)) {
    lVar1 = func_0x82ba4bd8(piVar12);
    uVar2 = func_0x82b9c968(piVar12,lVar1 + 0x330);
    iVar6 = func_0x82efa258();
    if (iVar6 == 0) {
      iVar6 = func_0x82efa278(uVar2);
      if (iVar6 != 0) {
        uVar8 = *(undefined4 *)(param_2 + 4);
        if ((*(uint *)(*(int *)(iVar5 + 0x14) + 0x1c) & 0x100) == 0) {
          uVar10 = 0xffffffff82151ad0;
        }
        else {
          uVar10 = 0xffffffff82151acc;
        }
        goto LAB_82e427c0;
      }
    }
    else {
      uVar8 = *(undefined4 *)(param_2 + 4);
      if ((*(uint *)(*(int *)(iVar5 + 0x14) + 0x1c) & 0x100) == 0) {
        uVar10 = 0xffffffff82151ad4;
      }
      else {
        uVar10 = 0xffffffff82013094;
      }
LAB_82e427c0:
      uVar10 = func_0x82d864d8(&local_b0,uVar8,uVar10);
      FUN_82efcac0(puVar3,uVar10,0x50);
    }
    uVar7 = (**(code **)(*piVar12 + 0x17c))(piVar12);
    func_0x82b9cb50(auStack_c0,*(undefined4 *)(param_2 + 4),puVar3,0,0);
    iVar5 = func_0x82c1e8e0(auStack_c0);
    if (iVar5 == 0) {
      iVar5 = func_0x82efa230(uVar2);
      if (iVar5 != 0) {
        puVar3[2] = 1;
      }
      if (uVar7 != 0) {
        puVar3[2] = puVar3[2] ^ 1;
      }
    }
    else {
      uVar7 = (uint)LZCOUNT(uVar7) >> 5;
    }
    puVar3[3] = *(undefined4 *)(*(int *)(param_2 + 4) + 0x664);
    uVar8 = func_0x82b9a478(*(undefined4 *)(param_2 + 4),0);
    puVar3[5] = uVar8;
    puVar3[6] = uVar7;
  }
  func_0x82904660(puVar3);
LAB_82e428b0:
  *(uint *)(*(int *)(param_2 + 4) + 0x3d24) = (uint)(param_3 == 3);
  *(int *)(*(int *)(param_2 + 4) + 0x3d28) = iVar11;
  func_0x828d5820(*(undefined4 *)(param_2 + 4),0x15);
  if (iVar4 != 0) {
    func_0x828d5820(iVar4,0x15);
  }
  iVar4 = *(int *)(param_2 + 4);
  FUN_82efcac0(&local_b0,(ulonglong)*(uint *)(iVar4 + 0x6ee4) + 0x330,0x50);
  uVar2 = func_0x82c8be68(iVar4);
  FUN_82efcac0(auStack_100,auStack_80,0x20);
  local_dc = param_3;
  local_cc = puVar3;
  func_0x82cf9508(uVar13,uVar2,iVar4,local_b0,local_a8,local_a0,local_98,local_90,local_88);
  func_0x82ea0318(*(undefined4 *)(param_2 + 4),1);
  func_0x82d77258(*(undefined4 *)(param_2 + 4));
  if (DAT_833dfa84 != 0) {
    FUN_827d26f8(DAT_833dfa84,0x10e6704,3);
  }
  return puVar3;
}

