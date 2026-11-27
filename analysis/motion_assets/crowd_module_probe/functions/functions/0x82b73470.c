// rea decompile_all
// name: FUN_82b73470
// address: 0x82b73470
// body: available
// range: 0x82b73470-0x82b7354f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b73470(void)

{
  undefined4 uVar1;
  int iVar3;
  undefined8 uVar2;
  int iVar4;
  undefined4 uVar5;
  longlong lVar6;
  int *piVar7;
  undefined4 *puVar8;
  
  iVar3 = FUN_82efc900();
  uVar2 = func_0x8279c6c8();
  func_0x8279d358(0x11);
  uVar5 = *(undefined4 *)(iVar3 + 0x3663c);
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    iVar4 = func_0x8279dd90(0x16,1);
  }
  else {
    iVar4 = func_0x8279cf88(0x15c);
  }
  if (iVar4 == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = func_0x82be0370();
  }
  uVar1 = *(undefined4 *)(*(int *)(iVar3 + 4) + 0x84);
  *(undefined4 *)(iVar4 + 0x14) = 0x40000000;
  func_0x82be1168(iVar4,uVar5,uVar1);
  puVar8 = (undefined4 *)(iVar3 + 0x36548);
  piVar7 = (int *)(iVar3 + 0x364a8);
  lVar6 = 0x14;
  do {
    if (*piVar7 != 0) {
      uVar5 = func_0x82be0590(iVar4);
      *puVar8 = uVar5;
    }
    lVar6 = lVar6 + -1;
    piVar7 = piVar7 + 1;
    puVar8 = puVar8 + 3;
  } while (lVar6 != 0);
  *(int *)(iVar3 + 0x4393c) = iVar4;
  func_0x8279d358(uVar2);
  return;
}

