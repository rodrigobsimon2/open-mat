// rea decompile_all
// name: FUN_82f19390
// address: 0x82f19390
// body: available
// range: 0x82f19390-0x82f1943f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82f19390(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                      undefined8 param_5,ulonglong param_6,undefined8 param_7,undefined8 param_8)

{
  undefined8 uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  undefined8 *puVar4;
  undefined8 local_60;
  undefined4 local_58;
  uint local_54;
  
  uVar1 = FUN_82efc8f8();
  puVar4 = (undefined8 *)0x0;
  if ((param_6 & 0xffffffff) == 0) {
    uVar2 = (ulonglong)local_54;
  }
  else {
    local_60 = 0;
    local_58 = 0;
    uVar2 = func_0x82f17908(param_6,param_7);
    local_54 = (uint)uVar2;
    if ((uVar2 & 0xffffffff) == 0) {
      return uVar2;
    }
    puVar4 = &local_60;
  }
  uVar3 = func_0x82f18490(uVar1,param_2,param_3,param_4,param_5,puVar4,param_8);
  if (((uVar3 & 0xffffffff) == 0) && ((param_6 & 0xffffffff) != 0)) {
    func_0x82f15f00(uVar2);
  }
  return uVar3;
}

