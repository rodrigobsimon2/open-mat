// rea decompile_all
// name: FUN_82b9f320
// address: 0x82b9f320
// body: available
// range: 0x82b9f320-0x82b9f443 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1101c03accdbea279499e8c938af76fe620799d631fd288bf2eb1beef717f63f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_commit_probe/seeds.tsv (sha256 eb9e12837f08baa51f333471d76252894714e3832a7f2e64be84881f17d36a8d: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b9f320(int *param_1,undefined8 param_2)

{
  int iVar1;
  code *pcVar2;
  
  iVar1 = param_1[0x19b] / 100;
  if ((((iVar1 < 0x4b0) || (0x4d7 < iVar1)) && ((iVar1 < 0x56e || (0x56f < iVar1)))) &&
     ((iVar1 < 0x5dc || (1999 < iVar1)))) {
    pcVar2 = *(code **)(*param_1 + 0x1f0);
  }
  else {
    (**(code **)(*param_1 + 0x1f0))(param_1,param_2);
    if ((param_1[0x38e] & 0xffc00000U) == 0xf7800000) goto LAB_82b9f3c8;
    pcVar2 = *(code **)(*param_1 + 500);
  }
  (*pcVar2)(param_1,param_2);
LAB_82b9f3c8:
  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
    func_0x82b998f8(param_1);
    func_0x82b99a40(param_1);
  }
  func_0x82ef1a10(DAT_83577768,param_1[0x1c92]);
  if (DAT_83574906 == '\x01') {
    func_0x82b99838(param_1,param_1[0x1c92]);
  }
  return;
}

