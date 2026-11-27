// rea decompile_all
// name: FUN_82b79d60
// address: 0x82b79d60
// body: available
// range: 0x82b79d60-0x82b79daf inclusive
// range: 0x82b79e08-0x82b79e7b inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


byte FUN_82b79d60(undefined8 param_1,int param_2)

{
  uint uVar2;
  longlong lVar1;
  byte bVar3;
  
  bVar3 = 1;
  uVar2 = func_0x82ee8980(DAT_83574a00);
  switch((uVar2 & 0xff) - 9) {
  case 0:
  case 3:
  case 4:
  case 7:
  case 8:
  case 0x11:
  case 0x15:
    bVar3 = 0;
    break;
  case 1:
    if (DAT_8335d4a0 != 0) {
      bVar3 = -(*(int *)(DAT_8335d4a0 + 0x50) == 4) & 1;
    }
  }
  if ((param_2 != 0) && (DAT_83574a08 != 0)) {
    lVar1 = func_0x82b440c0();
    bVar3 = -(lVar1 == 0) & bVar3;
  }
  return bVar3;
}

