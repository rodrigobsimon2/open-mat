// rea decompile_all
// name: FUN_822c42b0
// address: 0x822c42b0
// body: available
// range: 0x822c42b0-0x822c4347 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 20ef01729c8cbbc0a14e64cb0ec53f800fffafbb88150e01c0ce2f9ce5313c9c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony5_probe/seeds.tsv (sha256 83ebfa96be2c29bc104f32ff3b844468f7cb08dee8703c37d99532b03614f58a: 17 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 16 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_822c42b0(int param_1)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0x15c);
  if (iVar2 < 0) {
    return 0xffffffff;
  }
  if (1 < iVar2) {
    return 0xffffffff;
  }
  iVar2 = iVar2 * 0x3c;
  if (*(int *)(param_1 + 0x164) == 0) {
    uVar1 = *(uint *)(iVar2 + param_1 + 0x10) >> 2 & 0x3f;
  }
  else if (DAT_83574914 == 0) {
    uVar1 = *(uint *)(iVar2 + param_1 + 0x30);
    if (*(int *)(param_1 + 0xcc) == 0) {
      uVar1 = uVar1 >> 0x16;
    }
    else {
      uVar1 = uVar1 >> 0xc & 0x3ff;
    }
  }
  else {
    uVar1 = *(uint *)(iVar2 + param_1 + 0x30) >> 2 & 0x3ff;
  }
  if (uVar1 != 0) {
    return uVar1;
  }
  return 3;
}

