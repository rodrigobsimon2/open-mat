// rea decompile_all
// name: FUN_822c49a8
// address: 0x822c49a8
// body: available
// range: 0x822c49a8-0x822c4af7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822c49a8(void)

{
  undefined4 uVar1;
  int iVar3;
  uint uVar4;
  ulonglong uVar2;
  int *piVar5;
  longlong lVar6;
  int iVar7;
  
  iVar3 = FUN_82efc904();
  if (((*(int *)(iVar3 + 4) == 0) && (DAT_83575e84 != 0)) &&
     (*(int *)(iVar3 + 4) = DAT_83575e84, *(int *)(*(int *)(iVar3 + 4) + 4) != 0x10000)) {
    *(undefined4 *)(iVar3 + 4) = 0;
  }
  FUN_822c1b60(iVar3);
  iVar7 = iVar3 + 8;
  lVar6 = 2;
  piVar5 = (int *)(iVar3 + 0xb0);
  do {
    if (*piVar5 == 2) {
      FUN_822c1d18(iVar3,iVar7);
    }
    lVar6 = lVar6 + -1;
    piVar5 = piVar5 + 1;
    iVar7 = iVar7 + 0x3c;
  } while (lVar6 != 0);
  FUN_822c2ca8(iVar3);
  uVar4 = func_0x82ecf7e8(0,10);
  *(uint *)(iVar3 + 0xac) = uVar4 % 3;
  if ((*(int *)(iVar3 + 0xd8) != 10) && (*(int *)(iVar3 + 0xb0) == 2)) {
    uVar4 = func_0x82ecf7e8(0,10);
    if ((~uVar4 & 1) != 0) {
      uVar1 = *(undefined4 *)(iVar3 + 0x188);
      *(undefined4 *)(iVar3 + 0x188) = *(undefined4 *)(iVar3 + 0x18c);
      *(undefined4 *)(iVar3 + 0x18c) = uVar1;
    }
  }
  if (((*(int *)(iVar3 + 0xd8) != 10) && (*(int *)(iVar3 + 0xb4) == 2)) &&
     (uVar2 = func_0x82ecf7e8(0,10), (~uVar2 & 1) != 0)) {
    uVar1 = *(undefined4 *)(iVar3 + 0x194);
    *(undefined4 *)(iVar3 + 0x194) = *(undefined4 *)(iVar3 + 0x198);
    *(undefined4 *)(iVar3 + 0x198) = uVar1;
  }
  return;
}

