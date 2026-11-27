// rea decompile_all
// name: FUN_82d73438
// address: 0x82d73438
// body: available
// range: 0x82d73438-0x82d734ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: af72e3baa40aa3153619e598a2eff0e2fcb7ef3b7936a29ce2fdb5c0b5161a59
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_role_probe/seeds.tsv (sha256 af85dcb7cb629f2d22cd25d565646c41e237cb97fae54e7a6c47eaf3230629ac: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d73438(undefined8 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  
  iVar1 = FUN_82efc90c();
  if ((iRam833564a8 != 0) && (*(int *)(iVar1 + 4) != 0)) {
    iVar2 = FUN_82d73210();
    if (iVar2 == 0) {
      func_0x82e8dc60();
    }
    else {
      uStack_30 = *(undefined4 *)(iRam833564a8 + 0x100);
      uStack_28 = 0x6780000;
      uStack_2c = param_2;
      func_0x82e8f638(*(undefined4 *)(iVar1 + 4),&uStack_30);
    }
  }
  return;
}

