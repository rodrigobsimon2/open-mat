// rea decompile_all
// name: FUN_82ef0e48
// address: 0x82ef0e48
// body: available
// range: 0x82ef0e48-0x82ef0f53 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aab63a7b9ba5a95f68241363faa767dd0eba164c6bb0653ddb9521f5fd2e35f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_query_probe/seeds.tsv (sha256 c63c61d36c683e6376aec40bcf3f5c550e155b5b31f3ad7d8d9c3ebad6bc1c3d: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ef0e48(int param_1,int param_2)

{
  uint uVar1;
  
  if (param_1 == 0) {
    return;
  }
  if (param_2 == 0) {
    return;
  }
  if (*(int *)(param_2 + 8) == 1) {
    uVar1 = *(uint *)(param_2 + 0x48) << 0x14;
    if ((int)(uVar1 | *(uint *)(param_2 + 0x48) >> 0xc) >> 0x18 != -1) {
      *(char *)(param_1 + 0x1d) = (char)(uVar1 >> 0x18);
    }
    if (*(int *)(param_2 + 0x4c) != -1) {
      *(int *)(param_1 + 8) = *(int *)(param_2 + 0x4c);
    }
    if (*(int *)(param_2 + 0x50) != -1) {
      *(int *)(param_1 + 0xc) = *(int *)(param_2 + 0x50);
    }
    if ((*(uint *)(param_2 + 0x48) & 0xc) == 0xc) goto LAB_82ef0f28;
    uVar1 = (int)*(uint *)(param_2 + 0x48) >> 2;
  }
  else {
    if (*(int *)(param_2 + 8) != 2) goto LAB_82ef0f28;
    if (*(char *)(param_2 + 0x38) != -1) {
      *(char *)(param_1 + 0x1d) = *(char *)(param_2 + 0x38);
    }
    if (*(int *)(param_2 + 0x2c) != -1) {
      *(int *)(param_1 + 8) = *(int *)(param_2 + 0x2c);
    }
    if (*(int *)(param_2 + 0x30) != -1) {
      *(int *)(param_1 + 0xc) = *(int *)(param_2 + 0x30);
    }
    if ((*(uint *)(param_2 + 0x38) & 0xc00000) == 0xc00000) goto LAB_82ef0f28;
    uVar1 = (int)*(uint *)(param_2 + 0x38) >> 0x16;
  }
  *(uint *)(param_1 + 0x1c) = (uVar1 & 1) << 9 | *(uint *)(param_1 + 0x1c) & 0xfffffdff;
LAB_82ef0f28:
  *(int *)(param_1 + 0x14) = param_2;
  func_0x8224e298(param_1,param_2 + 0x10);
  *(undefined1 *)(param_1 + 0x1c) = 0;
  return;
}

