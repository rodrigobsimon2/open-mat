// rea decompile_all
// name: FUN_82cbc1e0
// address: 0x82cbc1e0
// body: available
// range: 0x82cbc1e0-0x82cbc3b7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cbc1e0(void)

{
  float *pfVar1;
  undefined4 *puVar2;
  int in_r0;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined4 in_register_000102e0;
  undefined4 in_register_000102e4;
  undefined4 in_register_000102e8;
  undefined4 in_vr46;
  undefined4 in_register_000102f0;
  undefined4 in_register_000102f4;
  undefined4 in_register_000102f8;
  undefined4 in_vr47;
  undefined4 in_register_00010300;
  undefined4 in_register_00010304;
  undefined4 in_register_00010308;
  undefined4 in_vr48;
  undefined4 in_register_00010310;
  undefined4 in_register_00010314;
  undefined4 in_register_00010318;
  undefined4 in_vr49;
  undefined4 in_register_00010350;
  undefined4 in_register_00010354;
  undefined4 in_register_00010358;
  undefined4 in_vr53;
  undefined4 in_register_00010360;
  undefined4 in_register_00010364;
  undefined4 in_register_00010368;
  undefined4 in_vr54;
  undefined4 in_register_00010370;
  undefined4 in_register_00010374;
  undefined4 in_register_00010378;
  undefined4 in_vr55;
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  float local_70 [2];
  float local_68;
  float local_60 [2];
  float local_58;
  float local_50 [2];
  float local_48;
  float local_40 [2];
  float local_38;
  
  FUN_82efc908();
  altv207_13(in_vs32,in_vs41);
  altv207_13(in_vs32,in_vs43);
  auVar3 = altv207_13(in_vs32,in_vs42);
  pfVar1 = (float *)((int)local_70 + in_r0 & 0xfffffff0);
  *pfVar1 = in_register_000103d0 - in_register_000103f0;
  pfVar1[1] = in_register_000103d4 - in_register_000103f4;
  pfVar1[2] = in_register_000103d8 - in_register_000103f8;
  pfVar1[3] = in_vr61 - in_vr63;
  altv207_13(in_vs32,in_vs39);
  pfVar1 = (float *)((int)local_60 + in_r0 & 0xfffffff0);
  *pfVar1 = in_register_000103d0 - in_register_000103f0;
  pfVar1[1] = in_register_000103d4 - in_register_000103f4;
  pfVar1[2] = in_register_000103d8 - in_register_000103f8;
  pfVar1[3] = in_vr61 - in_vr63;
  altv207_13(in_vs32,in_vs35);
  auVar4 = altv207_13(in_vs32,in_vs42);
  pfVar1 = (float *)((int)local_70 + in_r0 & 0xfffffff0);
  *pfVar1 = in_register_000103c0 - in_register_000103f0;
  pfVar1[1] = in_register_000103c4 - in_register_000103f4;
  pfVar1[2] = in_register_000103c8 - in_register_000103f8;
  pfVar1[3] = in_vr60 - in_vr63;
  altv207_13(in_vs32,in_vs36);
  puVar2 = (undefined4 *)((int)local_70 + in_r0 & 0xfffffff0);
  *puVar2 = in_register_00010370;
  puVar2[1] = in_register_00010374;
  puVar2[2] = in_register_00010378;
  puVar2[3] = in_vr55;
  pfVar1 = (float *)((int)local_60 + in_r0 & 0xfffffff0);
  *pfVar1 = in_register_000103e0 - in_register_000103f0;
  pfVar1[1] = in_register_000103e4 - in_register_000103f4;
  pfVar1[2] = in_register_000103e8 - in_register_000103f8;
  pfVar1[3] = in_vr62 - in_vr63;
  altv207_13(in_vs32,auVar3);
  puVar2 = (undefined4 *)((int)local_60 + in_r0 & 0xfffffff0);
  *puVar2 = in_register_00010380;
  puVar2[1] = in_register_00010384;
  puVar2[2] = in_register_00010388;
  puVar2[3] = in_vr56;
  puVar2 = (undefined4 *)((int)local_50 + in_r0 & 0xfffffff0);
  *puVar2 = in_register_00010360;
  puVar2[1] = in_register_00010364;
  puVar2[2] = in_register_00010368;
  puVar2[3] = in_vr54;
  puVar2 = (undefined4 *)((int)local_40 + in_r0 & 0xfffffff0);
  *puVar2 = in_register_00010350;
  puVar2[1] = in_register_00010354;
  puVar2[2] = in_register_00010358;
  puVar2[3] = in_vr53;
  if ((local_60[0] * local_38 - local_40[0] * local_58) *
      (local_50[0] * local_68 - local_70[0] * local_48) < 0.0) {
    pfVar1 = (float *)((int)local_40 + in_r0 & 0xfffffff0);
    *pfVar1 = in_register_000103c0 - in_register_000103e0;
    pfVar1[1] = in_register_000103c4 - in_register_000103e4;
    pfVar1[2] = in_register_000103c8 - in_register_000103e8;
    pfVar1[3] = in_vr60 - in_vr62;
    altv207_13(in_vs32,in_vs41);
    pfVar1 = (float *)((int)local_40 + in_r0 & 0xfffffff0);
    *pfVar1 = in_register_000103f0 - in_register_000103e0;
    pfVar1[1] = in_register_000103f4 - in_register_000103e4;
    pfVar1[2] = in_register_000103f8 - in_register_000103e8;
    pfVar1[3] = in_vr63 - in_vr62;
    pfVar1 = (float *)((int)local_50 + in_r0 & 0xfffffff0);
    *pfVar1 = in_register_000103c0 - in_register_000103e0;
    pfVar1[1] = in_register_000103c4 - in_register_000103e4;
    pfVar1[2] = in_register_000103c8 - in_register_000103e8;
    pfVar1[3] = in_vr60 - in_vr62;
    altv207_13(in_vs32,in_vs38);
    puVar2 = (undefined4 *)((int)local_60 + in_r0 & 0xfffffff0);
    *puVar2 = in_register_00010310;
    puVar2[1] = in_register_00010314;
    puVar2[2] = in_register_00010318;
    puVar2[3] = in_vr49;
    altv207_13(in_vs32,in_vs40);
    pfVar1 = (float *)((int)local_50 + in_r0 & 0xfffffff0);
    *pfVar1 = in_register_000103d0 - in_register_000103e0;
    pfVar1[1] = in_register_000103d4 - in_register_000103e4;
    pfVar1[2] = in_register_000103d8 - in_register_000103e8;
    pfVar1[3] = in_vr61 - in_vr62;
    altv207_13(in_vs32,auVar4);
    puVar2 = (undefined4 *)((int)local_50 + in_r0 & 0xfffffff0);
    *puVar2 = in_register_00010300;
    puVar2[1] = in_register_00010304;
    puVar2[2] = in_register_00010308;
    puVar2[3] = in_vr48;
    puVar2 = (undefined4 *)((int)local_40 + in_r0 & 0xfffffff0);
    *puVar2 = in_register_000102e0;
    puVar2[1] = in_register_000102e4;
    puVar2[2] = in_register_000102e8;
    puVar2[3] = in_vr46;
    puVar2 = (undefined4 *)((int)local_70 + in_r0 & 0xfffffff0);
    *puVar2 = in_register_000102f0;
    puVar2[1] = in_register_000102f4;
    puVar2[2] = in_register_000102f8;
    puVar2[3] = in_vr47;
    if ((local_50[0] * local_38 - local_40[0] * local_48) *
        (local_60[0] * local_68 - local_70[0] * local_58) < 0.0) {
      return 1;
    }
  }
  return 0;
}

