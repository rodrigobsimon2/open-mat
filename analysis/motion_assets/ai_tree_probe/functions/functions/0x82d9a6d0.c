// rea decompile_all
// name: FUN_82d9a6d0
// address: 0x82d9a6d0
// body: available
// range: 0x82d9a6d0-0x82d9a857 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 055b7e3a179519bdc1f0dd03f164d0b26e7ae5be75e721640722c1603f457c50
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d9a854 to 0x82efc944 FUN_82efc944 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ai_tree_probe/seeds.tsv (sha256 73699ca58ecaef098535245f5c3254dd9d287c1de09921511bbbdb74bed393ba: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d9a6d0(void)

{
  int iVar1;
  int iVar3;
  undefined8 uVar2;
  int iVar4;
  int iVar5;
  longlong lVar6;
  int iVar7;
  double dVar8;
  double dVar9;
  undefined4 local_60 [24];
  
  iVar3 = FUN_82efc8f4();
  iVar1 = *(int *)(iVar3 + 0x44);
  uVar2 = 0;
  if (*(int *)(iVar1 + 0xd14) == 0) {
    iVar5 = *(int *)(iVar1 + 0x3988) + 5;
    if (*(int *)(iVar1 + 0x3988) + 2 < 3) {
      iVar5 = *(int *)(iVar1 + 0x7c8);
    }
  }
  else {
    iVar5 = 5;
  }
  iVar1 = *(int *)((iVar5 + 0x21) * 4 + DAT_83574a68);
  local_60[0] = 0;
  if (iVar1 != 0) {
    lVar6 = 0;
    if (0 < *(int *)(*(int *)(iVar3 + 0x24) + 8)) {
      iVar7 = 0;
      dVar9 = 0.0;
      do {
        iVar4 = func_0x82d9ae08(iVar1,iVar5,lVar6,0,local_60,1);
        if (iVar4 != 0) {
          if ((int)*(char *)(iVar4 + 3) <= *(int *)(iVar3 + 0xd0) + 1) {
            *(undefined4 *)(iVar3 + 0xd4) = 0;
            dVar8 = (double)func_0x82d9a110(dVar9,iVar3,iVar4,iVar5);
            if (dVar8 == dVar9) {
              iVar4 = *(char *)(iVar4 + 3) + -1;
              if ((-2 < iVar4) && (iVar4 < *(int *)(iVar3 + 0xd0))) {
                *(int *)(iVar3 + 0xd0) = iVar4;
              }
            }
            else {
              *(int *)(iVar3 + 0xd0) = (int)*(char *)(iVar4 + 3);
              iVar4 = *(int *)(*(int *)(DAT_83532b60 + 0x24) + 4) + iVar7;
              if ((1 << (5U - *(int *)(*(int *)(DAT_83532b60 + 0x44) + 0x3bf8) & 0x3f) &
                  (int)*(short *)(iVar4 + 0x30)) != 0) {
                *(undefined4 *)(iVar4 + 0x1c) = 1;
              }
            }
          }
        }
        lVar6 = lVar6 + 1;
        iVar7 = iVar7 + 0x34;
      } while ((int)lVar6 < *(int *)(*(int *)(iVar3 + 0x24) + 8));
    }
    uVar2 = 1;
  }
  FUN_82efc944(uVar2);
  return;
}

