// rea decompile_all
// name: FUN_82b78900
// address: 0x82b78900
// body: available
// range: 0x82b78900-0x82b789a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b78900(undefined8 param_1,undefined8 param_2)

{
  int iVar1;
  uint *puVar2;
  longlong lVar3;
  ulonglong uVar4;
  uint local_30 [12];
  
  iVar1 = FUN_82efc908();
  local_30[0] = func_0x82b70a30(iVar1,100);
  local_30[1] = 0x50;
  puVar2 = local_30;
  if ((int)local_30[0] < 0x51) {
    puVar2 = local_30 + 1;
  }
  uVar4 = (ulonglong)*puVar2;
  lVar3 = 0x14;
  if (0x50 < (int)*puVar2) {
    lVar3 = 100 - uVar4;
  }
  FUN_82b74f68(iVar1,iVar1 + 0x1668,*(undefined4 *)(iVar1 + 0x1664),lVar3,uVar4,0x5dc,param_2,1);
  FUN_82b74f68(iVar1,iVar1 + 0x3619c,*(undefined4 *)(iVar1 + 0x36198),lVar3,uVar4,0x10,param_2,1);
  return;
}

