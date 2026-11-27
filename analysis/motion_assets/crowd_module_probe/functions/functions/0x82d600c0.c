// rea decompile_all
// name: FUN_82d600c0
// address: 0x82d600c0
// body: available
// range: 0x82d600c0-0x82d6027b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82d600c0(undefined8 param_1,int param_2,int param_3,int param_4)

{
  uint uVar1;
  int iVar3;
  ulonglong uVar2;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar3 = FUN_82efc904();
  uVar2 = 0xffffffffffffffff;
  iVar4 = 0;
  if (0 < *(int *)(iVar3 + 0x1c)) {
    iVar5 = 0;
    do {
      iVar6 = iVar5 + *(int *)(iVar3 + 0x24);
      if (((*(int *)(iVar5 + *(int *)(iVar3 + 0x24)) == param_2) && (*(int *)(iVar6 + 4) == param_3)
          ) && (*(int *)(iVar6 + 8) == param_4)) {
        uVar2 = func_0x827a87d0();
        uVar1 = *(uint *)(iVar6 + 0xc);
        trapWord(6,(ulonglong)uVar1,0);
        uVar1 = *(uint *)((int)((uVar2 - (longlong)(int)((uVar2 & 0xffffffff) / (ulonglong)uVar1) *
                                         (longlong)(int)uVar1 & 0xffffffff) << 2) +
                         *(int *)(iVar6 + 0x10));
        uVar2 = (ulonglong)uVar1;
        if (-1 < (int)uVar1) {
          return uVar2;
        }
        break;
      }
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + 0x14;
    } while (iVar4 < *(int *)(iVar3 + 0x1c));
  }
  iVar4 = 0;
  if (0 < *(int *)(iVar3 + 0x1c)) {
    iVar5 = 0;
    do {
      iVar6 = iVar5 + *(int *)(iVar3 + 0x24);
      if (((*(int *)(iVar5 + *(int *)(iVar3 + 0x24)) == param_2) && (*(int *)(iVar6 + 4) == param_3)
          ) && ((*(int *)(iVar6 + 8) == param_4 || (*(int *)(iVar6 + 8) == -1)))) {
        uVar2 = func_0x827a87d0();
        uVar1 = *(uint *)(iVar6 + 0xc);
        trapWord(6,(ulonglong)uVar1,0);
        uVar2 = (ulonglong)
                *(uint *)((int)((uVar2 - (longlong)(int)((uVar2 & 0xffffffff) / (ulonglong)uVar1) *
                                         (longlong)(int)uVar1 & 0xffffffff) << 2) +
                         *(int *)(iVar6 + 0x10));
        break;
      }
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + 0x14;
    } while (iVar4 < *(int *)(iVar3 + 0x1c));
  }
  if ((int)uVar2 < 0) {
    iVar4 = 0;
    if (0 < *(int *)(iVar3 + 0x1c)) {
      iVar5 = 0;
      do {
        iVar6 = iVar5 + *(int *)(iVar3 + 0x24);
        if (((*(int *)(iVar5 + *(int *)(iVar3 + 0x24)) == param_2) &&
            ((*(int *)(iVar6 + 4) == param_3 || (*(int *)(iVar6 + 4) == -1)))) &&
           ((*(int *)(iVar6 + 8) == param_4 || (*(int *)(iVar6 + 8) == -1)))) {
          uVar2 = func_0x827a87d0();
          uVar1 = *(uint *)(iVar6 + 0xc);
          trapWord(6,(ulonglong)uVar1,0);
          return (ulonglong)
                 *(uint *)((int)((uVar2 - (longlong)(int)((uVar2 & 0xffffffff) / (ulonglong)uVar1) *
                                          (longlong)(int)uVar1 & 0xffffffff) << 2) +
                          *(int *)(iVar6 + 0x10));
        }
        iVar4 = iVar4 + 1;
        iVar5 = iVar5 + 0x14;
      } while (iVar4 < *(int *)(iVar3 + 0x1c));
    }
  }
  return uVar2;
}

