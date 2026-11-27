// rea decompile_all
// name: FUN_82d94678
// address: 0x82d94678
// body: available
// range: 0x82d94678-0x82d947f7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 055b7e3a179519bdc1f0dd03f164d0b26e7ae5be75e721640722c1603f457c50
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ai_tree_probe/seeds.tsv (sha256 73699ca58ecaef098535245f5c3254dd9d287c1de09921511bbbdb74bed393ba: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d94678(undefined8 param_1)

{
  longlong lVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  double dVar8;
  
  lVar1 = func_0x827b4558();
  dVar8 = (double)func_0x827b4a70(param_1,-lVar1);
  iVar7 = (int)dVar8;
  dVar8 = (double)func_0x827b4a70(param_1,1 - lVar1);
  if (iVar7 < 0) {
    if (iVar7 == -1) {
      iVar6 = 0;
      iVar7 = *(int *)(DAT_83532b60 + 0x24);
      if (0 < *(int *)(iVar7 + 8)) {
        iVar4 = 0;
        do {
          if ((iVar6 < 0) || (*(int *)(iVar7 + 8) <= iVar6)) {
            iVar7 = 0;
          }
          else {
            iVar7 = *(int *)(iVar7 + 4) + iVar4;
          }
          *(short *)(iVar7 + 0x2e) = (short)(int)dVar8;
          iVar6 = iVar6 + 1;
          iVar4 = iVar4 + 0x34;
          iVar7 = *(int *)(DAT_83532b60 + 0x24);
        } while (iVar6 < *(int *)(iVar7 + 8));
      }
    }
  }
  else {
    iVar4 = 0;
    iVar6 = *(int *)(DAT_83532b60 + 0x24);
    if (0 < *(int *)(iVar6 + 8)) {
      iVar3 = 0;
      iVar2 = DAT_83532b60;
      do {
        if ((iVar4 < 0) || (*(int *)(iVar6 + 8) <= iVar4)) {
          iVar5 = 0;
        }
        else {
          iVar5 = *(int *)(iVar6 + 4) + iVar3;
        }
        if (*(short *)(iVar5 + 0x2a) == iVar7) {
          if ((iVar4 < 0) || (*(int *)(iVar6 + 8) <= iVar4)) {
            iVar6 = 0;
          }
          else {
            iVar6 = *(int *)(iVar6 + 4) + iVar3;
          }
          *(short *)(iVar6 + 0x2e) = (short)(int)dVar8;
          iVar2 = DAT_83532b60;
        }
        iVar6 = *(int *)(iVar2 + 0x24);
        iVar4 = iVar4 + 1;
        iVar3 = iVar3 + 0x34;
      } while (iVar4 < *(int *)(iVar6 + 8));
    }
  }
  return 0;
}

