// rea decompile_all
// name: FUN_82b99578
// address: 0x82b99578
// body: available
// range: 0x82b99578-0x82b99627 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aab63a7b9ba5a95f68241363faa767dd0eba164c6bb0653ddb9521f5fd2e35f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_query_probe/seeds.tsv (sha256 c63c61d36c683e6376aec40bcf3f5c550e155b5b31f3ad7d8d9c3ebad6bc1c3d: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82b99578(undefined8 param_1,int param_2)

{
  int iVar1;
  undefined8 uVar2;
  
  if (param_2 != 0) {
    iVar1 = *(int *)(param_2 + 0x14);
    if (iVar1 == 0) {
      if (DAT_83577bdc != 0) {
        uVar2 = func_0x82ef14c8(DAT_83577bdc,*(undefined2 *)(param_2 + 0x10));
        return uVar2;
      }
    }
    else if (DAT_83577770 != 0) {
      if (*(int *)(iVar1 + 8) == 1) {
        uVar2 = func_0x82ef14c8(DAT_83577770,*(undefined2 *)(iVar1 + 0x54));
        return uVar2;
      }
      if (*(int *)(iVar1 + 8) == 2) {
        uVar2 = func_0x82ef14c8(DAT_83577770,*(undefined2 *)(iVar1 + 0x34));
        return uVar2;
      }
    }
  }
  return 0;
}

