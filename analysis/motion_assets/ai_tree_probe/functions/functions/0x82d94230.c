// rea decompile_all
// name: FUN_82d94230
// address: 0x82d94230
// body: available
// range: 0x82d94230-0x82d942e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 055b7e3a179519bdc1f0dd03f164d0b26e7ae5be75e721640722c1603f457c50
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ai_tree_probe/seeds.tsv (sha256 73699ca58ecaef098535245f5c3254dd9d287c1de09921511bbbdb74bed393ba: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d94230(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  
  iVar1 = FUN_82efc90c();
  iVar2 = (int)param_2;
  *(int *)(iRam833dfa74 + 8) = iVar1;
  if (iVar2 == 0) {
    puVar3 = (&PTR_s_Action_0_8333745c)[*(int *)(*(int *)(iVar1 + 0x44) + 0x7c8)];
  }
  else {
    puVar3 = PTR_s_Action_StAction_83337484;
    if (iVar2 != 1) {
      puVar3 = *(undefined **)((int)&PTR_s_Action_3_83337468 + (int)((param_2 & 0xffffffff) << 2));
    }
  }
  func_0x827b4f60(*(undefined4 *)(iRam833dfa74 + 4),puVar3);
  func_0x827b5228(*(undefined4 *)(iRam833dfa74 + 4),0xffffffffffffd8ee);
  func_0x827b58f8(*(undefined4 *)(iRam833dfa74 + 4),0,0);
  if (iVar2 == 2) {
    *(undefined4 *)(*(int *)(iVar1 + 0x44) + 0xd14) = 0;
  }
  return;
}

