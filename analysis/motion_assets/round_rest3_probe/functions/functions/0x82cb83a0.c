// rea decompile_all
// name: FUN_82cb83a0
// address: 0x82cb83a0
// body: available
// range: 0x82cb83a0-0x82cb8477 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82cb83a0(void)

{
  int iVar1;
  int iVar2;
  undefined2 uVar5;
  int iVar3;
  int *piVar4;
  longlong lVar6;
  int *piVar7;
  int iVar8;
  double dVar9;
  double dVar10;
  
  iVar2 = FUN_82efc900();
  iVar1 = iRam83576fd8;
  if (iRam83576fd8 == 0) {
    iVar8 = 1;
  }
  else {
    iVar8 = 1;
    piVar7 = (int *)(iVar2 + 0x7518);
    lVar6 = 2;
    do {
      iVar2 = *piVar7;
      if (iVar2 != 0) {
        uVar5 = func_0x82c5d490(iVar2);
        iVar3 = func_0x82eddc18(iVar1,0xd,0x4a,uVar5,0,iVar2,0);
        if (((iVar3 != 0) && (*(undefined4 *)(iVar2 + 0x5148) = 0, iVar8 != 0)) &&
           (piVar4 = (int *)func_0x82ba4bd8(iVar2), piVar4 != (int *)0x0)) {
          dVar10 = (double)(float)piVar4[0xc];
          dVar9 = (double)(**(code **)(*piVar4 + 0x30))(piVar4,0xf4);
          if (dVar10 <= dVar9) {
            iVar8 = 0;
          }
        }
      }
      lVar6 = lVar6 + -1;
      piVar7 = piVar7 + 1;
    } while (lVar6 != 0);
  }
  return iVar8;
}

