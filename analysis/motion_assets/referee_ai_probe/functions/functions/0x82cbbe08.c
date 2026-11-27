// rea decompile_all
// name: FUN_82cbbe08
// address: 0x82cbbe08
// body: available
// range: 0x82cbbe08-0x82cbbf3b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cbbe08(undefined8 param_1,int param_2)

{
  float *pfVar1;
  undefined4 *puVar2;
  int in_r0;
  int iVar3;
  undefined8 uVar4;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs42 [16];
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103e0;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined8 local_50;
  undefined8 local_48;
  undefined1 auStack_40 [12];
  undefined4 local_34;
  undefined1 auStack_30 [16];
  undefined1 auStack_20 [16];
  
  if ((param_2 < 0) || (9 < param_2)) {
    iVar3 = 0;
  }
  else {
    iVar3 = *(int *)((param_2 + 0x5f) * 4 + DAT_83574a08);
  }
  local_50 = *(undefined8 *)(iVar3 + 0x50);
  local_48 = *(undefined8 *)(iVar3 + 0x58);
  func_0x82d68f60(auStack_40);
  iVar3 = DAT_83574a08;
  altv207_13(in_vs32,in_vs35);
  altv300_21(in_vs32,in_vs38);
  altv207_13(in_vs32,in_vs36);
  pfVar1 = (float *)((uint)(auStack_40 + in_r0) & 0xfffffff0);
  *pfVar1 = in_register_000103f0 * in_register_000103e0;
  pfVar1[1] = in_register_000103f4 * in_register_000103e0;
  pfVar1[2] = in_register_000103f8 * in_register_000103e0;
  pfVar1[3] = in_vr63 * in_register_000103e0;
  altv207_13(in_vs32,in_vs42);
  pfVar1 = (float *)((uint)(auStack_40 + in_r0) & 0xfffffff0);
  *pfVar1 = in_register_000103c0 + in_register_000103a0;
  pfVar1[1] = in_register_000103c4 + in_register_000103a4;
  pfVar1[2] = in_register_000103c8 + in_register_000103a8;
  pfVar1[3] = in_vr60 + in_vr58;
  local_34 = local_48._4_4_;
  altv207_13(in_vs32,in_vs40);
  puVar2 = (undefined4 *)((uint)(auStack_30 + in_r0) & 0xfffffff0);
  *puVar2 = in_register_00010380;
  puVar2[1] = in_register_00010384;
  puVar2[2] = in_register_00010388;
  puVar2[3] = in_vr56;
  if (*(int *)(iVar3 + 0x294) != 0) {
    iVar3 = func_0x82cff828(*(int *)(iVar3 + 0x294),&local_50,auStack_30,auStack_20,0,0,0,0);
    if (iVar3 != 0) {
      uVar4 = func_0x8279e090(&local_50,auStack_20);
      return uVar4;
    }
  }
  return 0;
}

