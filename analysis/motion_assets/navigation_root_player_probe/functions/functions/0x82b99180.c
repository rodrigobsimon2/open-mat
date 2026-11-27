// rea decompile_all
// name: FUN_82b99180
// address: 0x82b99180
// body: available
// range: 0x82b99180-0x82b99213 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d432542687c9a4e352db95efd92f608551191b01ba67b1e37db9de9b5d335462
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_player_probe/seeds.tsv (sha256 f741489211662300ff031e53017eaf98847df97bd6658155bc62d01adda65390: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82b99180(undefined8 param_1,int param_2,undefined8 param_3,int param_4,int param_5)

{
  int iVar1;
  int *piVar2;
  double dVar3;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  
  if ((param_5 < 0x16) || (0x1f < param_5)) {
    iVar1 = 0;
  }
  else {
    dVar3 = (double)func_0x82b97210();
    param_4 = ((int)dVar3 - (int)*(float *)(param_2 + 0x30)) + param_4;
    _iStack_30 = CONCAT44(1,(int)*(float *)(param_2 + 0x30));
    _iStack_28 = CONCAT44(param_4,(int)dVar3);
    piVar2 = &iStack_30;
    if (0 < param_4) {
      piVar2 = &iStack_28;
    }
    iVar1 = *piVar2;
  }
  return iVar1;
}

