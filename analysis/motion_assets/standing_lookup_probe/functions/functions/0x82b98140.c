// rea decompile_all
// name: FUN_82b98140
// address: 0x82b98140
// body: available
// range: 0x82b98140-0x82b98287 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fbfae1d891b8da7dd8fc7d544db958ba7c177f762a5cc8ba907cf3cf77288d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_lookup_probe/seeds.tsv (sha256 531dbe140b5c71a1b9d8847e1807a6b354462d484f03f8c31371101a6e115625: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b98140(void)

{
  int iVar1;
  int iVar3;
  int iVar4;
  undefined8 uVar2;
  int iVar5;
  int iVar6;
  int iVar7;
  longlong lVar8;
  
  iVar3 = FUN_82efc90c();
  if (*(int *)(iVar3 + 0x7244) != 0) {
    func_0x8279dfd0(*(int *)(iVar3 + 0x7244),2);
  }
  *(undefined4 *)(iVar3 + 0x7244) = 0;
  lVar8 = ((ulonglong)*(uint *)(iVar3 + 0xbc) & 0x7fffffff) << 1;
  if (0x7fffffff < *(uint *)(iVar3 + 0xbc)) {
    lVar8 = -1;
  }
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    uVar2 = func_0x8279dd90((lVar8 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar2 = func_0x8279cf88(lVar8);
  }
  *(int *)(iVar3 + 0x7244) = (int)uVar2;
  FUN_82efca20(uVar2,0,*(int *)(iVar3 + 0xbc) << 1);
  iVar4 = 0;
  if (0 < *(int *)(iVar3 + 0xbc)) {
    iVar6 = 0;
    iVar5 = 0;
    do {
      if ((*(int *)(iVar3 + 0xbb0) == 0) ||
         (*(short *)(*(int *)(*(int *)(iVar3 + 0xbb0) + 0x140) + iVar6) == -1)) {
        *(undefined1 *)(iVar6 + *(int *)(iVar3 + 0x7244) + 1) = 1;
      }
      else {
        *(undefined1 *)(iVar6 + *(int *)(iVar3 + 0x7244) + 1) = 0;
        iVar1 = *(int *)(*(int *)(iVar3 + 0xb8) + iVar5 + 0x30);
        while ((iVar1 != -1 &&
               (iVar7 = iVar1 * 2 + *(int *)(iVar3 + 0x7244), *(char *)(iVar7 + 1) != '\0'))) {
          *(undefined1 *)(iVar7 + 1) = 0;
          iVar1 = *(int *)(iVar1 * 0x50 + *(int *)(iVar3 + 0xb8) + 0x30);
        }
      }
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + 0x50;
      iVar6 = iVar6 + 2;
    } while (iVar4 < *(int *)(iVar3 + 0xbc));
  }
  return;
}

