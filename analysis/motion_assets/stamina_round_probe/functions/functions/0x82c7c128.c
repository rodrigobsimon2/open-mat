// rea decompile_all
// name: FUN_82c7c128
// address: 0x82c7c128
// body: available
// range: 0x82c7c128-0x82c7c237 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ad3632c26a04bb52bb76c1ae6ddb703e19d8f6756f186d1a090c8e14becd8deb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/stamina_round_probe/seeds.tsv (sha256 ac4e09debff2139eda9fd233e5fc4bfc0a7e3806771a30a202edaaea5b39842c: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c7c128(int *param_1)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  longlong lVar4;
  
  iVar1 = (**(code **)(*param_1 + 0xb8))();
  if (iVar1 == 0) {
    FUN_82c736f0(param_1);
    piVar2 = param_1 + 0x1c93;
    lVar4 = 5;
    piVar3 = param_1 + 0x36c;
    param_1[0x36c] = param_1[0x1c93];
    do {
      piVar2 = piVar2 + 1;
      piVar3 = piVar3 + 1;
      *piVar3 = *piVar2;
      lVar4 = lVar4 + -1;
    } while (lVar4 != 0);
    piVar2 = param_1 + 0x36c;
    piVar3 = param_1 + 0x1c99;
    param_1[0x1c99] = param_1[0x36c];
    lVar4 = 5;
    do {
      piVar2 = piVar2 + 1;
      piVar3 = piVar3 + 1;
      *piVar3 = *piVar2;
      lVar4 = lVar4 + -1;
    } while (lVar4 != 0);
    param_1[0xb24] = 0;
    if (param_1[0x1d2c] == 0) {
      func_0x82c749d8(param_1,0);
    }
    param_1[0x158d] = 0;
    func_0x82c77a08(param_1);
    FUN_82c7b668(param_1);
    func_0x82edb9d0(param_1[0x3d9]);
    if (param_1[0x3bb] != 0) {
      func_0x82c6f470();
    }
    if (param_1[0x3bb] != 0) {
      func_0x82c6f4f0();
    }
    func_0x82c732e0(param_1 + 0x3bc);
  }
  return;
}

