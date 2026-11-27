// rea decompile_all
// name: FUN_82edaa48
// address: 0x82edaa48
// body: available
// range: 0x82edaa48-0x82edab63 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f9e449f45f1bf6a48c896e9ee782add0d5696af803c63becbc2ebd0dff84b838
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/action_start_probe/seeds.tsv (sha256 65ec5b98343352bc572fae4db2d2628c8aa18f1605fb9a2fc734f5bf25241171: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4
FUN_82edaa48(undefined8 param_1,longlong param_2,undefined8 param_3,char *param_4,longlong param_5,
            undefined8 param_6)

{
  int iVar1;
  int iVar2;
  uint3 uVar3;
  int *piVar6;
  undefined8 uVar4;
  longlong lVar5;
  int *piVar7;
  int iVar8;
  
  piVar6 = (int *)FUN_82efc904();
  iVar1 = *piVar6;
  if (iVar1 != 0) {
    piVar6 = (int *)piVar6[1];
    if ((((0 < *piVar6) && ((int)param_2 < *piVar6)) &&
        (uVar3 = ((int3)*param_4 << 8 | (int3)param_4[1]) << 8 | (int3)param_4[2], uVar3 != 0)) &&
       (uVar4 = func_0x82eda9a0(param_2,param_3,param_6), (int)uVar4 != -1)) {
      lVar5 = func_0x82eda9f0(param_2,uVar4);
      iVar2 = *(int *)((int)((param_2 + 0x12U & 0xffffffff) << 2) + (int)piVar6);
      piVar7 = (int *)(*(int *)((int)((param_2 + 1U & 0xffffffff) << 2) + (int)piVar6) + iVar1);
      iVar8 = 0;
      piVar6 = piVar7;
      if (0 < iVar2) {
        do {
          if ((uint)uVar3 << 8 == *piVar6) {
            if (piVar7[iVar8 * 3 + 2] <= (int)(lVar5 + param_5)) {
              return 0;
            }
            return *(undefined4 *)
                    ((int)((lVar5 + param_5 & 0xffffffffU) << 2) + piVar7[iVar8 * 3 + 1] + iVar1);
          }
          iVar8 = iVar8 + 1;
          piVar6 = piVar6 + 3;
        } while (iVar8 < iVar2);
      }
    }
  }
  return 0;
}

