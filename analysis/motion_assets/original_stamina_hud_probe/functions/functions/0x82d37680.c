// rea decompile_all
// name: FUN_82d37680
// address: 0x82d37680
// body: available
// range: 0x82d37680-0x82d377eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 54c635a1776c357a5c0e1cca02a16ab5b349e84b7f3f6134df8f2ab6e05a86ba
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d377e8 to 0x82efc95c FUN_82efc95c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/original_stamina_hud_probe/seeds.tsv (sha256 a68c9fdafd8cf02aef128c144bdcdc03b28593dea3706154225c5c81858bb42b: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d37680(undefined8 param_1,undefined8 param_2)

{
  undefined4 uVar1;
  int iVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined1 auStack_120 [288];
  
  iVar4 = FUN_82efc90c();
  **(undefined4 **)(iVar4 + 0x124) = 1;
  FUN_82efca20(auStack_120,0,0x100);
  if (*(int *)(iVar4 + 0x23c) == 0) {
    if ((DAT_83574902 == '\x01') || (bVar3 = false, DAT_83574902 == '\x02')) {
      bVar3 = true;
    }
  }
  else {
    if ((DAT_83574902 == '\x01') || (bVar3 = false, DAT_83574902 == '\x02')) {
      bVar3 = true;
    }
    bVar3 = !bVar3;
  }
  uVar6 = (uint)bVar3;
  if ((DAT_83574a08 == 0) || (9 < bVar3)) {
    iVar5 = 0;
  }
  else {
    iVar5 = *(int *)((uVar6 + 0x5f) * 4 + DAT_83574a08);
  }
  if (iVar5 == 0) {
    uVar1 = *(undefined4 *)(uVar6 * 0x50e8 + -0x7cabe020);
  }
  else {
    uVar1 = *(undefined4 *)(iVar5 + 0x66c);
  }
  func_0x82ed2300(auStack_120,0x40,uVar1,&DAT_83542008 + uVar6 * 0x50e8,0x11,1,0x50c5d71);
  iVar5 = *(int *)(iVar4 + 0x124);
  iVar2 = *(int *)(iVar5 + 0x44);
  if (iVar2 != 0) {
    func_0x827a0a78(iVar2,*(undefined2 *)(iVar5 + 0x48),auStack_120);
  }
  *(uint *)(iVar5 + 0x50) = (uint)(iVar2 != 0);
  FUN_82d37538(iVar4,1);
  func_0x82b502d0(iVar4,param_2);
  FUN_82efc95c();
  return;
}

