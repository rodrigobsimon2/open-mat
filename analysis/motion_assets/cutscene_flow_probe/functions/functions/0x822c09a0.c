// rea decompile_all
// name: FUN_822c09a0
// address: 0x822c09a0
// body: available
// range: 0x822c09a0-0x822c0b5f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822c09a0(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar8;
  longlong lVar7;
  
  iVar4 = FUN_82efc904();
  if (*(int *)(iVar4 + 0x4e4) != 0) {
    iVar5 = 0;
    if (0 < *(int *)(iVar4 + 0xc)) {
      iVar8 = 0;
      do {
        func_0x827a8068(*(undefined4 *)(iVar8 + *(int *)(iVar4 + 0x4e4)));
        iVar5 = iVar5 + 1;
        iVar8 = iVar8 + 4;
      } while (iVar5 < *(int *)(iVar4 + 0xc));
    }
    if (*(int *)(iVar4 + 0x4e4) != 0) {
      func_0x8279dfd0(*(int *)(iVar4 + 0x4e4),2);
    }
    *(undefined4 *)(iVar4 + 0x4e4) = 0;
  }
  iVar5 = *(int *)(iVar4 + 0x444);
  if (iVar5 != 0) {
    lVar7 = (ulonglong)*(uint *)(iVar5 + -4) - 1;
    if (-1 < lVar7) {
      piVar6 = (int *)(*(uint *)(iVar5 + -4) * 8 + iVar5 + 4);
      do {
        piVar6 = piVar6 + -2;
        if (*piVar6 != 0) {
          func_0x8279dfd0(*piVar6,2);
        }
        lVar7 = lVar7 + -1;
        *piVar6 = 0;
      } while (-1 < lVar7);
    }
    func_0x8279dfd0(iVar5 + -4,2);
  }
  *(undefined4 *)(iVar4 + 0x444) = 0;
  *(undefined4 *)(iVar4 + 0x4c8) = 0;
  *(undefined4 *)(iVar4 + 0xc) = 0;
  if (*(int *)(iVar4 + 0x18) != 0) {
    func_0x8279dfd0(*(int *)(iVar4 + 0x18),2);
  }
  iVar5 = iVar4 + 0x448;
  *(undefined4 *)(iVar4 + 0x18) = 0;
  lVar7 = 10;
  do {
    puVar3 = *(undefined4 **)(iVar5 + 4);
    while (puVar3 != (undefined4 *)0x0) {
      puVar1 = (undefined4 *)puVar3[1];
      (**(code **)*puVar3)(puVar3,1);
      puVar3 = puVar1;
    }
    func_0x828d33f0(iVar5);
    lVar7 = lVar7 + -1;
    iVar5 = iVar5 + 0xc;
  } while (lVar7 != 0);
  if (*(int *)(iVar4 + 0x438) != 0) {
    func_0x8279dfd0(*(int *)(iVar4 + 0x438),2);
  }
  iVar5 = 0;
  *(undefined4 *)(iVar4 + 0x438) = 0;
  if (0 < *(int *)(iVar4 + 0x43c)) {
    iVar8 = 0;
    do {
      iVar2 = *(int *)(*(int *)(iVar4 + 0x440) + iVar8 + 8);
      if (iVar2 != 0) {
        func_0x8279dfd0(iVar2,2);
      }
      iVar5 = iVar5 + 1;
      iVar2 = *(int *)(iVar4 + 0x440) + iVar8;
      iVar8 = iVar8 + 0xc;
      *(undefined4 *)(iVar2 + 8) = 0;
    } while (iVar5 < *(int *)(iVar4 + 0x43c));
  }
  if (*(int *)(iVar4 + 0x440) != 0) {
    func_0x8279dfd0(*(int *)(iVar4 + 0x440),2);
  }
  *(undefined4 *)(iVar4 + 0x440) = 0;
  *(undefined4 *)(iVar4 + 0x434) = 0;
  *(undefined4 *)(iVar4 + 0x43c) = 0;
  return;
}

