// rea decompile_all
// name: FUN_82ef9098
// address: 0x82ef9098
// body: available
// range: 0x82ef9098-0x82ef95eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8a4a6f7bfc0449b04d0ffaa551343aece06e40296b33f429d0e90f5e7013a9d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82ef91e4 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ef93e0 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ef95dc to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ef95e8 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wazatbl_probe/seeds.tsv (sha256 bf81b7b256bf937bc1e9619a1416143ea8d3de986cddcfae8831fdfa8a6a6352: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ef9098(undefined8 param_1,longlong param_2)

{
  char cVar1;
  undefined1 uVar2;
  int iVar4;
  longlong lVar3;
  int iVar5;
  longlong lVar6;
  ulonglong uVar7;
  longlong lVar8;
  undefined1 auStack_b3 [7];
  undefined2 local_ac;
  undefined2 local_a6;
  undefined1 local_a0;
  undefined1 local_9f;
  undefined1 uStack_9e;
  undefined1 uStack_9d;
  undefined1 uStack_9c;
  undefined1 local_9a;
  undefined1 local_99;
  
  iVar4 = FUN_82efc8d0();
  iVar5 = (int)param_2;
  cVar1 = *(char *)(*(int *)(iVar4 + 4) + 9);
  if ((((cVar1 != 'I') && (cVar1 != 'J')) && (cVar1 != 'K')) && (cVar1 != 'L')) {
    FUN_82efc920(0);
    return;
  }
  lVar3 = func_0x82edaa48(DAT_83576fd8);
  lVar6 = param_2 + -1;
  lVar8 = 6;
  uVar7 = -(ulonglong)(*(char *)(*(int *)(iVar4 + 4) + 7) == '1') & 4;
  do {
    lVar6 = lVar6 + 1;
    *(undefined1 *)lVar6 = 0;
    lVar8 = lVar8 + -1;
  } while (lVar8 != 0);
  func_0x8279ff18(param_2,6,*(undefined4 *)(iVar4 + 4),4);
  if (*(int *)(iVar4 + 0x10) != 2) {
    if (*(int *)(iVar4 + 0x10) == 1) {
      local_ac = 0x3000;
      iVar4 = (int)(uVar7 + lVar3) + (int)((uVar7 + lVar3 & 0x7fffffff) << 1);
      local_9f = 0;
      local_a6 = 0x3100;
      local_a0 = 0x32;
      uStack_9e = 0x54;
      uStack_9d = 0x32;
      uStack_9c = 0;
      uVar2 = auStack_b3[iVar4];
      *(undefined1 *)(iVar5 + 5) = auStack_b3[iVar4 + 1];
      *(undefined1 *)(iVar5 + 4) = uVar2;
    }
    FUN_82efc920(1);
    return;
  }
  if (*(char *)(*(int *)(iVar4 + 4) + 6) != 'F') {
    iVar4 = ((int)uVar7 + (int)lVar3) * 3;
    local_99 = 0;
    local_a6 = 0x3200;
    uStack_9e = 0x54;
    local_ac = 0x3000;
    uStack_9c = 0;
    uStack_9d = 0x36;
    local_9a = 0x36;
    uVar2 = auStack_b3[iVar4 + 1];
    *(undefined1 *)(iVar5 + 4) = auStack_b3[iVar4];
    *(undefined1 *)(iVar5 + 5) = uVar2;
    FUN_82efc920(1);
    return;
  }
  local_ac = 0x5400;
  local_a6 = 0x5500;
  *(undefined1 *)(iVar5 + 4) = auStack_b3[(int)((uVar7 + lVar3 & 0xffffffff) << 1) + 1];
  *(undefined1 *)(iVar5 + 5) = *(undefined1 *)(*(int *)(iVar4 + 4) + 5);
  FUN_82efc920(1);
  return;
}

