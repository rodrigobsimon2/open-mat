// rea decompile_all
// name: FUN_82e16058
// address: 0x82e16058
// body: available
// range: 0x82e16058-0x82e16147 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e16058(undefined8 param_1,longlong param_2,uint param_3)

{
  longlong lVar1;
  ulonglong uVar2;
  longlong lVar3;
  uint *puVar4;
  uint local_a0 [40];
  
  lVar1 = FUN_82efc900();
  local_a0[3] = 3;
  local_a0[4] = 4;
  local_a0[0xd] = 3;
  local_a0[0xe] = 4;
  local_a0[2] = 2;
  local_a0[0] = 0;
  local_a0[5] = 5;
  local_a0[6] = 6;
  local_a0[7] = 7;
  local_a0[8] = 8;
  local_a0[9] = 9;
  local_a0[10] = 10;
  uVar2 = 1;
  local_a0[0xb] = 0xb;
  puVar4 = local_a0;
  local_a0[0xc] = 0xc;
  local_a0[1] = 1;
  lVar3 = 0x17;
  local_a0[0xf] = 5;
  local_a0[0x10] = 6;
  local_a0[0x11] = 7;
  local_a0[0x12] = 8;
  local_a0[0x13] = 9;
  local_a0[0x14] = 10;
  local_a0[0x15] = 0xb;
  local_a0[0x16] = 0xc;
  do {
    if (((uint)uVar2 & param_3) != 0) {
      FUN_82efcac0(lVar1,(ulonglong)*puVar4 * 0x38 + param_2,0x38);
    }
    lVar3 = lVar3 + -1;
    lVar1 = lVar1 + 0x38;
    puVar4 = puVar4 + 1;
    uVar2 = (uVar2 & 0x7fffffff) << 1 | uVar2 >> 0x1f;
  } while (lVar3 != 0);
  return;
}

