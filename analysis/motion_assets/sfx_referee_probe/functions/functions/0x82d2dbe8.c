// rea decompile_all
// name: FUN_82d2dbe8
// address: 0x82d2dbe8
// body: available
// range: 0x82d2dbe8-0x82d2dcd7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d2dbe8(int *param_1,undefined8 param_2)

{
  int iVar1;
  
  param_1[0x4b] = 0xe;
  *(undefined2 *)(param_1 + 0x4a) = 5;
  param_1[0x8e] = 0;
  param_1[0x8f] = -1;
  if (DAT_8335d4a0 == 0) {
    if (DAT_8335c890 == 0) goto LAB_82d2dc54;
    iVar1 = *(int *)(DAT_8335c890 + 0x990);
  }
  else {
    iVar1 = *(int *)(DAT_8335d4a0 + 0x1c);
  }
  param_1[0x90] = iVar1;
LAB_82d2dc54:
  FUN_827d26f8(DAT_833dfa84,0x388e8c70,3);
  func_0x82b50450(param_1,param_2);
  (**(code **)(*param_1 + 0x44))(0,param_1,0xffffffffffffffff,0xffffffff8214ba28,*param_1,1,0);
  func_0x82d2d630(param_1);
  func_0x82d2d8e8(param_1);
  param_1[0x8e] = 1;
  return;
}

