// rea decompile_all
// name: FUN_82e81a48
// address: 0x82e81a48
// body: available
// range: 0x82e81a48-0x82e81b83 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1fad15869365f2b8afade26ed2202f9688443486c2303621e3c8da5a86a90038
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_brain_probe/seeds.tsv (sha256 480c2545935a63211de9ff8e92744455f773dbf84825e16df1373d80c178c738: 19 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 18 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e81a48(int *param_1)

{
  int iVar1;
  
  param_1[0x10] = 0;
  func_0x82cb66a0(param_1[1],0);
  iVar1 = func_0x822c2840();
  if ((iVar1 == 0) || (*(short *)(iVar1 + 2) != 7)) {
    func_0x82cb66a0(param_1[1],1);
    iVar1 = func_0x822c2840();
    if ((iVar1 != 0) && (*(short *)(iVar1 + 2) == 7)) goto LAB_82e81aac;
  }
  else {
LAB_82e81aac:
    param_1[0x10] = 1;
  }
  if (param_1[10] == 0) {
    FUN_82e808c0(param_1);
    func_0x82e7d3e8(param_1);
    func_0x82e7fb40(param_1);
  }
  else {
    if (param_1[10] != 1) goto LAB_82e81b10;
    FUN_82e808c0(param_1);
    func_0x82e7d3e8(param_1);
    func_0x82e7fbf0(param_1);
  }
  (**(code **)(*param_1 + 0x10))(param_1);
LAB_82e81b10:
  if ((*(int *)(param_1[1] + 0x7794) != 0) && (iVar1 = func_0x82e7ca00(param_1), iVar1 != 0)) {
    param_1[0x12] = (int)(DAT_833c80f0 * DAT_8333a044 + (float)param_1[0x12]);
    return;
  }
  param_1[0x12] = 0;
  return;
}

