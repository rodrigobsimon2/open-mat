// rea decompile_all
// name: FUN_82e81728
// address: 0x82e81728
// body: available
// range: 0x82e81728-0x82e81a47 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1fad15869365f2b8afade26ed2202f9688443486c2303621e3c8da5a86a90038
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_brain_probe/seeds.tsv (sha256 480c2545935a63211de9ff8e92744455f773dbf84825e16df1373d80c178c738: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined1 * FUN_82e81728(void)

{
  float fVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int in_r0;
  int iVar4;
  int iVar5;
  int *piVar6;
  int *piVar7;
  int iVar8;
  undefined8 *puVar9;
  undefined4 uVar10;
  undefined1 *puVar11;
  undefined8 uVar12;
  float *pfVar13;
  int iVar14;
  int iVar15;
  double dVar16;
  double dVar17;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs54 [16];
  undefined1 in_vs59 [16];
  undefined1 auVar18 [16];
  undefined1 auVar19 [16];
  undefined4 in_register_00010340;
  undefined4 in_register_00010344;
  undefined4 in_register_00010348;
  undefined4 in_vr52;
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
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
  float local_e0 [2];
  undefined8 local_d8;
  undefined1 auStack_d0 [12];
  undefined4 local_c4;
  undefined1 local_c0 [8];
  longlong local_b8;
  undefined1 local_b0 [8];
  undefined8 local_a8;
  undefined8 local_a0;
  undefined8 local_98;
  undefined8 local_90;
  undefined8 local_88;
  undefined1 auStack_80 [128];
  
  iVar4 = FUN_82efc8f0();
  iVar5 = func_0x82cb66a0(*(undefined4 *)(iVar4 + 4),0);
  piVar6 = (int *)func_0x82cb66a0(*(undefined4 *)(iVar4 + 4),*(int *)(iVar5 + 0x6c60) != -1);
  iVar5 = func_0x82cb66a0(*(undefined4 *)(iVar4 + 4),0);
  piVar7 = (int *)func_0x82cb66a0(*(undefined4 *)(iVar4 + 4),*(int *)(iVar5 + 0x6c60) == -1);
  iVar5 = (**(code **)(*piVar7 + 8))(piVar7,piVar7[0x165]);
  local_90 = *(undefined8 *)(piVar6 + 0x14);
  local_d8 = *(undefined8 *)(piVar6 + 0x16);
  local_a8 = *(undefined8 *)(iVar5 + 0x38);
  uVar10 = *(undefined4 *)(*(int *)(iVar4 + 4) + 0x2efc);
  auVar18 = altv300_21(in_vs32,in_vs42);
  altv207_13(in_vs32,auVar18);
  altv207_13(in_vs54,in_vs59);
  pfVar13 = (float *)((int)local_e0 + in_r0 & 0xfffffff0);
  *pfVar13 = in_register_000103f0 + in_register_000103d0;
  pfVar13[1] = in_register_000103f4 + in_register_000103d4;
  pfVar13[2] = in_register_000103f8 + in_register_000103d8;
  pfVar13[3] = in_vr63 + in_vr61;
  uVar3 = DAT_83574a08;
  altv207_13(in_vs32,in_vs37);
  pfVar13 = (float *)((int)local_e0 + in_r0 & 0xfffffff0);
  *pfVar13 = in_register_000103a0 * in_register_000103e0;
  pfVar13[1] = in_register_000103a4 * in_register_000103e0;
  pfVar13[2] = in_register_000103a8 * in_register_000103e0;
  pfVar13[3] = in_vr58 * in_register_000103e0;
  local_88 = local_d8;
  iVar5 = func_0x82b7b3a8(uVar3,uVar10,piVar6 + 0x14,local_d8,iVar5 + 0x30);
  local_a0 = *(undefined8 *)(iVar5 + 0x280);
  local_98 = *(undefined8 *)(iVar5 + 0x288);
  altv207_13(in_vs32,in_vs40);
  puVar2 = (undefined4 *)((uint)(auStack_d0 + in_r0) & 0xfffffff0);
  *puVar2 = in_register_00010380;
  puVar2[1] = in_register_00010384;
  puVar2[2] = in_register_00010388;
  puVar2[3] = in_vr56;
  (**(code **)(*piVar6 + 200))(piVar6);
  func_0x8279e238(&stack0x00000000 + -0xd0);
  func_0x8279e1c8(0x400921fb60000000,&stack0x00000000 + -0xd0);
  auVar18 = vectorSplatImmediateSignedWord128(1);
  iVar5 = *(int *)(iVar4 + 0xc);
  vectorSplatImmediateSignedWord128(0);
  auVar19 = vectorConvertFromSignedFixedPoint128(auVar18,1);
  local_c4 = 0x3f800000;
  altv207_13(in_vs32,in_vs39);
  puVar11 = &stack0x00000000 + -0xc0;
  fVar1 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  iVar14 = 0;
  auVar18 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
  auVar18 = vectorMultiplyAddFloatingPoint(in_vs32,auVar18,in_vs32);
  vectorConditionalSelect(auVar18,in_vs43,in_vs41);
  pfVar13 = (float *)((uint)(local_c0 + in_r0) & 0xfffffff0);
  *pfVar13 = fVar1 * auVar19._0_4_;
  pfVar13[1] = fVar1 * auVar19._4_4_;
  pfVar13[2] = fVar1 * auVar19._8_4_;
  pfVar13[3] = fVar1 * auVar19._12_4_;
  local_b8 = (ulonglong)local_b8._0_4_ << 0x20;
  altv207_13(auVar18,in_vs35);
  puVar2 = (undefined4 *)((uint)(auStack_d0 + in_r0) & 0xfffffff0);
  *puVar2 = in_register_00010340;
  puVar2[1] = in_register_00010344;
  puVar2[2] = in_register_00010348;
  puVar2[3] = in_vr52;
  if (0 < iVar5) {
    iVar5 = 0;
    pfVar13 = (float *)(&stack0x00000000 + -0xe0);
    dVar17 = 100.0;
    dVar16 = -1.0;
    do {
      iVar8 = (**(code **)(*piVar7 + 0x17c))(piVar7);
      if (iVar8 == 0) {
        fVar1 = *pfVar13;
      }
      else {
        fVar1 = (float)((double)*pfVar13 * dVar16);
      }
      iVar8 = *(int *)(iVar4 + 8);
      iVar15 = iVar5 + iVar8;
      *(float *)(iVar5 + iVar8) = DAT_833c80f0 * DAT_8333a044 + *(float *)(iVar5 + iVar8);
      puVar9 = (undefined8 *)
               func_0x82e7ec60((double)fVar1,dVar17,&stack0x00000000 + -0x80,
                               &stack0x00000000 + -0xb0,&stack0x00000000 + -0xd0);
      uVar12 = *puVar9;
      local_b8 = puVar9[1];
      *(undefined4 *)(iVar15 + 0x20) = 0x42480000;
      *(longlong *)(iVar15 + 0x18) = local_b8;
      *(undefined8 *)(iVar15 + 0x10) = uVar12;
      uVar10 = func_0x82cbbcd8(*(undefined4 *)(iVar4 + 4),iVar15 + 0x10);
      *(undefined4 *)(iVar15 + 0x28) = uVar10;
      puVar11 = (undefined1 *)
                func_0x82e80770(&stack0x00000000 + -0x90,iVar15 + 0x10,&stack0x00000000 + -0xa0);
      *(float *)(iVar15 + 0x30) = (float)dVar17;
      *(undefined1 **)(iVar15 + 0x2c) = puVar11;
      iVar14 = iVar14 + 1;
      pfVar13 = pfVar13 + 1;
      iVar5 = iVar5 + 0x40;
    } while (iVar14 < *(int *)(iVar4 + 0xc));
  }
  return puVar11;
}

