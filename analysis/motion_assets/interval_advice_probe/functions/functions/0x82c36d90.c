// rea decompile_all
// name: FUN_82c36d90
// address: 0x82c36d90
// body: available
// range: 0x82c36d90-0x82c36e2f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82c36d90(int param_1,int param_2)

{
  float fVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if ((DAT_833c80c0 == 0x32) || (DAT_833c80c0 == 0x19)) {
    fVar1 = 50.0;
  }
  else {
    fVar1 = 60.0;
  }
  iVar2 = *(int *)(param_1 + 4);
  iVar3 = *(int *)((param_2 + 0x10) * 4 + param_1);
  if (iVar3 == 0) {
    iVar3 = iVar2 + 0x20;
  }
  iVar4 = *(int *)((param_2 + 0xe) * 4 + param_1);
  if (iVar4 == 0) {
    iVar4 = iVar2 + 0x20;
  }
  iVar4 = *(int *)(iVar4 + 0x28);
  if (iVar4 <= *(int *)(iVar3 + 0x28)) {
    iVar4 = *(int *)(iVar3 + 0x28);
  }
  return (double)((float)(longlong)(iVar4 + *(int *)(iVar2 + 4)) * fVar1);
}

