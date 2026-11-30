// rea decompile_all
// name: FUN_82d77d00
// address: 0x82d77d00
// body: available
// range: 0x82d77d00-0x82d77e27 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ff5f3bd560b016715e40a8f6a2667df7d7fab852f8574e68cb8afd41fa42f7d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d77e14 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82d77e24 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_solver_probe/seeds.tsv (sha256 4b509958ac2146dac0f6d054f57740cabb395c53590375ee68a6fe8b679b1293: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d77d00(undefined8 param_1,longlong param_2,ulonglong param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar5;
  undefined8 uVar6;
  
  iVar1 = FUN_82efc904();
  iVar4 = (int)param_2;
  if ((((-1 < iVar4) && (iVar4 < 2)) && ((param_3 & 0xffffffff) != 0)) &&
     ((((int *)param_3)[0x1bcc] != 0 && (iVar2 = func_0x82e306f0(), iVar2 == 0)))) {
    uVar5 = 0;
    uVar6 = 0;
    do {
      iVar2 = (**(code **)(*(int *)param_3 + 0x120))(param_3,uVar5);
      if (iVar2 != 0) {
        iVar3 = *(int *)((int)((param_2 + 0x1d4U + (param_2 + 0x1d4U & 0x7fffffff) * 2 & 0xffffffff)
                              << 2) + iVar2);
        if (((iVar3 == 3) || (iVar3 == 1)) || (iVar3 == 4)) {
LAB_82d77e18:
          FUN_82efc954(1);
          return;
        }
        iVar3 = func_0x82c1e0b8(uVar6,iVar2,0x72);
        if (iVar3 != 0) {
          if ((*(float *)(iVar2 + 0x30) <= (float)*(ushort *)(iVar3 + 2)) &&
             (iVar2 = func_0x82e30760(*(undefined4 *)(iVar1 + 0x6f30),*(undefined4 *)(iVar3 + 4),
                                      *(undefined4 *)(iVar2 + 0x4c)), iVar2 == iVar4))
          goto LAB_82d77e18;
        }
      }
      uVar5 = uVar5 + 1;
    } while ((uVar5 & 0xffffffff) < 0x11);
  }
  FUN_82efc954(0);
  return;
}

