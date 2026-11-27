// rea decompile_all
// name: FUN_82cbde20
// address: 0x82cbde20
// body: available
// range: 0x82cbde20-0x82cbe07b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined8 FUN_82cbde20(undefined8 param_1,undefined8 *param_2,int param_3)

{
  float fVar1;
  float *pfVar2;
  undefined4 *puVar3;
  undefined8 in_r0;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  int iVar12;
  undefined8 *puVar13;
  double dVar14;
  undefined1 in_vs32 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 in_vs62 [16];
  undefined1 auVar15 [16];
  undefined4 in_register_00010320;
  undefined4 in_register_00010324;
  undefined4 in_register_00010328;
  undefined4 in_vr50;
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  float in_register_00010350;
  float in_register_00010354;
  float in_register_00010358;
  float in_vr53;
  float in_register_00010380;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  undefined1 auVar16 [16];
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined1 auStack_c0 [8];
  undefined8 local_b8;
  undefined1 local_b0 [8];
  undefined8 local_a8;
  undefined1 auStack_a0 [12];
  float local_94;
  undefined1 auStack_90 [16];
  int local_80 [2];
  int local_78;
  
  iVar5 = FUN_82efc8fc();
  iVar4 = (int)in_r0;
  if (DAT_8344ac50 == 0) {
    uVar9 = 0;
  }
  else {
    uVar9 = (ulonglong)*(uint *)(DAT_8344ac50 + 0x34);
  }
  if (0 < (longlong)(uVar9 - 2)) {
    uVar11 = 2;
    do {
      iVar12 = (int)uVar11;
      uVar10 = uVar11 - 1;
      iVar4 = (int)((uVar11 + ((longlong)(iVar12 >> 3) +
                               (ulonglong)(iVar12 < 0 && (uVar11 & 7) != 0) & 0x1fffffff) * -8 +
                     0x759 & 0xffffffff) << 4);
      iVar6 = (int)((uVar10 + ((longlong)((int)uVar10 >> 3) +
                               (ulonglong)((int)uVar10 < 0 && (uVar10 & 7) != 0) & 0x1fffffff) * -8
                     + 0x759 & 0xffffffff) << 4);
      local_b8 = *(undefined8 *)(iVar4 + iVar5 + 8);
      iVar6 = func_0x82cb6830(iVar5,*param_2,param_2[1],*(undefined8 *)(iVar5 + 0x7590),
                              *(undefined8 *)(iVar5 + 0x7598),*(undefined8 *)(iVar6 + iVar5),
                              *(undefined8 *)(iVar6 + iVar5 + 8),*(undefined8 *)(iVar4 + iVar5));
      iVar4 = (int)in_r0;
      if (iVar6 != 0) {
        return 1;
      }
      uVar11 = uVar11 + 1;
    } while (iVar12 + -1 < (int)(uVar9 - 2));
  }
  if (param_3 != 0) {
    altv207_13(in_vs32,in_vs62);
    auVar16 = vectorSplatImmediateSignedWord128(1);
    vectorSplatImmediateSignedWord128(0);
    uVar7 = *param_2;
    dVar14 = 0.0;
    auVar15 = vectorConvertFromSignedFixedPoint128(auVar16,1);
    local_a8 = 0;
    uVar8 = param_2[1];
    altv207_13(in_vs32,in_vs40);
    pfVar2 = (float *)((uint)(auStack_a0 + iVar4) & 0xfffffff0);
    *pfVar2 = in_register_000103c0 - in_register_000103f0;
    pfVar2[1] = in_register_000103c4 - in_register_000103f4;
    pfVar2[2] = in_register_000103c8 - in_register_000103f8;
    pfVar2[3] = in_vr60 - in_vr63;
    altv207_13(in_vs32,in_vs43);
    fVar1 = in_register_000103f0 * in_register_000103f0 +
            in_register_000103f4 * in_register_000103f4 +
            in_register_000103f8 * in_register_000103f8;
    auVar16 = vectorNegativeMultiplySubtractFloatingPoint(in_vs44,in_vs43,in_vs42);
    auVar16 = vectorMultiplyAddFloatingPoint(in_vs32,auVar16,in_vs32);
    vectorConditionalSelect(auVar16,in_vs45,in_vs41);
    pfVar2 = (float *)((uint)(auStack_a0 + iVar4) & 0xfffffff0);
    *pfVar2 = fVar1 * auVar15._0_4_;
    pfVar2[1] = fVar1 * auVar15._4_4_;
    pfVar2[2] = fVar1 * auVar15._8_4_;
    pfVar2[3] = fVar1 * auVar15._12_4_;
    local_94 = 0.0;
    FUN_82cbd908(iVar5,uVar7,uVar8,local_80,auStack_a0,local_b0);
    altv207_13(auVar16,in_vs40);
    altv300_21(auVar16,in_vs39);
    pfVar2 = (float *)((uint)(auStack_a0 + iVar4) & 0xfffffff0);
    *pfVar2 = in_register_00010390 * in_register_00010380;
    pfVar2[1] = in_register_00010394 * in_register_00010380;
    pfVar2[2] = in_register_00010398 * in_register_00010380;
    pfVar2[3] = in_vr57 * in_register_00010380;
    local_94 = (float)dVar14;
    FUN_82efcac0(auStack_c0,local_b0,0x10,auStack_a0,0xffffffff820bdd6c,auStack_a0);
    iVar6 = (local_78 + 0x759) * 0x10;
    puVar13 = (undefined8 *)((local_80[0] + 0x759) * 0x10 + iVar5);
    puVar13 = (undefined8 *)
              FUN_82cbbff8(auStack_90,iVar5,*puVar13,puVar13[1],*(undefined8 *)(iVar6 + iVar5),
                           *(undefined8 *)(iVar6 + iVar5 + 8),*param_2,param_2[1]);
    uVar8 = *puVar13;
    uVar7 = puVar13[1];
    altv207_13(auVar16,in_vs41);
    altv207_13(auVar16,in_vs40);
    pfVar2 = (float *)((uint)(auStack_a0 + iVar4) & 0xfffffff0);
    *pfVar2 = in_register_00010340 + in_register_00010350;
    pfVar2[1] = in_register_00010344 + in_register_00010354;
    pfVar2[2] = in_register_00010348 + in_register_00010358;
    pfVar2[3] = in_vr52 + in_vr53;
    altv207_13(auVar16,in_vs38);
    puVar3 = (undefined4 *)((uint)(local_b0 + iVar4) & 0xfffffff0);
    *puVar3 = in_register_00010320;
    puVar3[1] = in_register_00010324;
    puVar3[2] = in_register_00010328;
    puVar3[3] = in_vr50;
    *param_2 = uVar8;
    param_2[1] = uVar7;
  }
  return 0;
}

