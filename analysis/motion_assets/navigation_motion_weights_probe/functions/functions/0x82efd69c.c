// rea decompile_all
// name: FUN_82efd69c
// address: 0x82efd69c
// body: available
// range: 0x82efd69c-0x82efd6c7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 51c90e607454e6e1c2aa41673657ca07efe5c92eeb320b030becc2fc75ceb184
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_motion_weights_probe/seeds.tsv (sha256 0d29c2fc7e4289891e26c675512f04299e241d195f247e1a57e9ab2560a363fa: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82efd69c(void)

{
  undefined4 *puVar1;
  int in_r12;
  undefined4 in_register_000107b0;
  undefined4 in_register_000107b4;
  undefined4 in_register_000107b8;
  undefined4 in_vr123;
  undefined4 in_register_000107c0;
  undefined4 in_register_000107c4;
  undefined4 in_register_000107c8;
  undefined4 in_vr124;
  undefined4 in_register_000107d0;
  undefined4 in_register_000107d4;
  undefined4 in_register_000107d8;
  undefined4 in_vr125;
  undefined4 in_register_000107e0;
  undefined4 in_register_000107e4;
  undefined4 in_register_000107e8;
  undefined4 in_vr126;
  undefined4 in_register_000107f0;
  undefined4 in_register_000107f4;
  undefined4 in_register_000107f8;
  undefined4 in_vr127;
  
  puVar1 = (undefined4 *)(in_r12 - 0x50U & 0xfffffff0);
  *puVar1 = in_register_000107b0;
  puVar1[1] = in_register_000107b4;
  puVar1[2] = in_register_000107b8;
  puVar1[3] = in_vr123;
  puVar1 = (undefined4 *)(in_r12 - 0x40U & 0xfffffff0);
  *puVar1 = in_register_000107c0;
  puVar1[1] = in_register_000107c4;
  puVar1[2] = in_register_000107c8;
  puVar1[3] = in_vr124;
  puVar1 = (undefined4 *)(in_r12 - 0x30U & 0xfffffff0);
  *puVar1 = in_register_000107d0;
  puVar1[1] = in_register_000107d4;
  puVar1[2] = in_register_000107d8;
  puVar1[3] = in_vr125;
  puVar1 = (undefined4 *)(in_r12 - 0x20U & 0xfffffff0);
  *puVar1 = in_register_000107e0;
  puVar1[1] = in_register_000107e4;
  puVar1[2] = in_register_000107e8;
  puVar1[3] = in_vr126;
  puVar1 = (undefined4 *)(in_r12 - 0x10U & 0xfffffff0);
  *puVar1 = in_register_000107f0;
  puVar1[1] = in_register_000107f4;
  puVar1[2] = in_register_000107f8;
  puVar1[3] = in_vr127;
  return;
}

