// rea decompile_all
// name: FUN_82ba9cd8
// address: 0x82ba9cd8
// body: available
// range: 0x82ba9cd8-0x82ba9e0b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b665e2492bc3102890e22d4231c89e4f4126628f7f3fbb8439a143fc73e1a9a4
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_caller_probe/seeds.tsv (sha256 b07477f9797e3211e489b578c8ac17c81cf23af459cc4be88b107afdafe39485: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ba9cd8(int *param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  
  param_1[0x1079] = 1;
  param_1[0x1458] = -2;
  param_1[0x145a] = 0;
  param_1[0x145c] = -1;
  param_1[0x146d] = 0;
  uVar1 = func_0x82ecf7e8(5,0);
  param_1[0xb4b] = uVar1 - ((int)((ulonglong)uVar1 / 3) + (int)((ulonglong)uVar1 / 3 << 1));
  if ((param_1[0x1e3] != 0) && (DAT_83574a08 != 0)) {
    iVar2 = (**(code **)(*param_1 + 0xbc))(param_1);
    if ((-1 < iVar2) && (iVar2 < 10)) {
      if ((*(int *)((iVar2 + 0x5f) * 4 + DAT_83574a08) != 0) && (iVar2 = param_1[0x1e3], iVar2 != 0)
         ) {
        uVar3 = func_0x82b96e38();
        *(undefined4 *)(iVar2 + 0xc4) = uVar3;
      }
    }
  }
  func_0x82ba9728(param_1);
  (**(code **)(*(int *)param_1[0x1bb9] + 0x20))();
  if ((int *)param_1[0x1bd2] != (int *)0x0) {
    (**(code **)(*(int *)param_1[0x1bd2] + 0x20))();
  }
  func_0x82ba7fa0(param_1);
  func_0x82d7ab48(param_1);
  return;
}

