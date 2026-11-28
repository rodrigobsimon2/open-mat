// rea decompile_all
// name: FUN_82e81228
// address: 0x82e81228
// body: available
// range: 0x82e81228-0x82e81727 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1ae2e2a436242ab18b6ded52df4233eaa20c095efc9b6a5f85c32fe8576f7042
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82e81724 to 0x82efc924 FUN_82efc924 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_path_probe/seeds.tsv (sha256 ec1ee93677d0c369ac4362cc26ac693d54a960618626f65cdbf8750286a84b3a: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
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
  undefined1 auStack_2d0 [8];
  undefined8 uStack_2c8;
  undefined1 auStack_2c0 [8];
  undefined8 uStack_2b8;
  undefined1 auStack_2b0 [8];
  undefined8 uStack_2a8;
  undefined8 uStack_298;
  undefined1 auStack_290 [8];
  undefined8 uStack_288;
  undefined8 uStack_280;
  undefined8 uStack_278;
  undefined8 uStack_268;
  undefined8 uStack_258;
  float afStack_250 [6];
  undefined8 uStack_238;
  undefined8 uStack_228;
  undefined4 uStack_220;
  undefined4 uStack_21c;
  undefined4 uStack_218;
  undefined8 uStack_208;
  undefined8 uStack_1f8;
  undefined4 uStack_1f0;
  undefined4 uStack_1ec;
  undefined4 uStack_1e8;
  undefined8 uStack_1d8;
  undefined8 uStack_1c8;
  undefined4 uStack_1c0;
  undefined4 uStack_1bc;
  undefined4 uStack_1b8;
  undefined8 uStack_1a8;
  undefined8 uStack_198;
  undefined4 uStack_190;
  undefined4 uStack_18c;
  undefined4 uStack_188;
  undefined8 uStack_178;
  undefined8 uStack_168;
  undefined4 uStack_160;
  undefined4 uStack_15c;
  undefined4 uStack_158;
  undefined8 uStack_148;
  undefined8 uStack_138;
  undefined4 uStack_130;
  undefined4 uStack_12c;
  undefined4 uStack_128;
  undefined8 uStack_118;
  undefined8 uStack_108;
  undefined4 uStack_100;
  undefined4 uStack_fc;
  undefined4 uStack_f8;
  undefined8 uStack_e8;
  undefined8 uStack_d8;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  undefined4 uStack_c8;
  undefined8 uStack_b8;
  undefined8 uStack_a8;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  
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
  uStack_298 = *(undefined8 *)(iVar5 + 0x38);
  iVar5 = (**(code **)(*piVar11 + 8))(piVar11,piVar11[0x165]);
  uStack_280 = *(undefined8 *)(piVar11 + 0x14);
  uStack_2a8 = *(undefined8 *)(iVar5 + 0x38);
  uStack_2c8 = *(undefined8 *)(piVar11 + 0x16);
  auVar13 = altv300_21(in_vs32,in_vs37);
  altv207_13(in_vs32,in_vs43);
  altv207_13(auVar13,in_vs59);
  pfVar10 = (float *)((uint)(auStack_2d0 + in_r0) & 0xfffffff0);
  *pfVar10 = in_register_000103f0 + in_register_000103d0;
  pfVar10[1] = in_register_000103f4 + in_register_000103d4;
  pfVar10[2] = in_register_000103f8 + in_register_000103d8;
  pfVar10[3] = in_vr63 + in_vr61;
  altv207_13(in_vs32,in_vs42);
  pfVar10 = (float *)((uint)(auStack_2d0 + in_r0) & 0xfffffff0);
  *pfVar10 = in_register_000103a0 * in_register_000103e0;
  pfVar10[1] = in_register_000103a4 * in_register_000103e0;
  pfVar10[2] = in_register_000103a8 * in_register_000103e0;
  pfVar10[3] = in_vr58 * in_register_000103e0;
  uStack_278 = uStack_2c8;
  func_0x82d6bae0(auStack_2c0,piVar11,uStack_2c8,iVar5 + 0x30);
  iVar5 = func_0x82b7b3a8(DAT_83574a08,*(undefined4 *)(*(int *)(iVar4 + 4) + 0x2efc));
  uStack_268 = uStack_298;
  uStack_258 = uStack_2b8;
  uStack_288 = *(undefined8 *)(iVar5 + 0x288);
  afStack_250[0] = -1.5707964;
  afStack_250[1] = 150.0;
  afStack_250[2] = 50.0;
  uStack_238 = uStack_298;
  uStack_228 = uStack_2b8;
  uStack_220 = 0xbf71463a;
  uStack_21c = 0x43160000;
  uStack_218 = 0x42480000;
  uStack_208 = uStack_298;
  uStack_1f8 = uStack_2b8;
  uStack_1f0 = 0xbea0d97c;
  uStack_1ec = 0x43160000;
  uStack_1e8 = 0x42480000;
  uStack_1d8 = uStack_298;
  uStack_1c8 = uStack_2b8;
  uStack_1c0 = 0x3ea0d97c;
  uStack_1bc = 0x43160000;
  uStack_1b8 = 0x42480000;
  uStack_1a8 = uStack_298;
  uStack_198 = uStack_2b8;
  uStack_190 = 0x3f71463a;
  uStack_18c = 0x43160000;
  uStack_188 = 0x42480000;
  uStack_178 = uStack_2a8;
  uStack_168 = uStack_2b8;
  uStack_160 = 0x3fc90fdb;
  uStack_15c = 0x43160000;
  uStack_158 = 0x42480000;
  uStack_148 = uStack_2a8;
  uStack_138 = uStack_2b8;
  uStack_130 = 0x400cbe4c;
  uStack_12c = 0x43160000;
  uStack_128 = 0x42480000;
  uStack_118 = uStack_2a8;
  uStack_108 = uStack_2b8;
  uStack_fc = 0x43160000;
  uStack_100 = 0x4034f4ac;
  uStack_f8 = 0x42480000;
  uStack_e8 = uStack_2a8;
  uStack_d8 = uStack_2b8;
  uStack_cc = 0x43160000;
  uStack_d0 = 0x405d2b0b;
  uStack_c8 = 0x42480000;
  iVar5 = 0;
  uStack_b8 = uStack_2a8;
  uStack_a8 = uStack_2b8;
  uStack_9c = 0x43160000;
  uStack_98 = 0x42480000;
  uStack_a0 = 0x4082b0b5;
  if (0 < *(int *)(iVar4 + 0xc)) {
    iVar9 = 0;
    pfVar10 = afStack_250;
    do {
      iVar3 = *(int *)(iVar4 + 8);
      fVar1 = pfVar10[1];
      fVar2 = *pfVar10;
      iVar12 = iVar9 + iVar3;
      *(float *)(iVar9 + iVar3) = fRam833c80f0 * fRam8333a044 + *(float *)(iVar9 + iVar3);
      puVar6 = (undefined8 *)
               func_0x82e7ec60((double)fVar2,(double)fVar1,auStack_2b0,pfVar10 + -8,pfVar10 + -4);
      uVar8 = *puVar6;
      uStack_2c8 = puVar6[1];
      *(float *)(iVar12 + 0x20) = pfVar10[2];
      *(undefined8 *)(iVar12 + 0x18) = uStack_2c8;
      *(undefined8 *)(iVar12 + 0x10) = uVar8;
      uVar7 = func_0x82cbbcd8(*(undefined4 *)(iVar4 + 4),iVar12 + 0x10);
      *(undefined4 *)(iVar12 + 0x28) = uVar7;
      uVar7 = FUN_82e80770(&uStack_280,iVar12 + 0x10,auStack_290);
      iVar5 = iVar5 + 1;
      *(undefined4 *)(iVar12 + 0x2c) = uVar7;
      iVar9 = iVar9 + 0x40;
      pfVar10 = pfVar10 + 0xc;
    } while (iVar5 < *(int *)(iVar4 + 0xc));
  }
  FUN_82efc924();
  return;
}

