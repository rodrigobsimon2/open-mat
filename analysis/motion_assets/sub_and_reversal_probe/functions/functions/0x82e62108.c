// rea decompile_all
// name: FUN_82e62108
// address: 0x82e62108
// body: available
// range: 0x82e62108-0x82e62197 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: bedc63f0e7944ecf028eda00b15ab1d409dfacf888932f09c099f2f1aea83d2d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_and_reversal_probe/seeds.tsv (sha256 0e8eddfc4b120f0b18d5296a24432d09765d84431f6c041ecc50f0397a9f20ee: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82e62108(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar1 = func_0x82c911b0(*(undefined4 *)(param_2 + 0x426c));
  iVar2 = *(int *)(param_1 + 0x20);
  if (*(int *)(param_1 + 0x10) != iVar1) {
    iVar1 = 0;
    piVar3 = &DAT_82158550;
    while (iVar2 != *piVar3) {
      piVar3 = piVar3 + 2;
      iVar1 = iVar1 + 1;
      if (-0x7dea7a71 < (int)piVar3) {
        return iVar2;
      }
    }
    iVar2 = *(int *)(&UNK_82158554 + iVar1 * 8);
  }
  return iVar2;
}

