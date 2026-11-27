// rea decompile_all
// name: FUN_82df1f28
// address: 0x82df1f28
// body: available
// range: 0x82df1f28-0x82df2007 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e8955c3b604cc04a2a6585b056d4fe12790b60984f0e3690192c9bb1b210905a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/cage_and_yanm_probe/seeds.tsv (sha256 2a37ddcaeb963077828c787af6c8a87ba6114f8a8d56323462b74dd9ab03ebd4: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82df1f28(int param_1)

{
  if ((((DAT_833dfa74 != 0) && (*(int *)(DAT_833dfa74 + 4) != 0)) && (*(int *)(param_1 + 0x34) != 0)
      ) && (*(int *)(param_1 + 0x3c) == 0)) {
    FUN_82df1e18();
    FUN_82df1e88();
    FUN_82df1d70();
    if (*(float *)(param_1 + 0x48) < 1e+06) {
      *(float *)(param_1 + 0x48) = DAT_833c80f0 * DAT_8333a044 + *(float *)(param_1 + 0x48);
    }
    *(int *)(DAT_833dfa74 + 8) = param_1;
    func_0x827b4f60(*(undefined4 *)(DAT_833dfa74 + 4),0xffffffff82154ec4);
    func_0x827b5228(*(undefined4 *)(DAT_833dfa74 + 4),0xffffffffffffd8ee);
    func_0x827b58f8(*(undefined4 *)(DAT_833dfa74 + 4),0,0);
  }
  return;
}

