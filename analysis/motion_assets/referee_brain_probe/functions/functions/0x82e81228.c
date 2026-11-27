// rea decompile_all
// name: FUN_82e81228
// address: 0x82e81228
// body: available
// range: 0x82e81228-0x82e81727 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1fad15869365f2b8afade26ed2202f9688443486c2303621e3c8da5a86a90038
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82e81724 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_brain_probe/seeds.tsv (sha256 480c2545935a63211de9ff8e92744455f773dbf84825e16df1373d80c178c738: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82e81228(void)

{
  float fVar1;
  float fVar2;
  int iVar3;
  int in_r0;
  int iVar4;
  int iVar5;
  undefined8 *puVar6;
  undefined4 uVar7;
  undefined8 uVar8;
  int iVar9;
  float *pfVar10;
  int *piVar11;
  int iVar12;
  undefined1 in_vs32 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs59 [16];
  undefined1 auVar13 [16];
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined1 local_2d0 [8];
  undefined8 local_2c8;
  undefined1 local_2c0 [8];
  undefined8 local_2b8;
  undefined1 local_2b0 [8];
  undefined8 local_2a8;
  undefined8 local_298;
  undefined1 local_290 [8];
  undefined8 local_288;
  undefined8 local_280;
  undefined8 local_278;
  undefined8 local_268;
  undefined8 local_258;
  float local_250 [6];
  undefined8 local_238;
  undefined8 local_228;
  undefined4 local_220;
  undefined4 local_21c;
  undefined4 local_218;
  undefined8 local_208;
  undefined8 local_1f8;
  undefined4 local_1f0;
  undefined4 local_1ec;
  undefined4 local_1e8;
  undefined8 local_1d8;
  undefined8 local_1c8;
  undefined4 local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined8 local_1a8;
  undefined8 local_198;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined8 local_178;
  undefined8 local_168;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined8 local_148;
  undefined8 local_138;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined8 local_118;
  undefined8 local_108;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined8 local_e8;
  undefined8 local_d8;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined8 local_b8;
  undefined8 local_a8;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  
  iVar4 = FUN_82efc8d4();
  iVar5 = -*(int *)(*(int *)(iVar4 + 4) + 0x76c8);
  iVar9 = iVar5 + 1;
  if ((iVar9 < 0) || (9 < iVar9)) {
    piVar11 = (int *)0x0;
  }
  else {
    piVar11 = *(int **)((iVar5 + 0x60) * 4 + DAT_83574a08);
  }
  iVar5 = (**(code **)(*piVar11 + 8))(piVar11,piVar11[0x169]);
  local_298 = *(undefined8 *)(iVar5 + 0x38);
  iVar5 = (**(code **)(*piVar11 + 8))(piVar11,piVar11[0x165]);
  local_280 = *(undefined8 *)(piVar11 + 0x14);
  local_2a8 = *(undefined8 *)(iVar5 + 0x38);
  local_2c8 = *(undefined8 *)(piVar11 + 0x16);
  auVar13 = altv300_21(in_vs32,in_vs37);
  altv207_13(in_vs32,in_vs43);
  altv207_13(auVar13,in_vs59);
  pfVar10 = (float *)((uint)(local_2d0 + in_r0) & 0xfffffff0);
  *pfVar10 = in_register_000103f0 + in_register_000103d0;
  pfVar10[1] = in_register_000103f4 + in_register_000103d4;
  pfVar10[2] = in_register_000103f8 + in_register_000103d8;
  pfVar10[3] = in_vr63 + in_vr61;
  altv207_13(in_vs32,in_vs42);
  pfVar10 = (float *)((uint)(local_2d0 + in_r0) & 0xfffffff0);
  *pfVar10 = in_register_000103a0 * in_register_000103e0;
  pfVar10[1] = in_register_000103a4 * in_register_000103e0;
  pfVar10[2] = in_register_000103a8 * in_register_000103e0;
  pfVar10[3] = in_vr58 * in_register_000103e0;
  local_278 = local_2c8;
  func_0x82d6bae0(local_2c0,piVar11,local_2c8,iVar5 + 0x30);
  iVar5 = func_0x82b7b3a8(DAT_83574a08,*(undefined4 *)(*(int *)(iVar4 + 4) + 0x2efc));
  local_268 = local_298;
  local_258 = local_2b8;
  local_288 = *(undefined8 *)(iVar5 + 0x288);
  local_250[0] = -1.5707964;
  local_250[1] = 150.0;
  local_250[2] = 50.0;
  local_238 = local_298;
  local_228 = local_2b8;
  local_220 = 0xbf71463a;
  local_21c = 0x43160000;
  local_218 = 0x42480000;
  local_208 = local_298;
  local_1f8 = local_2b8;
  local_1f0 = 0xbea0d97c;
  local_1ec = 0x43160000;
  local_1e8 = 0x42480000;
  local_1d8 = local_298;
  local_1c8 = local_2b8;
  local_1c0 = 0x3ea0d97c;
  local_1bc = 0x43160000;
  local_1b8 = 0x42480000;
  local_1a8 = local_298;
  local_198 = local_2b8;
  local_190 = 0x3f71463a;
  local_18c = 0x43160000;
  local_188 = 0x42480000;
  local_178 = local_2a8;
  local_168 = local_2b8;
  local_160 = 0x3fc90fdb;
  local_15c = 0x43160000;
  local_158 = 0x42480000;
  local_148 = local_2a8;
  local_138 = local_2b8;
  local_130 = 0x400cbe4c;
  local_12c = 0x43160000;
  local_128 = 0x42480000;
  local_118 = local_2a8;
  local_108 = local_2b8;
  local_fc = 0x43160000;
  local_100 = 0x4034f4ac;
  local_f8 = 0x42480000;
  local_e8 = local_2a8;
  local_d8 = local_2b8;
  local_cc = 0x43160000;
  local_d0 = 0x405d2b0b;
  local_c8 = 0x42480000;
  iVar5 = 0;
  local_b8 = local_2a8;
  local_a8 = local_2b8;
  local_9c = 0x43160000;
  local_98 = 0x42480000;
  local_a0 = 0x4082b0b5;
  if (0 < *(int *)(iVar4 + 0xc)) {
    iVar9 = 0;
    pfVar10 = local_250;
    do {
      iVar3 = *(int *)(iVar4 + 8);
      fVar1 = pfVar10[1];
      fVar2 = *pfVar10;
      iVar12 = iVar9 + iVar3;
      *(float *)(iVar9 + iVar3) = DAT_833c80f0 * DAT_8333a044 + *(float *)(iVar9 + iVar3);
      puVar6 = (undefined8 *)
               func_0x82e7ec60((double)fVar2,(double)fVar1,local_2b0,pfVar10 + -8,pfVar10 + -4);
      uVar8 = *puVar6;
      local_2c8 = puVar6[1];
      *(float *)(iVar12 + 0x20) = pfVar10[2];
      *(undefined8 *)(iVar12 + 0x18) = local_2c8;
      *(undefined8 *)(iVar12 + 0x10) = uVar8;
      uVar7 = func_0x82cbbcd8(*(undefined4 *)(iVar4 + 4),iVar12 + 0x10);
      *(undefined4 *)(iVar12 + 0x28) = uVar7;
      uVar7 = func_0x82e80770(&local_280,iVar12 + 0x10,local_290);
      iVar5 = iVar5 + 1;
      *(undefined4 *)(iVar12 + 0x2c) = uVar7;
      iVar9 = iVar9 + 0x40;
      pfVar10 = pfVar10 + 0xc;
    } while (iVar5 < *(int *)(iVar4 + 0xc));
  }
  FUN_82efc924();
  return;
}

