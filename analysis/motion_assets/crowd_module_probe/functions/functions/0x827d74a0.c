// rea decompile_all
// name: FUN_827d74a0
// address: 0x827d74a0
// body: available
// range: 0x827d74a0-0x827d7533 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_827d74a0(int *param_1)

{
  uint uVar1;
  char cVar3;
  int iVar2;
  
  uVar1 = (param_1[1] - *param_1) / 0x14;
  if (((uVar1 < (uint)param_1[2]) || (cVar3 = FUN_827d72f8(param_1,4), cVar3 != '\0')) &&
     (uVar1 < (uint)param_1[2])) {
    if (param_1[1] != 0) {
      func_0x82f19f88();
    }
    iVar2 = param_1[1];
    param_1[1] = iVar2 + 0x14;
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}

