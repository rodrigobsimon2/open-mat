// rea decompile_all
// name: FUN_82ba1540
// address: 0x82ba1540
// body: available
// range: 0x82ba1540-0x82ba15cf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fbfae1d891b8da7dd8fc7d544db958ba7c177f762a5cc8ba907cf3cf77288d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_lookup_probe/seeds.tsv (sha256 531dbe140b5c71a1b9d8847e1807a6b354462d484f03f8c31371101a6e115625: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ba1540(int param_1)

{
  short sVar1;
  int iVar2;
  
  if ((*(int *)(param_1 + 0xef0) != 0) && (iVar2 = func_0x822c1278(), iVar2 != 0)) {
    sVar1 = *(short *)(iVar2 + 2);
    if ((sVar1 == 8) || (sVar1 == 9)) {
      if (*(short *)(iVar2 + 10) == 0x269) {
        return 0;
      }
    }
    else if (((sVar1 == 6) || (sVar1 == 7)) && (*(short *)(iVar2 + 8) == 0x205)) {
      return 0;
    }
  }
  return 1;
}

