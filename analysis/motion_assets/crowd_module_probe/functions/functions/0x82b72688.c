// rea decompile_all
// name: FUN_82b72688
// address: 0x82b72688
// body: available
// range: 0x82b72688-0x82b728bb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b72688(void)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  longlong lVar5;
  
  iVar2 = FUN_82efc90c();
  if (*(int *)(iVar2 + 0x17c) != 0) {
    if (*(int *)(iVar2 + 0x180) != 0) {
      piVar4 = (int *)(iVar2 + 0x43938);
      *(undefined4 *)((*piVar4 + 0x6b) * 4 + iVar2) = 0;
      *piVar4 = 1 - *piVar4;
    }
    if (DAT_8333a0d8 == 0) {
      *(undefined4 *)(iVar2 + 0x1660) = 0;
    }
    else {
      uVar3 = (**(code **)(**(int **)(iVar2 + 0x165c) + 0x14))();
      *(undefined4 *)(iVar2 + 0x1660) = uVar3;
    }
    FUN_82b71208(iVar2);
    *(undefined4 *)(iVar2 + 0x180) = 0;
    lVar5 = 0x14;
    piVar4 = (int *)(iVar2 + 0x364f8);
    do {
      if ((int *)piVar4[-0x14] != (int *)0x0) {
        (**(code **)(*(int *)piVar4[-0x14] + 0xa4))();
      }
      if ((int *)*piVar4 != (int *)0x0) {
        (**(code **)(*(int *)*piVar4 + 0xa4))();
      }
      lVar5 = lVar5 + -1;
      piVar4 = piVar4 + 1;
    } while (lVar5 != 0);
    lVar5 = 0x14;
    piVar4 = (int *)(iVar2 + 0x3663c);
    do {
      if ((int *)*piVar4 != (int *)0x0) {
        (**(code **)(*(int *)*piVar4 + 0xa4))();
      }
      lVar5 = lVar5 + -1;
      piVar4 = piVar4 + 1;
    } while (lVar5 != 0);
    lVar5 = 0x14;
    piVar4 = (int *)(iVar2 + 0x367d0);
    do {
      if ((int *)*piVar4 != (int *)0x0) {
        (**(code **)(*(int *)*piVar4 + 0xa4))();
      }
      lVar5 = lVar5 + -1;
      piVar4 = piVar4 + 1;
    } while (lVar5 != 0);
    func_0x82d566b8(iVar2 + 0x36638);
    if ((*(int *)(iVar2 + 0x31be0) != 0) && (*(int *)(iVar2 + 0x31be4) != 0)) {
      uVar1 = *(uint *)(iVar2 + 0x1664);
      if (0 < (int)uVar1) {
        func_0x827a4840(*(int *)(iVar2 + 0x31be4),*(int *)(iVar2 + 0x31be0),
                        ((ulonglong)uVar1 + ((ulonglong)uVar1 & 0x3fffffff) * 4 & 0x7ffffff) << 5);
      }
    }
    if ((*(int *)(iVar2 + 0x36190) != 0) && (*(int *)(iVar2 + 0x36194) != 0)) {
      uVar1 = *(uint *)(iVar2 + 0x31be8);
      if (0 < (int)uVar1) {
        func_0x827a4840(*(int *)(iVar2 + 0x36194),*(int *)(iVar2 + 0x36190),
                        ((ulonglong)uVar1 + ((ulonglong)uVar1 & 0x3fffffff) * 4 & 0x7ffffff) << 5);
      }
    }
    if ((*(int *)(iVar2 + 0x3649c) != 0) && (*(int *)(iVar2 + 0x364a0) != 0)) {
      func_0x827a4840(*(int *)(iVar2 + 0x364a0),*(int *)(iVar2 + 0x3649c),0xa00);
    }
    FUN_82b70b00(iVar2);
  }
  return;
}

