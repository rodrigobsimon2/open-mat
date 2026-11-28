// rea decompile_all
// name: FUN_822d4c48
// address: 0x822d4c48
// body: available
// range: 0x822d4c48-0x822d4d13 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822d4c48(undefined8 param_1,undefined8 param_2)

{
  int *piVar2;
  undefined8 uVar1;
  int iVar3;
  int iVar4;
  int iVar5;
  
  piVar2 = (int *)FUN_82efc908();
  iVar5 = (int)param_2;
  if ((iVar5 < 1) || (piVar2[1] != iVar5)) {
    if (*piVar2 != 0) {
      func_0x8279dfd0(*piVar2,0);
    }
    *piVar2 = 0;
    piVar2[1] = 0;
  }
  if (0 < iVar5) {
    uVar1 = func_0x8279c6c8();
    func_0x8279d358(0x1b);
    iVar3 = func_0x8279d3b0();
    func_0x8279c6c8();
    func_0x8279c748(1);
    iVar4 = func_0x8279df38(param_2,0x40,0);
    *piVar2 = iVar4;
    piVar2[1] = iVar5;
    if (iVar3 == 0) {
      if (iVar3 == 0) {
        func_0x8279c748(1);
        func_0x8279d358(uVar1);
        return;
      }
    }
    else {
      func_0x8279c748(0);
    }
    func_0x8279d358(uVar1);
  }
  return;
}

