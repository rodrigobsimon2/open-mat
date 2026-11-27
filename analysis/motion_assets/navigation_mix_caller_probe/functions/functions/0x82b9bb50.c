// rea decompile_all
// name: FUN_82b9bb50
// address: 0x82b9bb50
// body: available
// range: 0x82b9bb50-0x82b9bbdf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b665e2492bc3102890e22d4231c89e4f4126628f7f3fbb8439a143fc73e1a9a4
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_caller_probe/seeds.tsv (sha256 b07477f9797e3211e489b578c8ac17c81cf23af459cc4be88b107afdafe39485: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b9bb50(int param_1)

{
  int iVar1;
  ulonglong uVar2;
  double dVar3;
  double dVar4;
  float local_20 [4];
  
  dVar3 = (double)func_0x82b989e0(param_1,1);
  func_0x82241188(*(undefined4 *)(param_1 + 0x6ee4));
  uVar2 = (ulonglong)*(uint *)(param_1 + 0x6f48);
  if (uVar2 != 0) {
    dVar4 = 1.0;
    local_20[0] = 1.0;
    iVar1 = func_0x82b96380(param_1 + 0x6f54,local_20);
    if (iVar1 != 0) {
      dVar4 = (double)local_20[0];
    }
    func_0x82241188((double)(float)(dVar4 * dVar3),uVar2);
  }
  func_0x82d7b468(param_1);
  return;
}

