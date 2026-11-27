// rea decompile_all
// name: FUN_82d60450
// address: 0x82d60450
// body: available
// range: 0x82d60450-0x82d6054f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d60450(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  piVar2 = (int *)FUN_82efc900();
  iVar3 = 0;
  if (0 < *piVar2) {
    iVar5 = 0;
    do {
      if (*(int *)(iVar5 + piVar2[3]) != 0) {
        iVar4 = 0;
        if (0 < piVar2[1]) {
          iVar6 = 0;
          do {
            iVar1 = *(int *)(*(int *)(iVar5 + piVar2[3]) + iVar6);
            if (iVar1 != 0) {
              func_0x8279dfd0(iVar1,2);
            }
            iVar4 = iVar4 + 1;
            *(undefined4 *)(*(int *)(iVar5 + piVar2[3]) + iVar6) = 0;
            iVar6 = iVar6 + 4;
          } while (iVar4 < piVar2[1]);
        }
        if (*(int *)(iVar5 + piVar2[3]) != 0) {
          func_0x8279dfd0(*(int *)(iVar5 + piVar2[3]),2);
        }
        *(undefined4 *)(iVar5 + piVar2[3]) = 0;
      }
      iVar3 = iVar3 + 1;
      iVar5 = iVar5 + 4;
    } while (iVar3 < *piVar2);
  }
  if (piVar2[3] != 0) {
    func_0x8279dfd0(piVar2[3],2);
  }
  piVar2[3] = 0;
  if (piVar2[2] != 0) {
    func_0x8279dfd0(piVar2[2],2);
  }
  piVar2[2] = 0;
  piVar2[1] = 0;
  *piVar2 = 0;
  return;
}

