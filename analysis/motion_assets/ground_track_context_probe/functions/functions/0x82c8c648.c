// rea decompile_all
// name: FUN_82c8c648
// address: 0x82c8c648
// body: available
// range: 0x82c8c648-0x82c8cb4f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 55b13a24a84821d22f5db527c11e05cd6f3d625450028d76530897ce56515bba
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_track_context_probe/seeds.tsv (sha256 27ed2b4bac2d51cdeb7d3f7e745eb789b4cea4fba82b09f02b30b6027ec6fb7f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82c8c648(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  short sVar1;
  float fVar2;
  undefined4 *puVar5;
  undefined8 uVar3;
  int iVar6;
  int *piVar7;
  longlong lVar4;
  int iVar8;
  int *piVar9;
  uint uVar10;
  bool bVar11;
  int local_b0 [2];
  longlong local_a8;
  int local_a0 [4];
  undefined1 auStack_90 [4];
  int local_8c;
  uint local_88;
  float local_74;
  undefined4 local_68;
  
  puVar5 = (undefined4 *)FUN_82efc900();
  FUN_82efcac0(auStack_90,param_3,0x50);
  if (local_8c == 3) {
    uVar3 = func_0x82b9c7e8(param_2,auStack_90);
    iVar6 = func_0x82b97330(param_2,uVar3);
  }
  else {
    uVar3 = func_0x82b994e8();
    iVar6 = func_0x82b99578(param_2,uVar3);
  }
  piVar9 = (int *)param_2;
  if ((iVar6 != 0) && ((*(short *)(iVar6 + 4) == 4 || (*(short *)(iVar6 + 4) == 0x195)))) {
    bVar11 = true;
    iVar6 = (**(code **)(*piVar9 + 0xbc))(param_2);
    if ((iVar6 < 0) || (9 < iVar6)) {
      piVar7 = (int *)0x0;
    }
    else {
      piVar7 = *(int **)((iVar6 + 0x5f) * 4 + DAT_83574a08);
    }
    if (piVar7[0x3de] == 0) {
      bVar11 = piVar7[0x3dc] != 1;
    }
    else {
      iVar6 = (**(code **)(*piVar7 + 0x180))();
      if (iVar6 != 0) {
        bVar11 = false;
      }
    }
    iVar6 = (**(code **)(*piVar9 + 0x180))(param_2);
    if (iVar6 != 0) {
      bVar11 = (bool)(bVar11 ^ 1);
    }
    local_88 = (uint)!bVar11;
    lVar4 = func_0x82b9d0f0(param_2,auStack_90,0,0);
    local_88 = -(uint)(lVar4 != 0) & local_88;
  }
  if (local_8c == 2) {
    func_0x82b9cb50(local_b0,param_2,auStack_90,0,0);
    func_0x8223a598(&local_a8,0xffffffff82135178);
    if (local_b0[0] == local_a8._0_4_) {
      puVar5[2] = 0;
      puVar5[5] = 0;
      puVar5[6] = 0;
      *puVar5 = 0xffffffff;
      puVar5[1] = 2;
      puVar5[3] = 0xffffffff;
      puVar5[4] = 0;
      puVar5[8] = 8;
      puVar5[7] = 0;
      puVar5[9] = 1;
      puVar5[10] = 0;
      puVar5[0xb] = 0xffffffff;
      puVar5[0xc] = 0;
      puVar5[0xd] = 0;
      puVar5[0xe] = 0;
      puVar5[0xf] = 0xffffffff;
      puVar5[0x10] = 0xffffffff;
      puVar5[0x11] = 0xffffffff;
      puVar5[0x12] = 0;
      puVar5[0x13] = 0;
      return puVar5;
    }
  }
  if (piVar9[0x154b] != 0) {
    func_0x82d86b00(piVar9[0x154b],auStack_90);
  }
  piVar9[0x1583] = piVar9[0x10a7];
  if (((DAT_83574a08 == 0) || (iVar6 = (**(code **)(*piVar9 + 0xbc))(param_2), iVar6 < 0)) ||
     (9 < iVar6)) {
    iVar6 = 0;
  }
  else {
    iVar6 = *(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
  }
  if ((((iVar6 != 0) && (iVar6 = func_0x82c639f8(), iVar6 != 0)) &&
      (iVar6 = func_0x822c1278(param_2,auStack_90), iVar6 != 0)) &&
     (((sVar1 = *(short *)(iVar6 + 4), sVar1 == 4 || (sVar1 == 0x195)) ||
      (((sVar1 == 3 && (*(short *)(iVar6 + 6) != 0x12)) ||
       ((((*(short *)(iVar6 + 8) == 0x1fe || (*(short *)(iVar6 + 10) == 0x25f)) ||
         (*(short *)(iVar6 + 10) == 0x26b)) || (*(short *)(iVar6 + 8) == 0x206)))))))) {
    piVar9[0xc69] = 1;
  }
  iVar6 = 0;
  if (((piVar9[0xb23] == 0) || (piVar9[0x3f2] != 0)) &&
     ((iVar8 = func_0x82ba53c0(param_2), iVar8 != 0 &&
      (((*(int *)(iVar8 + 0x580) != 0 || (*(int *)(iVar8 + 0x57c) != 0)) || (piVar9[0x14ae] != 0))))
     )) {
    if ((((piVar9[0x14ae] == 0) || (*(char *)((int)piVar9 + 0x52c2) == '\x7f')) ||
        (DAT_83577c10 == 0)) ||
       (func_0x82efbc50(local_a0,DAT_83577c10,auStack_90,param_2), local_a0[0] < 0)) {
      iVar8 = func_0x82b9c8a8(param_2,auStack_90);
      if ((iVar8 == 0) || (*(byte *)(iVar8 + 0x4c) == 0)) goto LAB_82c8ca5c;
      uVar10 = (uint)*(byte *)(iVar8 + 0x4c);
    }
    else {
      uVar10 = *(char *)((int)piVar9 + 0x52c2) + local_a0[0];
    }
    local_a8 = (longlong)(int)uVar10;
    fVar2 = (float)local_a8;
    if ((0.0 < fVar2) && (local_68 = 6, local_74 = fVar2, piVar9[0x1457] != 0)) {
      iVar6 = 1;
    }
  }
LAB_82c8ca5c:
  piVar9[0xe40] = iVar6;
  if (iVar6 == 0) {
    piVar9[0xe41] = 1;
  }
  else {
    piVar9[0xe41] = piVar9[0xe41] + 1;
  }
  iVar8 = func_0x822c2840(param_2);
  iVar6 = DAT_8344ac98;
  if (((((iVar8 != 0) && (sVar1 = *(short *)(iVar8 + 2), sVar1 != 6)) && (sVar1 != 7)) &&
      ((((sVar1 != 8 && (sVar1 != 9)) && ((sVar1 != 5 && ((sVar1 != 0xe && (sVar1 != 0xf)))))) &&
       (DAT_83574a08 != 0)))) &&
     (((*(int *)(DAT_83574a08 + 0x2e8) != 2 && (*(int *)(DAT_83574a08 + 0x2e8) != 3)) &&
      (DAT_8344ac98 != 0)))) {
    func_0x82b8c638(DAT_8344ac98);
    func_0x8324bda4(iVar6);
    *(undefined4 *)(iVar6 + 0x4e08) = 0;
    *(undefined4 *)(iVar6 + 0x1c) = 0;
    func_0x8324bdb4(iVar6);
    func_0x8324bda4(iVar6);
    *(undefined4 *)(iVar6 + 0x4e0c) = 0;
    *(undefined4 *)(iVar6 + 0x1c) = 0;
    func_0x8324bdb4(iVar6);
  }
  FUN_82efcac0(puVar5,auStack_90,0x50);
  return puVar5;
}

