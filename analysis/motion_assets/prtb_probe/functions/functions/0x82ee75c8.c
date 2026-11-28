// rea decompile_all
// name: FUN_82ee75c8
// address: 0x82ee75c8
// body: available
// range: 0x82ee75c8-0x82ee771f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c26c54909a6112caa5e5c9099bc58e24e2224b6e8c7b2df59a1f30607902085f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82ee771c to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/prtb_probe/seeds.tsv (sha256 5ce453dfec3dfaab96cea990208b2a5ef8f604679cc28b7fc9ede57f951cd7fd: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ee75c8(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  undefined4 uVar5;
  longlong lVar6;
  int iVar7;
  undefined **ppuVar8;
  
  piVar3 = (int *)FUN_82efc904();
  if (*piVar3 != 0) {
    func_0x8279dfd0(*piVar3,2);
  }
  *piVar3 = 0;
  if (piVar3[1] != 0) {
    func_0x8279dfd0(piVar3[1],2);
  }
  piVar3[1] = 0;
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    iVar4 = func_0x8279dd90(0x11e,2);
  }
  else {
    iVar4 = func_0x8279cf88(0x11dc);
  }
  *piVar3 = iVar4;
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    iVar4 = func_0x8279dd90(0x11e,2);
  }
  else {
    iVar4 = func_0x8279cf88(0x11dc);
  }
  piVar3[1] = iVar4;
  iVar4 = 0;
  ppuVar8 = &PTR_DAT_8333bd00;
  lVar6 = 0;
  do {
    uVar5 = func_0x82eda8d0(*ppuVar8,ppuVar8[1]);
    iVar2 = (int)lVar6;
    *(undefined4 *)(iVar2 + *piVar3) = uVar5;
    if ((((DAT_83576fcc == (int *)0x0) || (iVar4 < 0)) ||
        (iVar7 = *DAT_83576fcc, *(int *)(iVar7 + 0x20) <= iVar4)) ||
       (iVar1 = *(int *)(*(int *)(iVar7 + 0x24) + iVar2 + iVar7), iVar1 < 0)) {
      *(undefined4 *)(piVar3[1] + iVar2) = *(undefined4 *)(iVar2 + *piVar3);
    }
    else {
      iVar7 = *(int *)(iVar7 + 0x1c) + iVar7;
      *(undefined4 *)(piVar3[1] + iVar2) =
           *(undefined4 *)(((uint)*(ushort *)(iVar7 + 4) + iVar1) * 4 + iVar7);
    }
    ppuVar8 = ppuVar8 + 2;
    iVar4 = iVar4 + 1;
    lVar6 = lVar6 + 4;
  } while ((int)ppuVar8 < -0x7ccc1f48);
  FUN_82edc020(piVar3);
  FUN_82efc954();
  return;
}

