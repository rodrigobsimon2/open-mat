// rea decompile_all
// name: FUN_82bff1b0
// address: 0x82bff1b0
// body: available
// range: 0x82bff1b0-0x82bff21f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b665e2492bc3102890e22d4231c89e4f4126628f7f3fbb8439a143fc73e1a9a4
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_caller_probe/seeds.tsv (sha256 b07477f9797e3211e489b578c8ac17c81cf23af459cc4be88b107afdafe39485: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bff1b0(double param_1,undefined4 *param_2,ulonglong param_3)

{
  undefined4 uVar1;
  undefined8 uVar2;
  int iVar3;
  
  uVar1 = *param_2;
  if ((param_3 & 0xffffffff) != 0) {
    uVar2 = func_0x82754e18(param_3);
    iVar3 = func_0x82754e90(uVar1,uVar2);
    if (iVar3 != -1) {
      *(float *)(iVar3 * 4 + param_2[1]) = (float)param_1;
    }
  }
  return;
}

