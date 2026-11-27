// rea decompile_all
// name: FUN_82efd694
// address: 0x82efd694
// body: available
// range: 0x82efd694-0x82efd6c7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ec69310e6fa54f0c629d939c01c86740299604b78cb81859b63ddde4379abd2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stadium_camera_followup_probe/seeds.tsv (sha256 753140768fe53c22a967a85b49f947dcbe682fad66fa2a87d325e0698b9c44cb: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82efd694(void)

{
  undefined4 *puVar1;
  int in_r12;
  undefined4 in_register_000107a0;
  undefined4 in_register_000107a4;
  undefined4 in_register_000107a8;
  undefined4 in_vr122;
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
  
  puVar1 = (undefined4 *)(in_r12 - 0x60U & 0xfffffff0);
  *puVar1 = in_register_000107a0;
  puVar1[1] = in_register_000107a4;
  puVar1[2] = in_register_000107a8;
  puVar1[3] = in_vr122;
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

