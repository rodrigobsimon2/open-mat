// rea decompile_all
// name: FUN_82efe360
// address: 0x82efe360
// body: available
// range: 0x82efe360-0x82efe393 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8461920107c6f3ed9fd68a676155a83c135b246d99704ebf7b64b95358379af6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_cycle_events_probe/seeds.tsv (sha256 2b80a958e3ecfd524608f41c73e6fb978c28ff17b728464aecd5f65ee674b420: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82efe360(void)

{
  undefined8 in_r0;
  
  if (pcRam83577c24 != (code *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x82efe388. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*pcRam83577c24)(0,0,0,0,0);
    return;
  }
  trapWord(0x1f,in_r0,0x16);
  return;
}

