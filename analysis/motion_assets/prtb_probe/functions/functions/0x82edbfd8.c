// rea decompile_all
// name: FUN_82edbfd8
// address: 0x82edbfd8
// body: available
// range: 0x82edbfd8-0x82edc01b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c26c54909a6112caa5e5c9099bc58e24e2224b6e8c7b2df59a1f30607902085f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/prtb_probe/seeds.tsv (sha256 5ce453dfec3dfaab96cea990208b2a5ef8f604679cc28b7fc9ede57f951cd7fd: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82edbfd8(int *param_1,int param_2)

{
  if ((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) {
    return (double)*(float *)(param_2 * 4 + *param_1);
  }
  return (double)*(float *)(param_2 * 4 + param_1[1]);
}

