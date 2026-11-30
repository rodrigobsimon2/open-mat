// rea decompile_all
// name: FUN_82d81370
// address: 0x82d81370
// body: available
// range: 0x82d81370-0x82d8149f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0530d65d02b0d1ffc0597cffc97e7f1064e07c598c3304b2d4040188dd9c509e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d81450 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82d8149c to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/limb_ik_probe/seeds.tsv (sha256 46890a32751cea1e9eb32d2e9be911c7f14806accd341b62bb550085465a20d2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d81370(undefined8 param_1,double param_2,double param_3,undefined8 param_4,
                 longlong param_5,longlong param_6,int param_7,undefined8 param_8,int param_9,
                 int param_10)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  ulonglong uVar7;
  longlong lVar8;
  uint *puVar9;
  double extraout_f1;
  
  iVar6 = (int)param_8;
  uVar5 = (undefined4)((ulonglong)param_8 >> 0x20);
  iVar3 = FUN_82efc904();
  if (((*(int *)(iVar3 + 0xbc4) != 0) && (-1 < (int)param_6)) && ((int)param_6 < 5)) {
    iVar4 = (int)param_5;
    if (iVar4 == 0x10) {
      uVar1 = *(uint *)(iVar3 + 0x6ee4);
    }
    else {
      if ((iVar4 < 0) || (0xf < iVar4)) goto LAB_82d81498;
      uVar1 = *(uint *)((int)((param_5 + 0x1bbbU & 0xffffffff) << 2) + iVar3);
    }
    uVar7 = (ulonglong)uVar1;
    if (uVar7 != 0) {
      if (param_7 == 0) {
        func_0x82d76a68(param_6 * 0xb0 + uVar7 + 0xd30);
        if (param_10 != 0) {
          puVar9 = (uint *)(iVar3 + 0x6ee8);
          lVar8 = 0x10;
          do {
            puVar9 = puVar9 + 1;
            func_0x82d76a68((ulonglong)*puVar9 + param_6 * 0xb0 + 0xd30);
            lVar8 = lVar8 + -1;
          } while (lVar8 != 0);
        }
      }
      else {
        if (param_9 == 0) {
          param_9 = *(int *)(*(int *)(iVar3 + 0xbc4) + 0x38);
        }
        if (param_9 == 0) goto LAB_82d81498;
        uVar2 = *(undefined4 *)(param_9 + 0x664);
        if (iVar6 != 0) {
          lVar8 = param_6 * 0xb0 + uVar7;
          iVar4 = (int)lVar8;
          *(float *)(iVar4 + 0xdd0) = (float)extraout_f1;
          *(undefined4 *)(iVar4 + 0xd30) = 1;
          *(float *)(iVar4 + 0xdd4) = (float)param_2;
          *(undefined4 *)(iVar4 + 0xd34) = uVar2;
          *(float *)(iVar4 + 0xdd8) = (float)param_3;
          FUN_82efcac0(lVar8 + 0xd40,CONCAT44(uVar5,iVar6),0x90);
          func_0x82d7dea8(iVar3,param_6);
          FUN_82efc954();
          return;
        }
      }
      func_0x82d7dea8(iVar3,param_6);
    }
  }
LAB_82d81498:
  FUN_82efc954();
  return;
}

