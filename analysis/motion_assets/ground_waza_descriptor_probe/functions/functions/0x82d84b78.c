// rea decompile_all
// name: FUN_82d84b78
// address: 0x82d84b78
// body: available
// range: 0x82d84b78-0x82d84c5b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: dacfc6ee1495cbdaf89b904a2f3825f5a7299de0a46c8823bf648ee992a7d757
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_waza_descriptor_probe/seeds.tsv (sha256 4944f4d562097e3e8b0d235d22cba55ac9c84dd473f4688d36f2c33b942c5a0f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d84b78(undefined8 param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4)

{
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined8 uVar1;
  
  piVar2 = (int *)FUN_82efc904();
  if ((((((piVar2[1] != 0) && ((int *)*piVar2 != (int *)0x0)) &&
        (iVar3 = (**(code **)(*(int *)*piVar2 + 0xbc))(), -1 < iVar3)) &&
       ((iVar3 < 10 && (iVar3 = *(int *)((iVar3 + 0x5f) * 4 + DAT_83574a08), iVar3 != 0)))) &&
      (((iVar4 = func_0x82ba4bd8(iVar3), iVar4 != 0 ||
        (iVar4 = *(int *)(iVar3 + 0x6ee4), iVar4 != 0)) &&
       (((-1 < *(int *)(iVar4 + 0x16d8) && (*(int *)piVar2[1] != 0)) &&
        ((param_2 & 0xffffffff) != 0)))))) &&
     (((param_3 & 0xffffffff) != 0 && ((param_4 & 0xffffffff) != 0)))) {
    uVar1 = func_0x82d844f0(*(int *)piVar2[1],*(int *)(iVar4 + 0x16d8),*(undefined4 *)param_3,
                            param_2,param_4);
    return uVar1;
  }
  return 0;
}

