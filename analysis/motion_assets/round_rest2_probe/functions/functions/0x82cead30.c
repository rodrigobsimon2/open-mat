// rea decompile_all
// name: FUN_82cead30
// address: 0x82cead30
// body: available
// range: 0x82cead30-0x82ceaeaf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cead30(undefined8 param_1,int param_2)

{
  int iVar1;
  int *piVar3;
  undefined8 uVar2;
  uint uVar4;
  int *piVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  longlong lVar8;
  double dVar9;
  
  piVar3 = (int *)FUN_82efc90c();
  uVar7 = 0x70;
  uVar2 = 0;
  dVar9 = 0.0;
  if (param_2 == 0x6f) {
    uVar6 = 0x6c;
    uVar7 = 0x70;
    uVar2 = 1;
LAB_82cead98:
    iVar1 = *piVar3;
    *(undefined4 *)(iVar1 + 0x3d10) = uVar6;
  }
  else {
    if (param_2 != 0xd3) {
      if (param_2 != 0x137) goto LAB_82ceada4;
      uVar6 = 0x134;
      uVar7 = 0x138;
      goto LAB_82cead98;
    }
    iVar1 = *piVar3;
    uVar7 = 0xd0;
    *(undefined4 *)(iVar1 + 0x3d10) = 0xd0;
  }
  *(undefined4 *)(iVar1 + 0x3d14) = 0;
LAB_82ceada4:
  if ((*(uint *)(*piVar3 + 0x3d70) & 0x80000000) == 0) {
    if ((*(uint *)(*piVar3 + 0x3d70) & 0x10000000) == 0) {
      return uVar2;
    }
    piVar3[7] = 0;
    piVar3[8] = 0;
    piVar3[9] = 0;
    piVar3[6] = -1;
    piVar5 = piVar3 + 9;
    lVar8 = 10;
    do {
      piVar5 = piVar5 + 1;
      *piVar5 = -1;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
    (**(code **)(**(int **)(*piVar3 + 0x3e28) + 0x2c))();
    *(uint *)(*piVar3 + 0x3d70) = *(uint *)(*piVar3 + 0x3d70) | 0x2000000;
    iVar1 = *piVar3;
    uVar4 = *(uint *)(iVar1 + 0x3d70) & 0xdfffffff;
  }
  else {
    piVar3[7] = 0;
    piVar3[8] = 0;
    piVar3[9] = 0;
    piVar3[6] = -1;
    piVar5 = piVar3 + 9;
    lVar8 = 10;
    do {
      piVar5 = piVar5 + 1;
      *piVar5 = -1;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
    (**(code **)(**(int **)(*piVar3 + 0x3e28) + 0x2c))();
    *(uint *)(*piVar3 + 0x3d70) = *(uint *)(*piVar3 + 0x3d70) | 0x2000000;
    iVar1 = *piVar3;
    uVar4 = *(uint *)(iVar1 + 0x3d70) | 0x20000000;
  }
  *(uint *)(iVar1 + 0x3d70) = uVar4;
  iVar1 = *piVar3;
  *(float *)(iVar1 + 0x3d14) = (float)dVar9;
  *(undefined4 *)(iVar1 + 0x3d10) = uVar7;
  func_0x82b33760();
  func_0x82b33830();
  return 0;
}

