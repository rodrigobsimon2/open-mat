// rea decompile_all
// name: FUN_82cbb7d0
// address: 0x82cbb7d0
// body: available
// range: 0x82cbb7d0-0x82cbb893 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_82cbb7d0(void)

{
  float fVar1;
  float fVar2;
  float *pfVar3;
  int in_r0;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs61 [16];
  undefined1 auVar4 [16];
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
  undefined1 local_50 [16];
  undefined1 local_40 [64];
  
  FUN_82efc904();
  auVar4 = altv207_13(in_vs35,in_vs39);
  altv207_13(in_vs32,in_vs40);
  altv207_13(in_vs32,in_vs61);
  pfVar3 = (float *)((uint)(local_50 + in_r0) & 0xfffffff0);
  *pfVar3 = in_register_000103d0 - in_register_000103f0;
  pfVar3[1] = in_register_000103d4 - in_register_000103f4;
  pfVar3[2] = in_register_000103d8 - in_register_000103f8;
  pfVar3[3] = in_vr61 - in_vr63;
  pfVar3 = (float *)((uint)(local_40 + in_r0) & 0xfffffff0);
  *pfVar3 = in_register_000103e0 - in_register_000103f0;
  pfVar3[1] = in_register_000103e4 - in_register_000103f4;
  pfVar3[2] = in_register_000103e8 - in_register_000103f8;
  pfVar3[3] = in_vr62 - in_vr63;
  altv207_13(in_vs32,auVar4);
  fVar1 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  altv207_13(in_vs32,in_vs36);
  fVar2 = in_register_000103f0 * in_register_000103f0 + in_register_000103f4 * in_register_000103f4
          + in_register_000103f8 * in_register_000103f8;
  pfVar3 = (float *)((uint)(local_40 + in_r0) & 0xfffffff0);
  *pfVar3 = fVar1;
  pfVar3[1] = fVar1;
  pfVar3[2] = fVar1;
  pfVar3[3] = fVar1;
  pfVar3 = (float *)((uint)(local_40 + in_r0) & 0xfffffff0);
  *pfVar3 = fVar2;
  pfVar3[1] = fVar2;
  pfVar3[2] = fVar2;
  pfVar3[3] = fVar2;
  return 1;
}

