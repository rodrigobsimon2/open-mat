// rea decompile_all
// name: FUN_82bf4610
// address: 0x82bf4610
// body: available
// range: 0x82bf4610-0x82bf478b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 414f5bb2cff220bad540e39d9f638deebefcf12271b43b1f0bd0e322c999faf7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/keyframe_controller_probe/seeds.tsv (sha256 efee268fa5ad8eba37fea0df6a03969a18dc3529ff56bc7a7461cba72c2610e2: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bf4610(int param_1,int param_2)

{
  float *pfVar1;
  undefined4 *puVar2;
  int in_r0;
  undefined1 in_vs32 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 auVar3 [16];
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined1 auStack_30 [24];
  
  FUN_82efcac0(param_2,param_1 + 0x14b0,0x3f0);
  auVar3 = altv207_13(in_vs32,in_vs43);
  altv207_13(auVar3,in_vs42);
  pfVar1 = (float *)((uint)(auStack_30 + in_r0) & 0xfffffff0);
  *pfVar1 = in_register_000103e0 * in_register_000103f0;
  pfVar1[1] = in_register_000103e4 * in_register_000103f4;
  pfVar1[2] = in_register_000103e8 * in_register_000103f8;
  pfVar1[3] = in_vr62 * in_vr63;
  altv207_13(in_vs32,in_vs40);
  puVar2 = (undefined4 *)(in_r0 + param_2 + 400 & 0xfffffff0);
  *puVar2 = in_register_000103c0;
  puVar2[1] = in_register_000103c4;
  puVar2[2] = in_register_000103c8;
  puVar2[3] = in_vr60;
  if (*(int *)(param_2 + 0x2a0) != 0) {
    *(float *)(param_2 + 0x2c0) = *(float *)(param_1 + 0x24a0) + *(float *)(param_2 + 0x2c0);
    *(float *)(param_2 + 0x2c8) = *(float *)(param_1 + 0x24a8) + *(float *)(param_2 + 0x2c8);
  }
  if (*(int *)(param_2 + 0x2a4) != 0) {
    *(float *)(param_2 + 0x2d0) = *(float *)(param_1 + 0x24a0) + *(float *)(param_2 + 0x2d0);
    *(float *)(param_2 + 0x2d8) = *(float *)(param_1 + 0x24a8) + *(float *)(param_2 + 0x2d8);
  }
  if (*(int *)(param_2 + 0x2a8) != 0) {
    *(float *)(param_2 + 0x2e0) = *(float *)(param_1 + 0x24a0) + *(float *)(param_2 + 0x2e0);
    *(float *)(param_2 + 0x2e8) = *(float *)(param_1 + 0x24a8) + *(float *)(param_2 + 0x2e8);
  }
  if (*(int *)(param_2 + 0x2ac) != 0) {
    *(float *)(param_2 + 0x2f0) = *(float *)(param_1 + 0x24a0) + *(float *)(param_2 + 0x2f0);
    *(float *)(param_2 + 0x2f8) = *(float *)(param_1 + 0x24a8) + *(float *)(param_2 + 0x2f8);
  }
  if (*(int *)(param_2 + 0x2b0) != 0) {
    *(float *)(param_2 + 0x300) = *(float *)(param_1 + 0x24a0) + *(float *)(param_2 + 0x300);
    *(float *)(param_2 + 0x308) = *(float *)(param_1 + 0x24a8) + *(float *)(param_2 + 0x308);
  }
  if (*(int *)(param_2 + 0x2b4) != 0) {
    *(float *)(param_2 + 0x310) = *(float *)(param_1 + 0x24a0) + *(float *)(param_2 + 0x310);
    *(float *)(param_2 + 0x318) = *(float *)(param_1 + 0x24a8) + *(float *)(param_2 + 0x318);
  }
  return;
}

