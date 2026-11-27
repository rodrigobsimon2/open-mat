// rea decompile_all
// name: FUN_82d57158
// address: 0x82d57158
// body: available
// range: 0x82d57158-0x82d573d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82d57158(int param_1)

{
  float fVar1;
  float fVar2;
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined8 uVar5;
  float *pfVar6;
  undefined4 *puVar7;
  int in_r0;
  int iVar8;
  undefined8 uVar9;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined4 in_register_00010230;
  undefined4 in_register_00010234;
  undefined4 in_register_00010238;
  undefined4 in_vr35;
  undefined4 in_register_00010240;
  undefined4 in_register_00010244;
  undefined4 in_register_00010248;
  undefined4 in_vr36;
  undefined4 in_register_00010250;
  undefined4 in_register_00010254;
  undefined4 in_register_00010258;
  undefined4 in_vr37;
  undefined4 in_register_00010260;
  undefined4 in_register_00010264;
  undefined4 in_register_00010268;
  undefined4 in_vr38;
  undefined4 in_register_00010270;
  undefined4 in_register_00010274;
  undefined4 in_register_00010278;
  undefined4 in_vr39;
  undefined4 in_register_00010280;
  undefined4 in_register_00010284;
  undefined4 in_register_00010288;
  undefined4 in_vr40;
  undefined4 in_register_00010290;
  undefined4 in_register_00010294;
  undefined4 in_register_00010298;
  undefined4 in_vr41;
  undefined4 in_register_000102a0;
  undefined4 in_register_000102a4;
  undefined4 in_register_000102a8;
  undefined4 in_vr42;
  undefined1 auVar10 [16];
  float fVar11;
  float fVar13;
  float fVar14;
  undefined1 auVar12 [16];
  float fVar15;
  undefined1 local_f0 [8];
  undefined8 local_e8;
  undefined1 auStack_e0 [16];
  float local_d0;
  float local_cc;
  float local_c8;
  float local_c4;
  undefined1 auStack_c0 [16];
  undefined1 auStack_b0 [16];
  undefined1 auStack_a0 [16];
  undefined1 auStack_90 [16];
  undefined1 auStack_80 [24];
  undefined8 local_68;
  undefined1 auStack_60 [80];
  
  auVar12 = vectorSplatImmediateSignedWord128(0);
  auVar10 = vectorUnpackD3D128(auVar12,4);
  fVar1 = auVar10._8_4_;
  fVar2 = auVar10._12_4_;
  uVar5 = auVar10._8_8_;
  auVar4._0_8_ = uVar5;
  auVar4._8_4_ = fVar2;
  auVar4._12_4_ = fVar2;
  *(undefined1 (*) [16])((uint)(auStack_a0 + in_r0) & 0xfffffff0) = auVar4;
  auVar3._0_8_ = uVar5;
  auVar3._8_4_ = fVar2;
  auVar3._12_4_ = fVar1;
  *(undefined1 (*) [16])((uint)(auStack_90 + in_r0) & 0xfffffff0) = auVar3;
  uVar9 = 0x3ff0000000000000;
  auVar10._0_8_ = uVar5;
  auVar10._8_4_ = fVar2;
  auVar10._12_4_ = fVar1;
  *(undefined1 (*) [16])((uint)(auStack_80 + in_r0) & 0xfffffff0) = auVar10;
  local_e8 = 0xc41100003f800000;
  altv207_13(in_vs32,in_vs41);
  fVar11 = auVar12._0_4_;
  fVar13 = auVar12._4_4_;
  fVar14 = auVar12._8_4_;
  fVar15 = auVar12._12_4_;
  pfVar6 = (float *)((uint)(local_f0 + in_r0) & 0xfffffff0);
  *pfVar6 = fVar11 * fVar1 + fVar13 * fVar1 + fVar14 * fVar1 + fVar15 * fVar1;
  pfVar6[1] = fVar11 * fVar2 + fVar13 * fVar2 + fVar14 * fVar2 + fVar15 * fVar2;
  pfVar6[2] = fVar11 * fVar2 + fVar13 * fVar2 + fVar14 * fVar2 + fVar15 * fVar2;
  pfVar6[3] = fVar11 * fVar2 + fVar13 * fVar1 + fVar14 * fVar1 + fVar15 * fVar1;
  local_68 = 0xc41100003f800000;
  func_0x8279e7c8(0x400921fb60000000,auStack_a0,auStack_a0);
  func_0x8279e918(auStack_60,auStack_a0);
  func_0x8238fbf8(0x3fd6571860000000,
                  (double)(float)((double)*(uint *)(param_1 + 0x10) /
                                 (double)*(uint *)(param_1 + 0x14)),uVar9,0x40a7700000000000,
                  auStack_e0);
  local_d0 = local_d0 * -1.0;
  local_cc = local_cc * -1.0;
  local_c8 = local_c8 * -1.0;
  local_c4 = local_c4 * -1.0;
  iVar8 = func_0x8279d3b0();
  if (iVar8 == 0) {
    iVar8 = func_0x8279dd90(0x25,1);
  }
  else {
    iVar8 = func_0x8279cf88(0x250);
  }
  if (iVar8 == 0) {
    iVar8 = 0;
  }
  else {
    iVar8 = func_0x827457a8();
  }
  *(int *)(param_1 + 0xf8) = iVar8;
  altv207_13(in_vs32,in_vs42);
  altv207_13(in_vs32,in_vs41);
  altv207_13(in_vs32,in_vs40);
  altv207_13(in_vs32,in_vs39);
  puVar7 = (undefined4 *)(in_r0 + iVar8 + 0xf0 & 0xfffffff0);
  *puVar7 = in_register_00010270;
  puVar7[1] = in_register_00010274;
  puVar7[2] = in_register_00010278;
  puVar7[3] = in_vr39;
  puVar7 = (undefined4 *)(iVar8 + 0x120U & 0xfffffff0);
  *puVar7 = in_register_00010280;
  puVar7[1] = in_register_00010284;
  puVar7[2] = in_register_00010288;
  puVar7[3] = in_vr40;
  puVar7 = (undefined4 *)(iVar8 + 0x100U & 0xfffffff0);
  *puVar7 = in_register_000102a0;
  puVar7[1] = in_register_000102a4;
  puVar7[2] = in_register_000102a8;
  puVar7[3] = in_vr42;
  puVar7 = (undefined4 *)(iVar8 + 0x110U & 0xfffffff0);
  *puVar7 = in_register_00010290;
  puVar7[1] = in_register_00010294;
  puVar7[2] = in_register_00010298;
  puVar7[3] = in_vr41;
  auVar10 = altv207_13(in_vs32,in_vs35);
  auVar10 = altv207_13(in_vs32,auVar10);
  altv207_13(in_vs32,auVar10);
  iVar8 = *(int *)(param_1 + 0xf8);
  altv207_13(in_vs32,in_vs36);
  puVar7 = (undefined4 *)(iVar8 + 0xe0U & 0xfffffff0);
  *puVar7 = in_register_00010240;
  puVar7[1] = in_register_00010244;
  puVar7[2] = in_register_00010248;
  puVar7[3] = in_vr36;
  puVar7 = (undefined4 *)(in_r0 + iVar8 + 0xb0 & 0xfffffff0);
  *puVar7 = in_register_00010250;
  puVar7[1] = in_register_00010254;
  puVar7[2] = in_register_00010258;
  puVar7[3] = in_vr37;
  puVar7 = (undefined4 *)(iVar8 + 0xc0U & 0xfffffff0);
  *puVar7 = in_register_00010230;
  puVar7[1] = in_register_00010234;
  puVar7[2] = in_register_00010238;
  puVar7[3] = in_vr35;
  puVar7 = (undefined4 *)(iVar8 + 0xd0U & 0xfffffff0);
  *puVar7 = in_register_00010260;
  puVar7[1] = in_register_00010264;
  puVar7[2] = in_register_00010268;
  puVar7[3] = in_vr38;
  (**(code **)(**(int **)(param_1 + 0xf8) + 0x1c))
            (*(int **)(param_1 + 0xf8),auStack_b0,auStack_c0,&local_d0,auStack_60);
  return;
}

