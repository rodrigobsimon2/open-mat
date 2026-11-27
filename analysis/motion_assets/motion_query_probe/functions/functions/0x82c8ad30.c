// rea decompile_all
// name: FUN_82c8ad30
// address: 0x82c8ad30
// body: available
// range: 0x82c8ad30-0x82c8b14b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aab63a7b9ba5a95f68241363faa767dd0eba164c6bb0653ddb9521f5fd2e35f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_query_probe/seeds.tsv (sha256 c63c61d36c683e6376aec40bcf3f5c550e155b5b31f3ad7d8d9c3ebad6bc1c3d: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 *
FUN_82c8ad30(undefined8 param_1,undefined8 param_2,ulonglong param_3,ulonglong param_4,
            undefined8 param_5,ulonglong param_6)

{
  bool bVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  int *piVar6;
  double dVar7;
  undefined4 local_160 [4];
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  float local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  float local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  int local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  
  puVar2 = (undefined4 *)FUN_82efc8f4();
  if ((-1 < (int)DAT_8333a3cc) && ((int)DAT_8333a3cc < 0x2a)) {
    param_3 = (ulonglong)DAT_8333a3cc;
  }
  iVar4 = (int)param_3;
  if (0x29 < iVar4) {
    puVar2[4] = 0;
    puVar2[7] = 0;
    puVar2[2] = 0;
    *puVar2 = 0xffffffff;
    puVar2[1] = 2;
    puVar2[3] = 0xffffffff;
    puVar2[5] = 0;
    puVar2[6] = 0;
    puVar2[8] = 8;
    puVar2[9] = 1;
    puVar2[10] = 0;
    puVar2[0xb] = 0xffffffff;
    puVar2[0xc] = 0;
    puVar2[0xd] = 0;
    puVar2[0xe] = 0;
    puVar2[0xf] = 0xffffffff;
    puVar2[0x10] = 0xffffffff;
    puVar2[0x11] = 0xffffffff;
    puVar2[0x12] = 0;
    puVar2[0x13] = 0;
    return puVar2;
  }
  dVar7 = 0.0;
  local_a0 = 0;
  local_94 = 0;
  local_a8 = 0;
  local_a4 = 0xffffffff;
  local_9c = 0;
  local_90 = 8;
  local_8c = 1;
  local_88 = 0;
  local_84 = 0xffffffff;
  local_80 = 0;
  local_7c = 0;
  local_78 = 0;
  local_b0 = 0xffffffff;
  local_74 = 0xffffffff;
  local_ac = 2;
  local_70 = 0xffffffff;
  local_98 = 0;
  local_6c = 0xffffffff;
  local_68 = 0;
  local_64 = 0;
  if ((param_4 & 0xffffffff) < 4) {
    bVar1 = (int)param_4 != 0;
    if ((param_4 == 1 && bVar1) || (param_4 == 2 && bVar1)) {
      if (iVar4 == 0) {
        param_3 = 0xc;
      }
      else if (iVar4 == 0xb) {
        param_3 = 1;
      }
      local_160[1] = 0x2b66;
      iVar3 = (int)((ulonglong)((longlong)(int)param_3 * 0x30c30c31) >> 0x20);
      local_160[3] = 0x2b68;
      local_160[2] = 0x2b67;
      local_160[0] = 0x2b71;
      local_140 = 0x2b70;
    }
    else {
      if (iVar4 == 0) {
        param_3 = 0xc;
      }
      else if (iVar4 == 0xb) {
        param_3 = 1;
      }
      local_160[1] = 0x2b02;
      local_160[0] = 0x2b0d;
      iVar3 = (int)((ulonglong)((longlong)(int)param_3 * 0x30c30c31) >> 0x20);
      local_160[3] = 0x2b04;
      local_160[2] = 0x2b03;
      local_140 = 0x2b0c;
    }
    local_124 = 0x2b0d;
    local_128 = 0x27d9;
    local_138 = 0x178a;
    iVar4 = (int)param_3;
    local_13c = 0x1772;
    local_120 = 0x2b06;
    local_11c = 0x2b07;
    local_118 = 0x2b08;
    local_110 = 0x2b0a;
    local_12c = 0xffffffff;
    local_134 = 0xffffffff;
    local_114 = 0x2b09;
    local_150 = local_160[2];
    local_14c = local_160[3];
    local_148 = local_160[2];
    local_144 = local_160[3];
    local_130 = local_160[0];
    func_0x82b7fe00(&local_100,&local_b0,
                    *(undefined4 *)
                     ((int)local_160 +
                     (int)((param_3 + ((longlong)(iVar3 >> 2) +
                                      (ulonglong)((uint)(iVar3 >> 2) >> 0x1f)) * -0x15 & 0xffffffff)
                          << 2)));
  }
  piVar6 = (int *)param_2;
  iVar3 = (**(code **)(*piVar6 + 0xbc))(param_2);
  if (iVar4 == 10) {
    iVar4 = func_0x82ba1090(param_2);
    if ((iVar4 == 1) && ((piVar6[0xc85] & 1U) != 0)) {
      iVar3 = piVar6[0x199];
    }
  }
  else if (((0x10 < iVar4) && (iVar4 < 0x13)) && (piVar6[0xc85] != 2)) goto LAB_82c8affc;
  if (-1 < iVar3) {
    if (iVar3 < 10) {
      piVar6 = *(int **)((iVar3 + 0x5f) * 4 + DAT_83574a08);
    }
    else {
      piVar6 = (int *)0x0;
    }
    iVar4 = (**(code **)(*piVar6 + 0x180))(piVar6);
    if (iVar4 != 0) {
      local_98 = (**(code **)(*piVar6 + 0x180))(piVar6);
    }
  }
LAB_82c8affc:
  if ((param_6 & 0xffffffff) == 0) {
    FUN_82efcac0(puVar2,&local_b0,0x50);
  }
  else {
    local_f0 = (float)dVar7;
    local_e4 = (float)dVar7;
    local_100 = 0;
    local_fc = 0;
    local_f8 = 0;
    local_f4 = 0xffffffff;
    local_ec = 0;
    local_e8 = 0;
    local_e0 = 8;
    local_dc = 1;
    local_d8 = 0;
    local_d4 = 0xffffffff;
    local_d0 = 0;
    local_cc = 0;
    local_c8 = 0;
    local_c4 = 0xffffffff;
    local_c0 = 0xffffffff;
    local_bc = 0xffffffff;
    local_b8 = 0;
    local_b4 = 0;
    if (*(char *)((int)param_6 + 0x29) == '_') {
      puVar5 = (undefined4 *)func_0x82b9a5b0();
    }
    else {
      puVar5 = (undefined4 *)func_0x8223c4f8(param_6 + 0x24);
    }
    func_0x82c21c10(local_160,&local_100,*puVar5);
    local_c4 = 0xffffffff;
    if (local_ac == 2) {
      local_c4 = local_b0;
    }
    local_e8 = local_98;
    FUN_82efcac0(puVar2,&local_100,0x50);
  }
  return puVar2;
}

