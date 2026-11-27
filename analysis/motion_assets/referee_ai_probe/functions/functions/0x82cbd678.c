// rea decompile_all
// name: FUN_82cbd678
// address: 0x82cbd678
// body: available
// range: 0x82cbd678-0x82cbd6b3 inclusive
// range: 0x82cbd6dc-0x82cbd907 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cbd678(undefined8 param_1,ulonglong param_2,longlong param_3)

{
  float fVar1;
  undefined4 *puVar2;
  bool bVar3;
  int iVar4;
  undefined8 uVar5;
  int iVar7;
  undefined8 uVar6;
  ulonglong uVar8;
  float *pfVar9;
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
  undefined1 in_vs57 [16];
  undefined1 in_vs63 [16];
  undefined1 auVar10 [16];
  undefined4 in_register_00010310;
  undefined4 in_register_00010314;
  undefined4 in_register_00010318;
  undefined4 in_vr49;
  undefined4 in_register_00010320;
  undefined4 in_register_00010324;
  undefined4 in_register_00010328;
  undefined4 in_vr50;
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  float in_register_00010360;
  float in_register_00010364;
  float in_register_00010368;
  float in_vr54;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103c0;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  undefined1 auVar11 [16];
  undefined1 local_90 [8];
  undefined8 local_88;
  undefined1 local_80 [16];
  undefined1 local_70 [112];
  
  uVar5 = FUN_82efc8f0();
  uVar8 = param_3 - 1;
  bVar3 = false;
  if ((uVar8 & 0xffffffff) < 10) {
    iVar4 = *(int *)((int)&switchD_82cbd6b0::switchdataD_82cbd6b4 + (int)((uVar8 & 0xffffffff) << 2)
                    );
    switch((int)uVar8) {
    case 0:
      bVar3 = true;
      pfVar9 = (float *)&DAT_8333ab94;
      break;
    default:
      goto switchD_82cbd6b0_caseD_1;
    case 3:
      bVar3 = true;
      pfVar9 = (float *)&DAT_8333aba0;
      break;
    case 5:
      pfVar9 = (float *)&DAT_8333abac;
      break;
    case 8:
    case 9:
      pfVar9 = (float *)&DAT_8333abb8;
    }
    uVar6 = 0;
    iVar7 = FUN_82cba9b0((double)*pfVar9,local_70,uVar5,1);
    local_88 = *(undefined8 *)(iVar7 + 8);
    if ((bVar3) && (iVar7 = FUN_82cb9af0((double)pfVar9[2],uVar5,local_90), iVar7 == 0)) {
      uVar6 = 1;
      iVar7 = FUN_82cba9b0((double)*pfVar9,local_70,uVar5,2);
      local_88 = *(undefined8 *)(iVar7 + 8);
      iVar7 = FUN_82cb9af0((double)pfVar9[2],uVar5,local_90);
      if (iVar7 == 0) {
        uVar6 = 2;
        FUN_82cbb7d0(uVar5);
        auVar11 = vectorSplatImmediateSignedWord128(1);
        vectorSplatImmediateSignedWord128(0);
        auVar10 = vectorConvertFromSignedFixedPoint128(auVar11,1);
        altv207_13(in_vs32,in_vs42);
        altv300_21(in_vs63,in_vs42);
        altv207_13(in_vs32,in_vs39);
        pfVar9 = (float *)((uint)(local_70 + iVar4) & 0xfffffff0);
        *pfVar9 = in_register_000103d0 - in_register_000103a0;
        pfVar9[1] = in_register_000103d4 - in_register_000103a4;
        pfVar9[2] = in_register_000103d8 - in_register_000103a8;
        pfVar9[3] = in_vr61 - in_vr58;
        altv207_13(in_vs32,in_vs37);
        fVar1 = auVar11._0_4_ * auVar11._0_4_ + auVar11._4_4_ * auVar11._4_4_ +
                auVar11._8_4_ * auVar11._8_4_;
        altv207_13(in_vs32,in_vs35);
        auVar11 = vectorNegativeMultiplySubtractFloatingPoint(in_vs45,in_vs44,in_vs42);
        in_vs32 = vectorMultiplyAddFloatingPoint(in_vs32,auVar11,in_vs32);
        vectorConditionalSelect(in_vs32,in_vs43,in_vs41);
        pfVar9 = (float *)((uint)(local_70 + iVar4) & 0xfffffff0);
        *pfVar9 = fVar1 * auVar10._0_4_;
        pfVar9[1] = fVar1 * auVar10._4_4_;
        pfVar9[2] = fVar1 * auVar10._8_4_;
        pfVar9[3] = fVar1 * auVar10._12_4_;
        altv207_13(in_vs32,in_vs57);
        pfVar9 = (float *)((uint)(local_70 + iVar4) & 0xfffffff0);
        *pfVar9 = in_register_00010360 * in_register_000103c0;
        pfVar9[1] = in_register_00010364 * in_register_000103c0;
        pfVar9[2] = in_register_00010368 * in_register_000103c0;
        pfVar9[3] = in_vr54 * in_register_000103c0;
        altv207_13(in_vs32,auVar11);
        pfVar9 = (float *)((uint)(local_70 + iVar4) & 0xfffffff0);
        *pfVar9 = in_register_00010370 + in_register_00010340;
        pfVar9[1] = in_register_00010374 + in_register_00010344;
        pfVar9[2] = in_register_00010378 + in_register_00010348;
        pfVar9[3] = in_vr55 + in_vr52;
        altv207_13(in_vs32,in_vs40);
        puVar2 = (undefined4 *)((uint)(local_80 + iVar4) & 0xfffffff0);
        *puVar2 = in_register_00010320;
        puVar2[1] = in_register_00010324;
        puVar2[2] = in_register_00010328;
        puVar2[3] = in_vr50;
      }
    }
    if ((param_2 & 0xffffffff) != 0) {
      altv207_13(in_vs32,in_vs43);
      puVar2 = (undefined4 *)(iVar4 + (int)param_2 & 0xfffffff0);
      *puVar2 = in_register_00010310;
      puVar2[1] = in_register_00010314;
      puVar2[2] = in_register_00010318;
      puVar2[3] = in_vr49;
    }
  }
  else {
switchD_82cbd6b0_caseD_1:
    uVar6 = 3;
  }
  return uVar6;
}

