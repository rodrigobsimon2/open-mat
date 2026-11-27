// rea decompile_all
// name: FUN_82bab868
// address: 0x82bab868
// body: available
// range: 0x82bab868-0x82bab977 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bab868(void)

{
  int iVar1;
  
  FUN_82efc90c();
  if (DAT_8344ac54 != (undefined4 *)0x0) {
    func_0x82b55390();
  }
  if (DAT_8344ad90 != (undefined4 *)0x0) {
    (**(code **)*DAT_8344ad90)(DAT_8344ad90,1);
    DAT_8344ad90 = (undefined4 *)0x0;
  }
  if (DAT_8344ac54 != (undefined4 *)0x0) {
    (**(code **)*DAT_8344ac54)(DAT_8344ac54,1);
    DAT_8344ac54 = (undefined4 *)0x0;
  }
  if (DAT_83532804 != (undefined4 *)0x0) {
    func_0x82ce51f8();
  }
  iVar1 = DAT_83356480;
  if (DAT_83356480 != 0) {
    func_0x82252710(DAT_83356480);
    func_0x8279dfd0(iVar1,1);
    DAT_83356480 = 0;
  }
  if (DAT_833564a8 != 0) {
    func_0x82254128(DAT_833564a8);
  }
  if (DAT_83532804 != (undefined4 *)0x0) {
    (**(code **)*DAT_83532804)(DAT_83532804,1);
    DAT_83532804 = (undefined4 *)0x0;
    func_0x82baab98();
  }
  return;
}

