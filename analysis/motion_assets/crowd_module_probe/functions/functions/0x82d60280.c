// rea decompile_all
// name: FUN_82d60280
// address: 0x82d60280
// body: available
// range: 0x82d60280-0x82d6035f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82d60280(undefined8 param_1,ulonglong param_2,ulonglong param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar5;
  int iVar6;
  ulonglong uVar4;
  char *pcVar7;
  int iVar8;
  ulonglong uVar9;
  uint uVar10;
  int iVar11;
  char *pcVar12;
  
  iVar5 = FUN_82efc8f8();
  iVar2 = *(int *)(iVar5 + 0x18);
  if (-1 < (int)param_2) {
    iVar8 = 0;
    iVar3 = (int)((param_3 & 0x3fffffff) << 2);
    uVar10 = *(uint *)(*(int *)(iVar5 + 0x14) + iVar3);
    uVar9 = (ulonglong)uVar10;
    iVar5 = (int)((param_2 & 0x3fffffff) << 2);
    if (0 < (int)uVar10) {
      iVar11 = 0;
      do {
        pcVar12 = (char *)(*(int *)(*(int *)(iVar5 + iVar2) + iVar3) + iVar11);
        iVar6 = func_0x827a0308(pcVar12,0xffffffff820f9d48,4);
        pcVar7 = pcVar12;
        if (iVar6 == 0) {
LAB_82d6030c:
          uVar9 = uVar9 - 1;
        }
        else {
          do {
            cVar1 = *pcVar7;
            pcVar7 = pcVar7 + 1;
          } while (cVar1 != '\0');
          if ((int)pcVar7 - (int)pcVar12 == 1) goto LAB_82d6030c;
        }
        iVar8 = iVar8 + 1;
        iVar11 = iVar11 + 8;
        uVar10 = (uint)uVar9;
      } while (iVar8 < (int)uVar10);
    }
    if (uVar10 != 0) {
      uVar4 = func_0x827a87d0();
      trapWord(6,uVar9,0);
      return (ulonglong)*(uint *)(*(int *)(iVar5 + iVar2) + iVar3) +
             (uVar4 - (longlong)(int)((uVar4 & 0xffffffff) / (uVar9 & 0xffffffff)) *
                      (longlong)(int)uVar9 & 0x1fffffff) * 8;
    }
  }
  return 0;
}

