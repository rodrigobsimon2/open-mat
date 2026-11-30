// rea decompile_all
// name: FUN_82d822e8
// address: 0x82d822e8
// body: available
// range: 0x82d822e8-0x82d82413 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 489f24eeed766608970dcfb5e49da8c25df4c9c0821b4a6033792560a9448545
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_ik_probe/seeds.tsv (sha256 9739eee7625f677b7c45a8622a01356f7892cb8a383a0514a38b5a0fd7c28ad8: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d822e8(undefined8 param_1,int param_2,int param_3,undefined8 param_4,int param_5)

{
  undefined4 *puVar1;
  bool bVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  
  piVar3 = (int *)FUN_82efc8fc();
  if ((piVar3[0x1bcc] != 0) && (iVar4 = (**(code **)(*piVar3 + 0x120))(), iVar4 != 0)) {
    iVar7 = (int)param_4;
    if (param_3 < 0) {
      iVar5 = iVar4 + 0xd30;
      if (iVar7 != 0) {
        iVar5 = iVar4 + 0xde0;
      }
      entry(iVar5);
      puVar1 = (undefined4 *)((iVar7 + 0x1d4) * 0xc + iVar4);
      puVar1[1] = 0xffffffff;
      puVar1[2] = 0;
      *puVar1 = 2;
      func_0x82d7e448(piVar3,param_4);
    }
    else {
      bVar2 = false;
      iVar5 = func_0x82ba4bd8(piVar3);
      if ((iVar5 != 0) && (iVar5 = func_0x82ba4bd8(piVar3), *(int *)(iVar5 + 0x4c4) == param_2)) {
        bVar2 = true;
      }
      piVar6 = (int *)((iVar7 + 0x1d4) * 0xc + iVar4);
      if ((*piVar6 != 3) || (bVar2)) {
        piVar6[1] = param_3;
        piVar6[2] = param_5;
        *piVar6 = 1;
        if (bVar2) {
          *piVar6 = 4;
        }
        func_0x82d7e448(piVar3,param_4);
      }
    }
  }
  return;
}

