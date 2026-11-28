// rea decompile_all
// name: FUN_82cee9f0
// address: 0x82cee9f0
// body: available
// range: 0x82cee9f0-0x82ceeca3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cee9f0(void)

{
  int iVar1;
  int *piVar3;
  int iVar4;
  longlong lVar2;
  int iVar5;
  int iVar6;
  double dVar7;
  
  piVar3 = (int *)FUN_82efc900();
  iVar4 = func_0x82b47b80(*piVar3);
  if (iVar4 != 0) {
    *(undefined4 *)(iVar4 + 0xf7c) = 0;
    func_0x82c73290(iVar4 + 0xef0);
  }
  iVar4 = func_0x82b7baa8(*piVar3,0);
  if (iVar4 != 0) {
    *(undefined4 *)(iVar4 + 0x74e0) = 1;
  }
  lVar2 = func_0x82b33760();
  func_0x82cce190(lVar2 + 0x80,0x18,1);
  lVar2 = func_0x82b33760();
  func_0x82cce678(lVar2 + 0x80,0);
  lVar2 = func_0x82b33760();
  func_0x82cce678(lVar2 + 0x80,1);
  iVar4 = *piVar3;
  *(undefined4 *)(iVar4 + 0x3d10) = 0xffffffff;
  *(undefined4 *)(iVar4 + 0x3d34) = 0;
  *(undefined4 *)(iVar4 + 0x3d30) = 0;
  *(undefined4 *)(iVar4 + 0x3d2c) = 0;
  dVar7 = 0.0;
  *(undefined4 *)(iVar4 + 0x3d28) = 0;
  *(undefined4 *)(iVar4 + 0x3d44) = 0xffffffff;
  *(undefined4 *)(iVar4 + 0x3d1c) = 0;
  *(undefined4 *)(iVar4 + 0x3d40) = 0xffffffff;
  *(undefined4 *)(iVar4 + 0x3d18) = 0;
  *(undefined4 *)(iVar4 + 0x3d14) = 0;
  *(undefined4 *)(iVar4 + 0x3d20) = 0;
  *(undefined4 *)(iVar4 + 0x3d24) = 0;
  *(undefined4 *)(iVar4 + 0x3d38) = 0;
  *(undefined4 *)(iVar4 + 0x3d3c) = 0x43340000;
  *(undefined4 *)(iVar4 + 0x3d58) = 0;
  *(undefined4 *)(iVar4 + 0x3d54) = 0;
  *(undefined4 *)(iVar4 + 0x3d50) = 0;
  *(undefined4 *)(iVar4 + 0x3d5c) = 0x3f800000;
  *(undefined4 *)(iVar4 + 0x3d68) = 0;
  *(undefined4 *)(iVar4 + 0x3d64) = 0;
  *(undefined4 *)(iVar4 + 0x3d60) = 0;
  *(undefined4 *)(iVar4 + 0x3d6c) = 0x3f800000;
  *(uint *)(iVar4 + 0x3d70) = *(uint *)(iVar4 + 0x3d70) & 0x7ff;
  iVar4 = *piVar3;
  *(undefined4 *)(iVar4 + 0x3d14) = 0;
  *(undefined4 *)(iVar4 + 0x3d10) = 0xffffffff;
  *(undefined4 *)(*piVar3 + 0x3d80) = 0;
  *(undefined4 *)(*piVar3 + 0x3d84) = 0;
  if (*(int **)(*piVar3 + 0x3e28) != (int *)0x0) {
    (**(code **)(**(int **)(*piVar3 + 0x3e28) + 0x24))();
  }
  if (DAT_83541ebc == '\0') {
    FUN_82b46bb0(*piVar3,10);
    iVar4 = *piVar3;
    if ((*(uint *)(iVar4 + 0x3bfc) & 1) != 0) {
      *(uint *)(iVar4 + 0x3ae8) = *(uint *)(iVar4 + 0x3ae8) | 8;
      func_0x82b6b2c0(*piVar3,1);
    }
    if (*(int *)(*piVar3 + 700) == 0) {
      *(undefined4 *)(*piVar3 + 0x2b8) = 1;
    }
    iVar4 = 0;
    iVar6 = 0x17c;
    *(undefined4 *)(*piVar3 + 0x3a80) = 1;
    *(undefined4 *)(*piVar3 + 0x2f8) = 1;
    *(undefined4 *)(*piVar3 + 0x3a50) = 0xffffffff;
    *(undefined4 *)(*piVar3 + 0x3a48) = 0;
    *(undefined4 *)(*piVar3 + 0x3a64) = 0;
    *(uint *)(*piVar3 + 0x3ae8) = *(uint *)(*piVar3 + 0x3ae8) & 0xfffffff7;
    do {
      if (((-1 < iVar4) && (iVar4 < 10)) && (iVar1 = *(int *)(iVar6 + *piVar3), iVar1 != 0)) {
        (**(code **)(**(int **)(iVar1 + 0x426c) + 0xc))();
        func_0x82c1cbc0(iVar1 + 0x5220);
        func_0x82c1cbc0(iVar1 + 0x524c);
        func_0x82c1cbc0(iVar1 + 0x5278);
        iVar5 = func_0x82c8be48(iVar1);
        if (iVar5 != 0) {
          lVar2 = func_0x82c8be48(iVar1);
          func_0x82e62060(lVar2 + 0x120);
        }
      }
      iVar6 = iVar6 + 4;
      iVar4 = iVar4 + 1;
    } while (iVar6 < 0x184);
  }
  else {
    func_0x82b7b1a8();
    FUN_82ce99f8();
    *(undefined4 *)(*piVar3 + 0x2c0) = 1;
    iVar4 = *piVar3;
    *(float *)(iVar4 + 0x3d14) = (float)dVar7;
    *(undefined4 *)(iVar4 + 0x3d10) = 400;
    if (piVar3[1] != 0) {
      func_0x82cf2010();
    }
  }
  return;
}

