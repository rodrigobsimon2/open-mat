// rea decompile_all
// name: FUN_82243608
// address: 0x82243608
// body: available
// range: 0x82243608-0x8224388f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2d308e1c7b56ac4cd27de0408ed53b2f7c84a133ae45e7aa769dbfd9dfac6433
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x822436e0 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x8224388c to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/yanm_flag2000_probe/seeds.tsv (sha256 0f90c465ee22712ed1375465c4efe5d4bab174a8d256d89a089395583f1abce3: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82243608(undefined8 param_1,uint *param_2,ulonglong param_3,longlong param_4)

{
  uint uVar1;
  uint uVar2;
  float fVar3;
  undefined4 *puVar4;
  float *pfVar5;
  int iVar6;
  int in_r0;
  undefined8 *puVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  longlong lVar10;
  undefined1 in_vs32 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  float in_register_00010350;
  float in_register_00010354;
  float in_register_00010358;
  float in_vr53;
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
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  undefined8 local_80;
  undefined8 local_78;
  float local_70;
  float fStack_6c;
  float local_68;
  float fStack_64;
  undefined8 local_60;
  undefined8 local_58;
  undefined1 local_50 [16];
  float local_40 [16];
  
  FUN_82efc904();
  uVar1 = *param_2;
  uVar2 = param_2[1];
  altv207_13(in_vs32,in_vs41);
  puVar4 = (undefined4 *)((uint)(local_50 + in_r0) & 0xfffffff0);
  *puVar4 = in_register_000103f0;
  puVar4[1] = in_register_000103f4;
  puVar4[2] = in_register_000103f8;
  puVar4[3] = in_vr63;
  lVar10 = (param_3 & 0x3fffffff) * 4 + (ulonglong)uVar1;
  puVar4 = (undefined4 *)((int)&local_70 + in_r0 & 0xfffffff0);
  *puVar4 = in_register_000103f0;
  puVar4[1] = in_register_000103f4;
  puVar4[2] = in_register_000103f8;
  puVar4[3] = in_vr63;
  puVar4 = (undefined4 *)((int)&local_80 + in_r0 & 0xfffffff0);
  *puVar4 = in_register_000103f0;
  puVar4[1] = in_register_000103f4;
  puVar4[2] = in_register_000103f8;
  puVar4[3] = in_vr63;
  puVar4 = (undefined4 *)((int)&local_60 + in_r0 & 0xfffffff0);
  *puVar4 = in_register_000103f0;
  puVar4[1] = in_register_000103f4;
  puVar4[2] = in_register_000103f8;
  puVar4[3] = in_vr63;
  func_0x8223edc8(&local_70,lVar10);
  iVar6 = (int)param_3;
  if (iVar6 + 1 < (int)uVar2) {
    func_0x8223edc8(&local_80,lVar10 + 4);
    uVar8 = CONCAT44(local_68,fStack_64);
    uVar9 = CONCAT44(local_70,fStack_6c);
  }
  else {
    uVar9 = CONCAT44(local_70,fStack_6c);
    uVar8 = CONCAT44(local_68,fStack_64);
    local_80 = uVar9;
    local_78 = uVar8;
  }
  puVar7 = (undefined8 *)param_4;
  if (iVar6 != 0) {
    if (0 < iVar6) {
      func_0x8223edc8(local_50,lVar10 + -4);
    }
    uVar9 = local_80;
    uVar8 = local_78;
    if ((int)(param_3 + 2) < (int)uVar2) {
      func_0x8223edc8(&local_60,(param_3 + 2 & 0x3fffffff) * 4 + (ulonglong)uVar1);
      uVar9 = local_60;
      uVar8 = local_58;
    }
    local_58 = uVar8;
    local_60 = uVar9;
    altv207_13(in_vs32,in_vs43);
    altv207_13(in_vs32,in_vs42);
    fVar3 = in_register_000103a0 * in_register_000103b0 +
            in_register_000103a4 * in_register_000103b4 +
            in_register_000103a8 * in_register_000103b8 + in_vr58 * in_vr59;
    pfVar5 = (float *)((int)local_40 + in_r0 & 0xfffffff0);
    *pfVar5 = fVar3;
    pfVar5[1] = fVar3;
    pfVar5[2] = fVar3;
    pfVar5[3] = fVar3;
    if (local_40[0] < 0.0) {
      local_70 = -local_70;
      fStack_6c = -fStack_6c;
      local_68 = -local_68;
      fStack_64 = -fStack_64;
    }
    altv207_13(in_vs32,in_vs43);
    altv207_13(in_vs32,in_vs42);
    fVar3 = in_register_00010370 * in_register_00010380 +
            in_register_00010374 * in_register_00010384 +
            in_register_00010378 * in_register_00010388 + in_vr55 * in_vr56;
    pfVar5 = (float *)((int)local_40 + in_r0 & 0xfffffff0);
    *pfVar5 = fVar3;
    pfVar5[1] = fVar3;
    pfVar5[2] = fVar3;
    pfVar5[3] = fVar3;
    if (local_40[0] < 0.0) {
      local_80 = CONCAT44(-local_80._0_4_,-local_80._4_4_);
      local_78 = CONCAT44(-local_78._0_4_,-local_78._4_4_);
    }
    altv207_13(in_vs32,in_vs43);
    altv207_13(in_vs32,in_vs42);
    fVar3 = in_register_00010350 * in_register_00010340 +
            in_register_00010354 * in_register_00010344 +
            in_register_00010358 * in_register_00010348 + in_vr53 * in_vr52;
    pfVar5 = (float *)((int)local_40 + in_r0 & 0xfffffff0);
    *pfVar5 = fVar3;
    pfVar5[1] = fVar3;
    pfVar5[2] = fVar3;
    pfVar5[3] = fVar3;
    if (local_40[0] < 0.0) {
      local_60 = CONCAT44(-local_60._0_4_,-local_60._4_4_);
      local_58 = CONCAT44(-local_58._0_4_,-local_58._4_4_);
    }
    func_0x827a4580(param_4,local_50,&local_70,&local_80);
    func_0x827a4580(param_4 + 0x10,&local_70,&local_80,&local_60);
    puVar7[4] = CONCAT44(local_70,fStack_6c);
    puVar7[5] = CONCAT44(local_68,fStack_64);
    puVar7[6] = local_80;
    puVar7[7] = local_78;
    FUN_82efc954();
    return;
  }
  *puVar7 = uVar9;
  puVar7[1] = uVar8;
  puVar7[2] = local_80;
  puVar7[3] = local_78;
  puVar7[4] = uVar9;
  puVar7[5] = uVar8;
  puVar7[6] = local_80;
  puVar7[7] = local_78;
  FUN_82efc954();
  return;
}

