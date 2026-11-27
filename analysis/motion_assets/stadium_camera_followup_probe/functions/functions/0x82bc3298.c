// rea decompile_all
// name: FUN_82bc3298
// address: 0x82bc3298
// body: available
// range: 0x82bc3298-0x82bc3427 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ec69310e6fa54f0c629d939c01c86740299604b78cb81859b63ddde4379abd2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stadium_camera_followup_probe/seeds.tsv (sha256 753140768fe53c22a967a85b49f947dcbe682fad66fa2a87d325e0698b9c44cb: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82bc3298(undefined8 param_1,undefined8 *param_2,undefined8 *param_3,int param_4)

{
  float fVar1;
  undefined4 uVar2;
  undefined1 auVar3 [16];
  undefined1 auVar4 [12];
  float *pfVar5;
  undefined4 *puVar6;
  int in_r0;
  ulonglong uVar7;
  undefined8 uVar8;
  double dVar9;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar10 [16];
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  undefined1 auVar11 [16];
  undefined1 auVar12 [16];
  undefined8 uStack_50;
  undefined8 uStack_48;
  float afStack_40 [2];
  ulonglong uStack_38;
  
  uVar8 = *param_3;
  uVar7 = param_3[1];
  uStack_50 = *param_2;
  uStack_48 = param_2[1];
  auVar11 = vectorSplatImmediateSignedWord128(1);
  altv207_13(in_vs32,in_vs40);
  auVar10 = vectorConvertFromSignedFixedPoint128(auVar11,1);
  auVar12 = vectorSplatImmediateSignedWord128(0);
  altv207_13(in_vs32,in_vs36);
  pfVar5 = (float *)(in_r0 + (int)afStack_40 & 0xfffffff0);
  *pfVar5 = in_register_000103e0 - in_register_000103d0;
  pfVar5[1] = in_register_000103e4 - in_register_000103d4;
  pfVar5[2] = in_register_000103e8 - in_register_000103d8;
  pfVar5[3] = in_vr62 - in_vr61;
  altv207_13(in_vs32,in_vs43);
  fVar1 = auVar11._0_4_ * auVar11._0_4_ + auVar11._4_4_ * auVar11._4_4_ +
          auVar11._8_4_ * auVar11._8_4_;
  auVar11 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
  auVar11 = vectorMultiplyAddFloatingPoint(in_vs32,auVar11,in_vs32);
  vectorConditionalSelect(auVar11,in_vs43,in_vs41);
  pfVar5 = (float *)((int)afStack_40 + in_r0 & 0xfffffff0);
  *pfVar5 = fVar1 * auVar10._0_4_;
  pfVar5[1] = fVar1 * auVar10._4_4_;
  pfVar5[2] = fVar1 * auVar10._8_4_;
  pfVar5[3] = fVar1 * auVar10._12_4_;
  uStack_38 = uVar7 & 0xffffffff00000000;
  altv207_13(auVar11,in_vs40);
  puVar6 = (undefined4 *)((int)afStack_40 + in_r0 & 0xfffffff0);
  *puVar6 = in_register_000103a0;
  puVar6[1] = in_register_000103a4;
  puVar6[2] = in_register_000103a8;
  puVar6[3] = in_vr58;
  afStack_40[0] = (float)((ulonglong)uVar8 >> 0x20);
  dVar9 = (double)FUN_82efda48((double)afStack_40[0],(double)(float)(uVar7 >> 0x20),afStack_40,
                               &uStack_50);
  afStack_40[1] = (float)uVar8;
  dVar9 = (double)(float)dVar9;
  uVar8 = func_0x825b43a8(-(double)afStack_40[1]);
  auVar11 = vectorUnpackD3D128(auVar12,4);
  uVar2 = auVar11._8_4_;
  auVar4 = auVar11._4_12_;
  auVar3._0_12_ = auVar4;
  auVar3._12_4_ = uVar2;
  *(undefined1 (*) [16])(in_r0 + param_4 + 0x30 & 0xfffffff0) = auVar3;
  *(undefined4 *)(param_4 + 0x30) = uStack_50._0_4_;
  *(undefined4 *)(param_4 + 0x34) = uStack_50._4_4_;
  *(undefined4 *)(param_4 + 0x38) = uStack_48._0_4_;
  auVar12._0_12_ = auVar4;
  auVar12._12_4_ = auVar11._12_4_;
  *(undefined1 (*) [16])(in_r0 + param_4 & 0xfffffff0) = auVar12;
  auVar10._0_12_ = auVar4;
  auVar10._12_4_ = uVar2;
  *(undefined1 (*) [16])(param_4 + 0x10U & 0xfffffff0) = auVar10;
  auVar11._0_12_ = auVar4;
  auVar11._12_4_ = uVar2;
  *(undefined1 (*) [16])(param_4 + 0x20U & 0xfffffff0) = auVar11;
  func_0x8279e778(dVar9,param_4,param_4);
  func_0x8279e728(uVar8,param_4,param_4);
  func_0x8279e7c8(0x400921fb60000000,param_4,param_4);
  return;
}

