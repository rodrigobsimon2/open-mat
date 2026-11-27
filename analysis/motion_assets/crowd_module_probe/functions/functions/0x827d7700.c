// rea decompile_all
// name: FUN_827d7700
// address: 0x827d7700
// body: available
// range: 0x827d7700-0x827d7767 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_827d7700(undefined8 param_1,ulonglong param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  undefined8 uVar2;
  int iVar3;
  undefined1 auStack_80 [128];
  
  uVar1 = FUN_82efc908();
  if ((param_2 & 0xffffffff) == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = 0;
    iVar3 = FUN_827d6cc0(uVar1);
    if (iVar3 != 0) {
      uVar2 = FUN_827d7538(uVar1,auStack_80,param_4,param_3);
    }
  }
  return uVar2;
}

