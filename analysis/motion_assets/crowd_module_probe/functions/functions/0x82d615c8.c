// rea decompile_all
// name: FUN_82d615c8
// address: 0x82d615c8
// body: available
// range: 0x82d615c8-0x82d61967 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d615c8(undefined8 param_1,ulonglong param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  undefined8 uVar6;
  undefined4 *puVar7;
  float fVar8;
  float fVar9;
  float *pfVar10;
  int in_r0;
  int iVar11;
  int iVar12;
  undefined1 in_vs32 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs60 [16];
  undefined1 in_vs61 [16];
  undefined1 in_vs62 [16];
  float in_register_00010350;
  float in_register_00010354;
  float in_register_00010358;
  float in_vr53;
  float in_register_00010360;
  float in_register_00010364;
  float in_register_00010368;
  float in_vr54;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  float in_vr56;
  undefined4 in_register_00010390;
  undefined4 in_register_00010394;
  undefined4 in_register_00010398;
  undefined4 in_vr57;
  undefined1 auVar13 [16];
  float fVar14;
  float fVar16;
  float fVar17;
  undefined1 auVar15 [16];
  float fVar18;
  undefined8 local_80;
  float local_78;
  undefined4 uStack_74;
  undefined1 local_70 [16];
  float local_60;
  float fStack_5c;
  float local_58;
  undefined1 local_40 [64];
  
  iVar11 = FUN_82efc904();
  if ((param_2 & 0xffffffff) != 0) {
    iVar12 = func_0x827a4b28(param_2,0,0,0);
    *(int *)(iVar11 + 0x10) = iVar12;
    if (iVar12 != 0) {
      auVar15 = vectorSplatImmediateSignedWord128(0);
      auVar13 = vectorUnpackD3D128(auVar15,4);
      uVar1 = auVar13._8_4_;
      uVar2 = auVar13._12_4_;
      uVar6 = auVar13._8_8_;
      auVar5._0_8_ = uVar6;
      auVar5._8_4_ = uVar2;
      auVar5._12_4_ = uVar2;
      *(undefined1 (*) [16])(in_r0 + iVar11 + 0xc0 & 0xfffffff0) = auVar5;
      auVar4._0_8_ = uVar6;
      auVar4._8_4_ = uVar2;
      auVar4._12_4_ = uVar1;
      *(undefined1 (*) [16])(iVar11 + 0xd0U & 0xfffffff0) = auVar4;
      auVar3._0_8_ = uVar6;
      auVar3._8_4_ = uVar2;
      auVar3._12_4_ = uVar1;
      *(undefined1 (*) [16])(iVar11 + 0xe0U & 0xfffffff0) = auVar3;
      auVar13._0_8_ = uVar6;
      auVar13._8_4_ = uVar2;
      auVar13._12_4_ = uVar1;
      *(undefined1 (*) [16])(iVar11 + 0xf0U & 0xfffffff0) = auVar13;
      *(undefined4 *)(iVar11 + 0x80) = *(undefined4 *)(*(int *)(iVar11 + 0x10) + 0x14);
      *(undefined4 *)(iVar11 + 0x84) = *(undefined4 *)(*(int *)(iVar11 + 0x10) + 0x18);
      *(undefined4 *)(iVar11 + 0x88) = *(undefined4 *)(*(int *)(iVar11 + 0x10) + 0x1c);
      *(undefined4 *)(iVar11 + 0x8c) = *(undefined4 *)(*(int *)(iVar11 + 0x10) + 0x20);
      *(undefined4 *)(iVar11 + 0x90) = *(undefined4 *)(*(int *)(iVar11 + 0x10) + 0x24);
      *(undefined4 *)(iVar11 + 0x94) = *(undefined4 *)(*(int *)(iVar11 + 0x10) + 0x28);
      *(undefined4 *)(iVar11 + 0x98) = *(undefined4 *)(*(int *)(iVar11 + 0x10) + 0x2c);
      *(undefined4 *)(iVar11 + 0x9c) = *(undefined4 *)(*(int *)(iVar11 + 0x10) + 0x30);
      *(undefined4 *)(iVar11 + 0xa0) = *(undefined4 *)(*(int *)(iVar11 + 0x10) + 0x34);
      *(undefined4 *)(iVar11 + 0xa4) = *(undefined4 *)(*(int *)(iVar11 + 0x10) + 0x38);
      *(undefined4 *)(iVar11 + 0xa8) = *(undefined4 *)(*(int *)(iVar11 + 0x10) + 0x3c);
      *(undefined4 *)(iVar11 + 0xac) = *(undefined4 *)(*(int *)(iVar11 + 0x10) + 0x40);
      *(undefined4 *)(iVar11 + 0xb0) = *(undefined4 *)(*(int *)(iVar11 + 0x10) + 0x44);
      *(undefined4 *)(iVar11 + 0xb4) = *(undefined4 *)(*(int *)(iVar11 + 0x10) + 0x48);
      *(undefined4 *)(iVar11 + 0xb8) = *(undefined4 *)(*(int *)(iVar11 + 0x10) + 0x4c);
      *(undefined4 *)(iVar11 + 0xbc) = *(undefined4 *)(*(int *)(iVar11 + 0x10) + 0x50);
      func_0x8279e918(iVar11 + 0x40,iVar11 + 0x80);
      altv207_13(in_vs62,in_vs60);
      altv207_13(in_vs32,in_vs62);
      altv207_13(in_vs32,in_vs39);
      puVar7 = (undefined4 *)((int)&local_60 + in_r0 & 0xfffffff0);
      *puVar7 = in_register_00010390;
      puVar7[1] = in_register_00010394;
      puVar7[2] = in_register_00010398;
      puVar7[3] = in_vr57;
      altv207_13(in_vs62,in_vs61);
      altv207_13(in_vs62,in_vs59);
      fVar8 = (float)(longlong)*(int *)(*(int *)(iVar11 + 0x10) + 8);
      fVar9 = (float)(longlong)*(int *)(*(int *)(iVar11 + 0x10) + 4);
      altv207_13(in_vs32,in_vs39);
      fVar14 = auVar15._0_4_;
      fVar16 = auVar15._4_4_;
      fVar17 = auVar15._8_4_;
      fVar18 = auVar15._12_4_;
      uVar6 = CONCAT44(fVar9,fVar8);
      pfVar10 = (float *)((int)&local_60 + in_r0 & 0xfffffff0);
      *pfVar10 = fVar14 * in_register_00010370 + fVar16 * in_register_00010350 +
                 fVar17 * in_register_00010380 + fVar18 * in_register_00010360;
      pfVar10[1] = fVar14 * in_register_00010374 + fVar16 * in_register_00010354 +
                   fVar17 * in_register_00010384 + fVar18 * in_register_00010364;
      pfVar10[2] = fVar14 * in_register_00010378 + fVar16 * in_register_00010358 +
                   fVar17 * in_register_00010388 + fVar18 * in_register_00010368;
      pfVar10[3] = fVar14 * in_vr55 + fVar16 * in_vr53 + fVar17 * in_vr56 + fVar18 * in_vr54;
      altv207_13(in_vs32,in_vs37);
      pfVar10 = (float *)((uint)(local_70 + in_r0) & 0xfffffff0);
      *pfVar10 = fVar14 * in_register_00010370 + fVar16 * in_register_00010350 +
                 fVar17 * in_register_00010380 + fVar18 * in_register_00010360;
      pfVar10[1] = fVar14 * in_register_00010374 + fVar16 * in_register_00010354 +
                   fVar17 * in_register_00010384 + fVar18 * in_register_00010364;
      pfVar10[2] = fVar14 * in_register_00010378 + fVar16 * in_register_00010358 +
                   fVar17 * in_register_00010388 + fVar18 * in_register_00010368;
      pfVar10[3] = fVar14 * in_vr55 + fVar16 * in_vr53 + fVar17 * in_vr56 + fVar18 * in_vr54;
      if (local_60 < fVar9) {
        fVar9 = local_60;
      }
      if (fStack_5c < fVar8) {
        fVar8 = fStack_5c;
      }
      local_80 = CONCAT44(fVar9,fVar8);
      if (255.0 <= local_58) {
        local_78 = 255.0;
      }
      else {
        local_78 = local_58;
      }
      altv207_13(in_vs32,in_vs43);
      altv207_13(in_vs32,in_vs42);
      *(undefined8 *)(iVar11 + 0x20) = local_80;
      *(ulonglong *)(iVar11 + 0x28) = CONCAT44(local_78,uStack_74);
      pfVar10 = (float *)((uint)(local_40 + in_r0) & 0xfffffff0);
      *pfVar10 = in_register_00010370 - in_register_00010358;
      pfVar10[1] = in_register_00010374 - in_register_00010368;
      pfVar10[2] = in_register_00010378 - in_vr53;
      pfVar10[3] = in_vr55 - in_vr54;
      altv207_13(in_vs32,in_vs40);
      pfVar10 = (float *)((uint)(local_40 + in_r0) & 0xfffffff0);
      *pfVar10 = in_register_00010360;
      pfVar10[1] = in_register_00010364;
      pfVar10[2] = in_register_00010368;
      pfVar10[3] = in_vr54;
      *(undefined8 *)(iVar11 + 0x38) = 0x437f00003f800000;
      *(undefined8 *)(iVar11 + 0x30) = uVar6;
      return 1;
    }
  }
  return 0;
}

