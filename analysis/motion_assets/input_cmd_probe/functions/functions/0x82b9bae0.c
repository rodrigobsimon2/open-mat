// rea decompile_all
// name: entry
// address: 0x82b9bae0
// body: available
// range: 0x82b9bae0-0x82b9bb4b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e7206e82e86098379400532d9fa4b35580ea1d1e3148129442af2abdaa83c4f7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/input_cmd_probe/seeds.tsv (sha256 4f34cedf903126cc3b5fe42d2350dfb747129681bec3ada554ebf87764bca3a2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int entry(int param_1)

{
  char cVar2;
  int iVar1;
  
  iVar1 = *(int *)(*(int *)(param_1 + 0x6ee4) + 0x550);
  if ((iVar1 == 0) &&
     ((cVar2 = func_0x82904660(param_1 + 0x59d4), cVar2 == '\0' ||
      (iVar1 = *(int *)(*(int *)(param_1 + 0x6f14) + 0x550), iVar1 == 0)))) {
    iVar1 = 0;
  }
  return iVar1;
}

