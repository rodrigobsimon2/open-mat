// rea decompile_all
// name: FUN_82e172c8
// address: 0x82e172c8
// body: available
// range: 0x82e172c8-0x82e1736f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82e172c8(undefined8 param_1)

{
  undefined4 *puVar1;
  float *pfVar2;
  int in_r0;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 auVar3 [16];
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  float in_vr56;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  undefined4 in_register_000103b0;
  undefined4 in_register_000103b4;
  undefined4 in_register_000103b8;
  undefined4 in_vr59;
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined4 in_register_000103e0;
  undefined4 in_register_000103e4;
  undefined4 in_register_000103e8;
  undefined4 in_vr62;
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  undefined1 auStack_60 [16];
  undefined1 auStack_50 [16];
  undefined1 auStack_40 [16];
  undefined1 auStack_30 [16];
  undefined1 auStack_20 [16];
  
  auVar3 = altv207_13(in_vs32,in_vs37);
  altv207_13(in_vs32,in_vs36);
  altv207_13(in_vs36,in_vs42);
  altv207_13(in_vs32,in_vs41);
  altv207_13(in_vs36,in_vs40);
  altv207_13(in_vs36,in_vs39);
  puVar1 = (undefined4 *)((uint)(auStack_40 + in_r0) & 0xfffffff0);
  *puVar1 = in_register_000103d0;
  puVar1[1] = in_register_000103d4;
  puVar1[2] = in_register_000103d8;
  puVar1[3] = in_vr61;
  puVar1 = (undefined4 *)(in_r0 + (int)param_1 & 0xfffffff0);
  *puVar1 = in_register_000103a0;
  puVar1[1] = in_register_000103a4;
  puVar1[2] = in_register_000103a8;
  puVar1[3] = in_vr58;
  puVar1 = (undefined4 *)((uint)(auStack_50 + in_r0) & 0xfffffff0);
  *puVar1 = in_register_000103e0;
  puVar1[1] = in_register_000103e4;
  puVar1[2] = in_register_000103e8;
  puVar1[3] = in_vr62;
  puVar1 = (undefined4 *)((uint)(auStack_30 + in_r0) & 0xfffffff0);
  *puVar1 = in_register_000103b0;
  puVar1[1] = in_register_000103b4;
  puVar1[2] = in_register_000103b8;
  puVar1[3] = in_vr59;
  puVar1 = (undefined4 *)((uint)(auStack_60 + in_r0) & 0xfffffff0);
  *puVar1 = in_register_000103f0;
  puVar1[1] = in_register_000103f4;
  puVar1[2] = in_register_000103f8;
  puVar1[3] = in_vr63;
  puVar1 = (undefined4 *)((uint)(auStack_20 + in_r0) & 0xfffffff0);
  *puVar1 = in_register_000103c0;
  puVar1[1] = in_register_000103c4;
  puVar1[2] = in_register_000103c8;
  puVar1[3] = in_vr60;
  func_0x824bcc10(auStack_60,auStack_50,auStack_60,auStack_50,0x30,0x20);
  altv207_13(in_vs32,auVar3);
  altv207_13(in_vs32,in_vs40);
  pfVar2 = (float *)(in_r0 + (int)param_1 & 0xfffffff0);
  *pfVar2 = in_register_00010390 + in_register_00010380;
  pfVar2[1] = in_register_00010394 + in_register_00010384;
  pfVar2[2] = in_register_00010398 + in_register_00010388;
  pfVar2[3] = in_vr57 + in_vr56;
  return param_1;
}

