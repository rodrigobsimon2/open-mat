// rea decompile_all
// name: FUN_8275ceb8
// address: 0x8275ceb8
// body: available
// range: 0x8275ceb8-0x8275d07b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a00a4bdeef7960a654028559a5f94ab7b593b49d8c971ab906e0708959d7c752
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_collision_tick_probe/seeds.tsv (sha256 66691f47b9586e058889fb190d2c62ec9154eba31cd25c2f764a84f9ae1b67b2: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 0 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 1 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8275ceb8(undefined4 *param_1)

{
  undefined4 *puVar1;
  longlong lVar2;
  
  param_1[4] = 1;
  param_1[0x25] = 1;
  param_1[0x2a] = 1;
  param_1[0x1e] = 0x447a0000;
  param_1[0x3a] = 1;
  param_1[0x1f] = 0x42c80000;
  param_1[0x20] = 0x44fa0000;
  param_1[0x1d] = 0;
  param_1[0x21] = 0x3f000000;
  param_1[0x33] = 0;
  param_1[0x22] = 0x43fa0000;
  param_1[6] = 0;
  param_1[0x23] = 0x44bb8000;
  param_1[0x24] = 0x3f800000;
  param_1[0x26] = 0;
  param_1[0x27] = 0x3f800000;
  param_1[0x28] = 0x41f00000;
  puVar1 = param_1 + 0x44;
  param_1[0x29] = 0x3f19999a;
  param_1[0x2b] = 0x3f99999a;
  param_1[0x2c] = 0x3dcccccd;
  param_1[0x2d] = 0x3dcccccd;
  param_1[0x2e] = 0x3f800000;
  param_1[0x2f] = 0x3eb33333;
  param_1[0x34] = 0x3de147ae;
  param_1[0x35] = 0x3e2e147b;
  param_1[0x38] = 0x3f828f5c;
  param_1[0x39] = 0x3f800000;
  param_1[0x30] = 0x3f800000;
  param_1[0x31] = 0x3f800000;
  param_1[0x32] = 0x3f800000;
  param_1[0xb] = 0x3f800000;
  param_1[10] = 0x3f800000;
  param_1[0x10] = 0;
  param_1[0x11] = 0;
  param_1[0x12] = 0;
  param_1[0x13] = 0;
  param_1[0x14] = 0x3f000000;
  param_1[0x15] = 0x3e99999a;
  param_1[0x16] = 0;
  param_1[0x17] = 0;
  param_1[5] = 0;
  param_1[0xc] = 0x3f800000;
  lVar2 = 9;
  param_1[7] = 0xbe4ccccd;
  param_1[8] = 0x3dcccccd;
  param_1[9] = 0x3f800000;
  *(undefined8 *)(param_1 + 0x3c) = 0;
  *(undefined8 *)(param_1 + 0x3e) = 0;
  *(undefined8 *)(param_1 + 0x40) = 0;
  *(undefined8 *)(param_1 + 0x42) = 0;
  param_1[0x44] = 0;
  param_1[0x19] = 0;
  param_1[0x1a] = 0;
  param_1[0x3c] = 0;
  param_1[0x1b] = 0x3f800000;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[0x18] = 0;
  do {
    puVar1 = puVar1 + 1;
    *puVar1 = 0;
    lVar2 = lVar2 + -1;
  } while (lVar2 != 0);
  param_1[0x4a] = 10000;
  return;
}

