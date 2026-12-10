// rea decompile_all
// name: FUN_822c2188
// address: 0x822c2188
// body: available
// range: 0x822c2188-0x822c222b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6d72d855cd4293c21836daa270cbe807907e5e873e81f890e5cc9e8156048c83
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony6_probe/seeds.tsv (sha256 7e7896bb7aeb9a98731b49ec2149e5ea2b3f4dbd9ebab2e1fe0bef52c58baaa3: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_822c2188(int param_1,int param_2)

{
  float fVar1;
  uint uVar2;
  
  if ((param_2 < 0) || (1 < param_2)) {
    return 0xffffffff;
  }
  fVar1 = *(float *)((param_2 + 0x49) * 4 + param_1);
  if (-1 < *(int *)((param_2 + 0x45) * 4 + param_1)) {
    if (fVar1 <= *(float *)(param_1 + 0xfc)) {
      return 7;
    }
    if (*(float *)(param_1 + 0xf8) < fVar1) {
      return 5;
    }
    return 6;
  }
  if (fVar1 <= *(float *)(param_1 + 0xfc)) {
    return 4;
  }
  uVar2 = *(uint *)(param_2 * 0x3c + param_1 + 0x20);
  if (*(float *)(param_1 + 0xf8) < fVar1) {
    return uVar2 >> 10 & 1;
  }
  return uVar2 >> 10 & 1 | 2;
}

