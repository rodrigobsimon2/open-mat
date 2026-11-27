// rea decompile_all
// name: FUN_82235390
// address: 0x82235390
// body: available
// range: 0x82235390-0x82235467 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 26390b7d8dd9a22cea7402cc93b1ef1b020d398c544655c0aa0e814b02c704ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_comp_probe/seeds.tsv (sha256 12fedae8044153aade6f35872d2f828df4cb6543bfaf9b7a06df61013e78bb86: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82235390(int param_1,longlong param_2,longlong param_3,ulonglong param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  longlong *plVar5;
  longlong lVar4;
  int iVar6;
  ulonglong uVar7;
  undefined8 uVar8;
  longlong local_90;
  int aiStack_84 [13];
  longlong local_50;
  int aiStack_44 [15];
  
  uVar1 = *(uint *)(param_1 + 4);
  iVar2 = *(int *)(param_1 + 0x12d0);
  iVar6 = 0;
  param_3 = param_3 - param_4;
  while( true ) {
    uVar7 = param_3 + param_4;
    if ((int)uVar1 <= (int)uVar7) {
      uVar7 = (ulonglong)uVar1;
    }
    plVar5 = (longlong *)((int)((uVar7 * 0x71 + param_2 & 0xffffffff) << 4) + iVar2);
    lVar4 = plVar5[1];
    *(longlong *)((int)&local_90 + iVar6) = *plVar5;
    *(longlong *)(&stack0xffffff78 + iVar6) = lVar4;
    uVar7 = param_4;
    if ((int)uVar1 <= (int)param_4) {
      uVar7 = (ulonglong)uVar1;
    }
    iVar3 = (int)((uVar7 * 0x71 + param_2 & 0xffffffff) << 4);
    lVar4 = *(longlong *)(iVar3 + iVar2);
    uVar8 = *(undefined8 *)(iVar3 + iVar2 + 8);
    *(longlong *)((int)&local_50 + iVar6) = lVar4;
    *(undefined8 *)(&stack0xffffffb8 + iVar6) = uVar8;
    if ((*(longlong *)((int)&local_90 + iVar6) != lVar4) ||
       (*(int *)((int)aiStack_84 + iVar6) != *(int *)((int)aiStack_44 + iVar6))) break;
    iVar6 = iVar6 + 0x10;
    param_4 = param_4 + 1;
    if (0x3f < iVar6) {
      return 1;
    }
  }
  return 0;
}

