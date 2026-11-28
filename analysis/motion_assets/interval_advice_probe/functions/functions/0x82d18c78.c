// rea decompile_all
// name: FUN_82d18c78
// address: 0x82d18c78
// body: available
// range: 0x82d18c78-0x82d18d27 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d18c78(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)FUN_82efc90c();
  piVar2[0x8f] = 0;
  piVar2[0x90] = 0x60e28316;
  piVar2[0x91] = 0;
  if ((param_2 & 0xffffffff) != 0) {
    iVar1 = (int)param_2;
    piVar2[0x8f] = *(int *)(iVar1 + 0xc);
    piVar2[0x90] = *(int *)(iVar1 + 0x10);
    piVar2[0x91] = *(int *)(iVar1 + 0x14);
  }
  iVar1 = piVar2[0x49];
  *(undefined4 *)(iVar1 + 0x54) = 2;
  if (*(int *)(iVar1 + 0x98) == 0) {
    *(undefined4 *)(iVar1 + 0xa4) = 0;
  }
  else {
    func_0x827a0a78(*(int *)(iVar1 + 0x98),*(undefined2 *)(iVar1 + 0x9c),0xffffffff82010980);
    *(undefined4 *)(iVar1 + 0xa4) = 1;
  }
  (**(code **)(*piVar2 + 0x124))(piVar2,1);
  func_0x82d1d258(piVar2,param_2);
  return;
}

