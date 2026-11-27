// rea decompile_all
// name: FUN_82cb9d78
// address: 0x82cb9d78
// body: available
// range: 0x82cb9d78-0x82cb9f0b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cb9d78(void)

{
  undefined4 uVar1;
  int iVar2;
  float *pfVar3;
  undefined4 *puVar4;
  int in_r0;
  int iVar5;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar6 [16];
  undefined1 in_vs61 [16];
  undefined1 auVar7 [16];
  undefined4 in_register_00010300;
  undefined4 in_register_00010304;
  undefined4 in_register_00010308;
  undefined4 in_vr48;
  float in_register_00010320;
  float in_register_00010324;
  float in_register_00010328;
  float in_vr50;
  undefined4 in_register_00010330;
  undefined4 in_register_00010334;
  undefined4 in_register_00010338;
  undefined4 in_vr51;
  float in_register_00010360;
  float in_register_00010364;
  float in_register_00010368;
  float in_vr54;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103b0;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined4 local_58;
  
  iVar5 = FUN_82efc8f8();
  iVar2 = *(int *)(iVar5 + 0x7518);
  uVar1 = 0x3f800000;
  if (iVar2 == 0) {
    local_68 = 0;
    local_70 = 0;
  }
  else {
    local_70 = *(undefined8 *)(iVar2 + 0x50);
    local_68 = *(undefined8 *)(iVar2 + 0x58);
    uVar1 = local_68._4_4_;
  }
  iVar2 = *(int *)(iVar5 + 0x751c);
  if (iVar2 == 0) {
    local_58 = 0;
    local_60 = 0;
  }
  else {
    local_60 = *(undefined8 *)(iVar2 + 0x50);
    local_58 = (undefined4)((ulonglong)*(undefined8 *)(iVar2 + 0x58) >> 0x20);
  }
  altv207_13(in_vs32,in_vs42);
  auVar7 = altv207_13(in_vs32,in_vs43);
  pfVar3 = (float *)((int)&local_60 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_000103e0 - in_register_000103f0;
  pfVar3[1] = in_register_000103e4 - in_register_000103f4;
  pfVar3[2] = in_register_000103e8 - in_register_000103f8;
  pfVar3[3] = in_vr62 - in_vr63;
  auVar6 = altv207_13(in_vs32,in_vs37);
  pfVar3 = (float *)((int)&local_70 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_000103f0 - in_register_000103e0;
  pfVar3[1] = in_register_000103f4 - in_register_000103e4;
  pfVar3[2] = in_register_000103f8 - in_register_000103e8;
  pfVar3[3] = in_vr63 - in_vr62;
  local_68 = CONCAT44(local_68._0_4_,uVar1);
  altv207_13(in_vs32,in_vs36);
  altv300_21(in_vs32,in_vs38);
  pfVar3 = (float *)((int)&local_60 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_00010390 * in_register_000103b0;
  pfVar3[1] = in_register_00010394 * in_register_000103b0;
  pfVar3[2] = in_register_00010398 * in_register_000103b0;
  pfVar3[3] = in_vr57 * in_register_000103b0;
  altv207_13(in_vs32,in_vs42);
  pfVar3 = (float *)((int)&local_60 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_000103f0 + in_register_00010360;
  pfVar3[1] = in_register_000103f4 + in_register_00010364;
  pfVar3[2] = in_register_000103f8 + in_register_00010368;
  pfVar3[3] = in_vr63 + in_vr54;
  altv207_13(in_vs32,auVar7);
  pfVar3 = (float *)((int)&local_60 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_00010370 * in_register_000103b0;
  pfVar3[1] = in_register_00010374 * in_register_000103b0;
  pfVar3[2] = in_register_00010378 * in_register_000103b0;
  pfVar3[3] = in_vr55 * in_register_000103b0;
  altv207_13(in_vs32,in_vs61);
  puVar4 = (undefined4 *)((int)&local_60 + in_r0 & 0xfffffff0);
  *puVar4 = in_register_00010330;
  puVar4[1] = in_register_00010334;
  puVar4[2] = in_register_00010338;
  puVar4[3] = in_vr51;
  pfVar3 = (float *)((int)&local_60 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_000103e0 + in_register_00010320;
  pfVar3[1] = in_register_000103e4 + in_register_00010324;
  pfVar3[2] = in_register_000103e8 + in_register_00010328;
  pfVar3[3] = in_vr62 + in_vr50;
  *(undefined8 *)(iVar5 + 0x7620) = local_60;
  altv207_13(in_vs32,auVar6);
  *(ulonglong *)(iVar5 + 0x7628) = CONCAT44(local_58,uVar1);
  puVar4 = (undefined4 *)((int)&local_70 + in_r0 & 0xfffffff0);
  *puVar4 = in_register_00010300;
  puVar4[1] = in_register_00010304;
  puVar4[2] = in_register_00010308;
  puVar4[3] = in_vr48;
  *(undefined4 *)(iVar5 + 0x7624) = 0;
  *(undefined8 *)(iVar5 + 0x7610) = local_70;
  *(undefined4 *)(iVar5 + 0x7614) = 0;
  *(undefined8 *)(iVar5 + 0x7618) = local_68;
  return;
}

