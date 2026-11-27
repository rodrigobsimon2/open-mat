// rea decompile_all
// name: FUN_827d7908
// address: 0x827d7908
// body: available
// range: 0x827d7908-0x827d79f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_827d7908(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  int *piVar5;
  longlong lVar6;
  undefined8 uVar7;
  char *pcVar8;
  
  piVar1 = (int *)FUN_82efc8f8();
  uVar7 = 0;
  if (piVar1 != (int *)0x0) {
    FUN_82efca20(piVar1,0,0x204);
    lVar6 = 8;
    pcVar8 = &DAT_833dfeb0;
    do {
      if (*(int *)(pcVar8 + -8) != 0) {
        iVar2 = func_0x827a0230(pcVar8,0xffffffff820f2054);
        iVar3 = func_0x827a0230(pcVar8,0xffffffff820f2048);
        if ((iVar2 != 0) && (iVar3 != 0)) {
          iVar2 = 0x3f;
          piVar5 = piVar1 + *piVar1 * 0x10 + 1;
          pcVar4 = pcVar8;
          do {
            iVar2 = iVar2 + -1;
            if (*pcVar4 == '\0') break;
            *(char *)piVar5 = *pcVar4;
            piVar5 = (int *)((int)piVar5 + 1);
            pcVar4 = pcVar4 + 1;
          } while (0 < iVar2);
          *(char *)piVar5 = '\0';
          uVar7 = 1;
          *piVar1 = *piVar1 + 1;
        }
      }
      lVar6 = lVar6 + -1;
      pcVar8 = pcVar8 + 0x48;
    } while (lVar6 != 0);
  }
  return uVar7;
}

