// rea decompile_all
// name: FUN_82d619e0
// address: 0x82d619e0
// body: available
// range: 0x82d619e0-0x82d61acf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d619e0(undefined8 param_1,undefined8 param_2,int param_3,undefined8 param_4)

{
  int iVar1;
  int *piVar2;
  undefined1 auStack_b0 [4];
  int *local_ac;
  undefined1 auStack_a0 [4];
  int *local_9c;
  undefined1 auStack_80 [4];
  int *local_7c;
  undefined1 auStack_60 [4];
  int *local_5c;
  
  iVar1 = FUN_82efc908();
  piVar2 = (int *)param_2;
  local_9c = piVar2;
  func_0x82761bf0(auStack_a0,0);
  local_ac = piVar2;
  func_0x82761d70(auStack_b0);
  *(int *)(iVar1 + 0x14) = piVar2[9];
  *(int *)(iVar1 + 0x18) = piVar2[7];
  *(int *)(iVar1 + 0x1c) = piVar2[0x25];
  local_7c = piVar2;
  func_0x827615e0(auStack_80,0,*(undefined4 *)(iVar1 + 0x10));
  if (param_3 != 0) {
    local_5c = piVar2;
    func_0x827618b0(0x3ff0000000000000,auStack_60,0,0,0x31,param_4);
  }
  (**(code **)(*piVar2 + 0xc))(param_2,1,0);
  (**(code **)(*piVar2 + 4))(param_2,1,0);
  (**(code **)(*piVar2 + 100))(param_2,1,0);
  return;
}

