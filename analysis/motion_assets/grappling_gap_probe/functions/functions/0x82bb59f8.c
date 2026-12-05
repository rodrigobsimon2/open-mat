// rea decompile_all
// name: FUN_82bb59f8
// address: 0x82bb59f8
// body: available
// range: 0x82bb59f8-0x82bb5a6b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bb59f8(undefined8 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar2;
  undefined8 uVar1;
  undefined4 uVar3;
  undefined4 local_40;
  undefined4 local_3c;
  
  iVar2 = FUN_82efc904();
  uVar3 = 0x1a;
  if (DAT_83574a68 != 0) {
    uVar3 = *(undefined4 *)(DAT_83574a68 + 0x100);
  }
  uVar1 = func_0x8279c6c8();
  func_0x8279d358(uVar3);
  if (*(int *)(*(int *)(iVar2 + 0x7c0) + 17000) != 0) {
    local_40 = param_2;
    local_3c = param_3;
    func_0x82749f90(iVar2 + 0x2fac,&local_40);
  }
  func_0x8279d358(uVar1);
  return;
}

