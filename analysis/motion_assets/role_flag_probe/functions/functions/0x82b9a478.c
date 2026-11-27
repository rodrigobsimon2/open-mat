// rea decompile_all
// name: FUN_82b9a478
// address: 0x82b9a478
// body: available
// range: 0x82b9a478-0x82b9a5af inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62fceea403996ab7176db317392efe8192c49c846b799aa09a5f9680c7d21747
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82b9a594 to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82b9a5ac to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/role_flag_probe/seeds.tsv (sha256 eff2d6c91f2aa94fb55d0a5d4006f5a37227e56cace29692955f5bb6129f52ac: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b9a478(undefined8 param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  longlong lVar4;
  bool bVar5;
  int iVar6;
  
  piVar1 = (int *)FUN_82efc908();
  if ((param_2 == 1) && ((piVar1[0x1b0e] != 0 || (*(char *)(piVar1[0x1bb9] + 0x4d1) != '\0')))) {
    if (*(int *)(piVar1[0x1bb9] + 0x580) != 0) {
      iVar6 = piVar1[0x1bb9] + 0x24;
      iVar2 = func_0x82235cb0(iVar6,0x92,0);
      iVar3 = func_0x82235cb0(iVar6,0xdf,0);
      bVar5 = false;
      if (iVar3 == 0) {
        iVar3 = func_0x82235cb0(iVar6,2,0);
        bVar5 = iVar3 == 0;
        if (bVar5) {
          iVar3 = (**(code **)(*piVar1 + 0xbc))(piVar1);
          if ((-1 < iVar3) && (iVar3 < 10)) {
            iVar3 = *(int *)((iVar3 + 0x5f) * 4 + DAT_83574a08);
            if (iVar3 != 0) {
              iVar2 = func_0x82235cb0((ulonglong)*(uint *)(iVar3 + 0x6ee4) + 0x24,0x92,0);
            }
          }
        }
      }
      if ((iVar2 != 0) && (*(int *)(iVar2 + 4) == 1)) {
        bVar5 = bVar5 == false;
      }
      FUN_82efc958(bVar5);
      return;
    }
  }
  lVar4 = (ulonglong)(uint)piVar1[0x1b18] + 1;
  FUN_82efc958(lVar4 - ((ulonglong)(uint)piVar1[0x1b18] + (ulonglong)(lVar4 == 0)));
  return;
}

