// rea decompile_all
// name: FUN_82d94160
// address: 0x82d94160
// body: available
// range: 0x82d94160-0x82d9422f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 055b7e3a179519bdc1f0dd03f164d0b26e7ae5be75e721640722c1603f457c50
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ai_tree_probe/seeds.tsv (sha256 73699ca58ecaef098535245f5c3254dd9d287c1de09921511bbbdb74bed393ba: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d94160(int param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (((*(int *)(param_1 + 0x24) != 0) && (*(int *)(param_1 + 0x44) != 0)) &&
     (func_0x82d93640(), *(int *)(*(int *)(param_1 + 0x44) + 0x72c) != 0)) {
    iVar4 = *(int *)(param_1 + 0x24);
    iVar2 = 0;
    if (0 < *(int *)(iVar4 + 8)) {
      iVar3 = 0;
      do {
        iVar4 = *(int *)(iVar4 + 4) + iVar3;
        sVar1 = *(short *)(iVar4 + 0x2c);
        if (0 < sVar1) {
          *(short *)(iVar4 + 0x2c) =
               sVar1 - (short)*(undefined4 *)(*(int *)(param_1 + 0x44) + 0x72c);
        }
        iVar4 = *(int *)(param_1 + 0x24);
        iVar2 = iVar2 + 1;
        iVar3 = iVar3 + 0x34;
      } while (iVar2 < *(int *)(iVar4 + 8));
    }
    iVar4 = *(int *)(param_1 + 0x44);
    if (-1 < *(int *)(iVar4 + 0x758)) {
      *(int *)(iVar4 + 0x758) = *(int *)(iVar4 + 0x758) - *(int *)(iVar4 + 0x72c);
    }
  }
  return;
}

