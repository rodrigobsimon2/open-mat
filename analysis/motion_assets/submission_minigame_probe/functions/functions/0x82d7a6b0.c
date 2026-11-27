// rea decompile_all
// name: FUN_82d7a6b0
// address: 0x82d7a6b0
// body: available
// range: 0x82d7a6b0-0x82d7a9e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 681294ed3f6a79f7ff3c7bb5e395d5f4217630a6c8e367528cca2b6a5cafe2c3
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_minigame_probe/seeds.tsv (sha256 7bbb13b22fa1bd96b9b75c6f1125c9d2ba8c10dd9418b042ec02c667af2075bc: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d7a6b0(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  char cVar6;
  int iVar5;
  ulonglong uVar7;
  ulonglong uVar8;
  double dVar9;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  float local_180;
  undefined4 local_17c;
  undefined4 local_178;
  float local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  float local_130;
  undefined4 local_12c;
  undefined4 local_128;
  float local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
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
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  float local_90;
  undefined4 local_8c;
  undefined4 local_88;
  float local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  
  iVar2 = FUN_82efc8f8();
  uVar7 = 0xffffffffffffffff;
  if (*(int *)(iVar2 + 0x6c60) == -1) {
    uVar1 = *(uint *)(iVar2 + 0x2ee4);
    uVar8 = (ulonglong)uVar1;
    if ((*(int *)(iVar2 + 0x6c38) != 0) &&
       (iVar3 = func_0x82c5c9f8(iVar2,*(undefined4 *)(iVar2 + 0x664),1), iVar3 != 0)) {
      uVar7 = (ulonglong)*(uint *)(iVar3 + 0x664);
      uVar8 = uVar7;
    }
    local_e4 = 0xffffffff;
    local_c4 = 0xffffffff;
    local_b4 = 0xffffffff;
    local_f0 = 0;
    local_ec = 0;
    dVar9 = 0.0;
    local_e8 = 0;
    local_e0 = 0;
    local_dc = 0;
    local_d4 = 0;
    local_d8 = 0;
    local_d0 = 8;
    local_cc = 1;
    local_c8 = 0;
    local_c0 = 0;
    local_bc = 0;
    local_b8 = 0;
    local_b0 = 0xffffffff;
    local_ac = 0xffffffff;
    local_a8 = 0;
    local_a4 = 0;
    func_0x82c64728(iVar2,1,&local_f0);
    iVar3 = (int)uVar8;
    if (*(int *)(iVar2 + 0x2ee4) != iVar3) {
      func_0x82c5e408(iVar2,uVar8);
      if ((iVar3 < 0) || (9 < iVar3)) {
        uVar4 = 0;
      }
      else {
        uVar4 = *(undefined4 *)((int)((uVar8 + 0x5f & 0xffffffff) << 2) + DAT_83574a08);
      }
      func_0x82c5e408(uVar4,*(undefined4 *)(iVar2 + 0x664));
    }
    iVar3 = iVar2 + 0x60dc;
    cVar6 = func_0x82904660(iVar3);
    if (cVar6 == '\0') {
      local_130 = (float)dVar9;
      local_124 = (float)dVar9;
      local_140 = 0;
      local_13c = 2;
      local_138 = 0;
      local_134 = 0xffffffff;
      local_12c = 0;
      local_128 = 0;
      local_120 = 8;
      local_11c = 1;
      local_118 = 0;
      local_114 = 0xffffffff;
      local_110 = 0;
      local_10c = 0;
      local_108 = 0;
      local_104 = 0xffffffff;
      local_100 = 0xffffffff;
      local_fc = 0xffffffff;
      local_f8 = 0;
      local_f4 = 0;
      func_0x82ba8618(dVar9,iVar2,&local_140);
      iVar2 = (int)uVar7;
      if (iVar2 == -1) {
        return;
      }
      if (iVar2 < 0) {
        return;
      }
      if (9 < iVar2) {
        return;
      }
      iVar2 = *(int *)((int)((uVar7 + 0x5f & 0xffffffff) << 2) + DAT_83574a08);
      if (iVar2 == 0) {
        return;
      }
      local_90 = (float)dVar9;
      local_a0 = 0;
      local_84 = (float)dVar9;
      local_9c = 2;
      local_98 = 0;
      local_94 = 0xffffffff;
      local_8c = 0;
      local_88 = 0;
      local_80 = 8;
      local_7c = 1;
      local_78 = 0;
      local_74 = 0xffffffff;
      local_70 = 0;
      local_6c = 0;
      local_68 = 0;
      local_64 = 0xffffffff;
      local_60 = 0xffffffff;
      local_5c = 0xffffffff;
      local_58 = 0;
      local_54 = 0;
      func_0x82ba8618(dVar9,iVar2,&local_a0);
      return;
    }
    func_0x822c1278(iVar2,iVar3);
    iVar5 = func_0x82b6dfa8();
    if ((iVar5 != 0) &&
       (*(undefined4 *)(iVar2 + 0x3040) = *(undefined4 *)(iVar2 + 0x612c),
       *(int *)(iVar2 + 0x6c30) != 0)) {
      func_0x8223a178(0x400921fb60000000,*(undefined4 *)(iVar2 + 0x6ee4));
      *(undefined4 *)(iVar2 + 0x6c30) = 0;
    }
    func_0x82ba8618(dVar9,iVar2,iVar3);
    local_180 = (float)dVar9;
    local_174 = (float)dVar9;
  }
  else {
    local_180 = 0.0;
    local_174 = 0.0;
  }
  local_16c = 1;
  local_170 = 8;
  local_18c = 2;
  local_190 = 0xffffffff;
  local_184 = 0xffffffff;
  local_164 = 0xffffffff;
  local_188 = 0;
  local_17c = 0;
  local_178 = 0;
  local_168 = 0;
  local_160 = 0;
  local_15c = 0;
  local_158 = 0;
  local_154 = 0xffffffff;
  local_150 = 0xffffffff;
  local_14c = 0xffffffff;
  local_148 = 0;
  local_144 = 0;
  func_0x82b961a8(iVar2,&local_190,0);
  return;
}

