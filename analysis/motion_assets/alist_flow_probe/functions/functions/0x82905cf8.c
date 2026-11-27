// rea decompile_all
// name: FUN_82905cf8
// address: 0x82905cf8
// body: available
// range: 0x82905cf8-0x82905e07 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 348a6032771226ab2a14750f881bd65a2957158612cf2cb72544f52cc26b3b5e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82905e04 to 0x82efc93c FUN_82efc93c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/alist_flow_probe/seeds.tsv (sha256 14a7f77e8be22b4f3d89b4314e8f36ef29364f87b4cccd11c545abf96329da17: 15 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 14 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82905cf8(void)

{
  uint uVar1;
  int iVar2;
  int *piVar4;
  int iVar5;
  undefined8 uVar3;
  int iVar6;
  longlong lVar7;
  int *piVar8;
  int *piVar9;
  
  piVar4 = (int *)FUN_82efc8ec();
  func_0x82905c48();
  lVar7 = 2;
  piVar8 = piVar4 + 0xdb89;
  do {
    if (piVar8[1] != 0) {
      func_0x8279dfd0(piVar8[1],2);
    }
    lVar7 = lVar7 + -1;
    piVar8 = piVar8 + 1;
    *piVar8 = 0;
  } while (lVar7 != 0);
  iVar6 = 0;
  piVar8 = piVar4;
  do {
    piVar9 = piVar8 + 1;
    uVar1 = *(uint *)(DAT_8357498c + 4);
    lVar7 = ((ulonglong)uVar1 & 0x3fffffff) << 2;
    if (0x3fffffff < uVar1) {
      lVar7 = -1;
    }
    iVar5 = func_0x8279d3b0();
    if (iVar5 == 0) {
      uVar3 = func_0x8279dd90((lVar7 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar3 = func_0x8279cf88(lVar7);
    }
    piVar8[0xdb8a] = (int)uVar3;
    FUN_82efca20(uVar3,0,uVar1 << 2);
    iVar5 = 0;
    if (0 < *piVar9) {
      do {
        iVar2 = iVar6 + iVar5;
        iVar5 = iVar5 + 1;
        *(undefined4 *)(piVar4[iVar2 * 0xd5 + 3] * 4 + piVar8[0xdb8a]) = 1;
      } while (iVar5 < *piVar9);
    }
    iVar6 = iVar6 + 0x80;
    piVar8 = piVar9;
  } while (iVar6 < 0x100);
  FUN_82efc93c(1);
  return;
}

