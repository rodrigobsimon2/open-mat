// rea decompile_all
// name: FUN_82b9a478
// address: 0x82b9a478
// body: available
// range: 0x82b9a478-0x82b9a4e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aab63a7b9ba5a95f68241363faa767dd0eba164c6bb0653ddb9521f5fd2e35f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_query_probe/seeds.tsv (sha256 c63c61d36c683e6376aec40bcf3f5c550e155b5b31f3ad7d8d9c3ebad6bc1c3d: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82b9a478(undefined8 param_1,int param_2)

{
  int iVar1;
  
  iVar1 = FUN_82efc908();
  if ((param_2 == 1) &&
     ((*(int *)(iVar1 + 0x6c38) != 0 || (*(char *)(*(int *)(iVar1 + 0x6ee4) + 0x4d1) != '\0')))) {
    if (*(int *)(*(int *)(iVar1 + 0x6ee4) + 0x580) != 0) {
      iVar1 = *(int *)(iVar1 + 0x6ee4) + 0x24;
      func_0x82235cb0(iVar1,0x92,0);
      func_0x82235cb0(iVar1,0xdf,0);
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

