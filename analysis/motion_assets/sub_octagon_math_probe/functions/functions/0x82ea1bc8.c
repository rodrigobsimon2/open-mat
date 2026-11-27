// rea decompile_all
// name: FUN_82ea1bc8
// address: 0x82ea1bc8
// body: available
// range: 0x82ea1bc8-0x82ea1d73 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7525d0bfcebf58f46aaa85865c852f9b14a4ad94f245d355c3ab6a18b73a672b
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_octagon_math_probe/seeds.tsv (sha256 3247db60c20dee5c1f49b8edb8d7b6a98416c8cbb33a8bb76367bea5fde590b1: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ea1bc8(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  
  iVar2 = FUN_82efc8fc();
  iVar3 = func_0x82ea1808(*(undefined4 *)(iVar2 + 4));
  iVar4 = func_0x82c8be48(*(undefined4 *)(iVar2 + 4));
  iVar6 = *(int *)(iVar4 + 200);
  if ((*(int *)(iVar4 + 0x88) != 0) || (bVar1 = true, *(int *)(iVar4 + 0x84) != 0)) {
    bVar1 = false;
  }
  iVar5 = func_0x82b9eba8(*(undefined4 *)(iVar2 + 4),0);
  if (iVar5 == 0) {
    if ((iVar6 == iVar6 + -1 + (uint)(iVar6 == 0)) && (!bVar1)) {
      *(undefined4 *)(iVar2 + 0x60) = 0;
      *(undefined4 *)(iVar2 + 100) = 0xfffffffe;
      *(undefined4 *)(iVar4 + 0x18c) = 0;
      func_0x82dd2d48(iVar4,5);
      *(undefined4 *)(iVar4 + 0x14c) = 3;
      func_0x82e62060(iVar4 + 0x120);
      func_0x82e62020(iVar4 + 0x120);
      func_0x82e62310(iVar4 + 0xc0);
      func_0x82dd09e0(iVar4);
      func_0x82dd4800(iVar4);
      *(undefined4 *)(iVar2 + 0x5c) = 0;
      return;
    }
    if ((*(int *)(iVar4 + 0x80) == 0) && (*(int *)(iVar4 + 200) != 2)) {
      return;
    }
  }
  iVar6 = *(int *)(iVar2 + 100);
  if (((((iVar6 == 0x3eb) || (iVar6 == 0x3ec)) || (iVar6 == 0x3ff)) ||
      ((iVar6 == 0x400 || (iVar6 == 0x409)))) ||
     ((iVar6 == 0x40a || ((iVar6 == 0x413 || (iVar6 == 0x414)))))) {
    uVar7 = 2;
  }
  else {
    if ((iVar6 != 0x3f5) && (iVar6 != 0x3f6)) {
      return;
    }
    uVar7 = 3;
  }
  iVar6 = func_0x82c8be68(*(undefined4 *)(iVar2 + 4));
  if (*(int *)(iVar6 + 0x130) == 0) {
    *(undefined4 *)(iVar3 + 0x244) = uVar7;
  }
  else {
    *(undefined4 *)(iVar3 + 0x240) = uVar7;
  }
  func_0x82dd2d48(iVar4,5);
  func_0x82dd09e0(iVar4);
  func_0x82dd4800(iVar4);
  *(undefined4 *)(iVar2 + 0x60) = 0;
  *(undefined4 *)(iVar2 + 100) = 0xfffffffe;
  *(undefined4 *)(iVar2 + 0x5c) = 0;
  return;
}

