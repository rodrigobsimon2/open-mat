// rea decompile_all
// name: FUN_82d85408
// address: 0x82d85408
// body: available
// range: 0x82d85408-0x82d8548b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5b489a343fee508b84f43cc9fefc0b21346b18e9a63425149929e3aa6fec67fd
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_ls_probe/seeds.tsv (sha256 23bba5afdc26a51d9a08bf558a7158f2a0323b0a60f9018ba1cecc50446612bb: 16 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 15 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d85408(undefined8 param_1,ulonglong param_2)

{
  bool bVar1;
  undefined8 uVar2;
  
  if ((param_2 & 0xffffffff) < 4) {
    bVar1 = (int)param_2 != 0;
    if (param_2 == 1 && bVar1) {
      uVar2 = 0x7d4;
    }
    else if (param_2 == 2 && bVar1) {
      uVar2 = 0x7d2;
    }
    else if (bVar1) {
      uVar2 = 0x7d3;
    }
    else {
      uVar2 = 0x7d1;
    }
  }
  else {
    uVar2 = 0xffffffffffffffff;
  }
  uVar2 = func_0x82d70fb0(uVar2);
  func_0x82d84950(param_1,10,uVar2,0xffffffffffffffff,0xffffffffffffffff);
  return;
}

