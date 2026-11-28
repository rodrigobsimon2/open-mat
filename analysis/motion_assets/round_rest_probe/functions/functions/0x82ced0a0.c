// rea decompile_all
// name: FUN_82ced0a0
// address: 0x82ced0a0
// body: available
// range: 0x82ced0a0-0x82ced31b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2b4895d64b3263dd4592e38dc557eaafa2ba2b7eeb106e303d0a6e94041c315f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest_probe/seeds.tsv (sha256 046195926b4c22ac094930d73c667c68c6adc7e696e5b35323b420adfaf24d85: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ced0a0(undefined8 param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  int *piVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  longlong lVar7;
  double dVar8;
  
  piVar3 = (int *)FUN_82efc904();
  *(float *)(*piVar3 + 0x3d18) = -(DAT_833c80f0 * DAT_8333a044 - *(float *)(*piVar3 + 0x3d18));
  dVar8 = 0.0;
  if (*(float *)(*piVar3 + 0x3d18) <= 0.0) {
    *(undefined4 *)(*piVar3 + 0x3d18) = 0;
    iVar1 = *(int *)(*piVar3 + 0x3e28);
    if ((iVar1 != 0) && (*(int *)(iVar1 + 0x54) != 0)) {
      func_0x82b46bb0(*piVar3,0);
    }
  }
  uVar5 = 0x70;
  uVar6 = 0x6c;
  if (param_2 == 0x6d) {
    uVar5 = 0x70;
    uVar6 = 0x6c;
  }
  else if (param_2 == 0xd1) {
    uVar5 = 0xd4;
    uVar6 = 0xd0;
  }
  else if (param_2 == 0x135) {
    uVar5 = 0x138;
    uVar6 = 0x134;
  }
  uVar2 = *(uint *)(*piVar3 + 0x3d70);
  if ((uVar2 & 0x80000000) == 0) {
    if ((uVar2 & 0x10000000) != 0) {
      piVar3[7] = 0;
      piVar3[6] = -1;
      piVar4 = piVar3 + 9;
      piVar3[8] = 0;
      piVar3[9] = 0;
      lVar7 = 10;
      do {
        piVar4 = piVar4 + 1;
        *piVar4 = -1;
        lVar7 = lVar7 + -1;
      } while (lVar7 != 0);
      piVar3[9] = 1;
      (**(code **)(**(int **)(*piVar3 + 0x3e28) + 0x2c))();
      *(uint *)(*piVar3 + 0x3d70) = *(uint *)(*piVar3 + 0x3d70) | 0x2000000;
      *(uint *)(*piVar3 + 0x3d70) = *(uint *)(*piVar3 + 0x3d70) & 0xdfffffff;
      iVar1 = *piVar3;
      *(float *)(iVar1 + 0x3d14) = (float)dVar8;
      *(undefined4 *)(iVar1 + 0x3d10) = uVar5;
      func_0x82b33760();
      func_0x82b33830();
      return 0;
    }
    if (piVar3[9] != 0) {
      piVar3[9] = 0;
      piVar3[8] = piVar3[8] + 1;
      (**(code **)(**(int **)(*piVar3 + 0x3e28) + 0x2c))();
      func_0x82746b40(*(undefined4 *)(*piVar3 + 0x3dbc),(int)(DAT_833c80d4 * 0.5));
      iVar1 = *piVar3;
      *(float *)(iVar1 + 0x3d14) = (float)dVar8;
      *(undefined4 *)(iVar1 + 0x3d10) = uVar6;
      return 1;
    }
  }
  else {
    piVar3[7] = 0;
    piVar3[6] = -1;
    piVar4 = piVar3 + 9;
    piVar3[8] = 0;
    piVar3[9] = 0;
    lVar7 = 10;
    do {
      piVar4 = piVar4 + 1;
      *piVar4 = -1;
      lVar7 = lVar7 + -1;
    } while (lVar7 != 0);
    piVar3[9] = 1;
    (**(code **)(**(int **)(*piVar3 + 0x3e28) + 0x2c))();
    *(uint *)(*piVar3 + 0x3d70) = *(uint *)(*piVar3 + 0x3d70) | 0x2000000;
    *(uint *)(*piVar3 + 0x3d70) = *(uint *)(*piVar3 + 0x3d70) | 0x20000000;
    iVar1 = *piVar3;
    *(float *)(iVar1 + 0x3d14) = (float)dVar8;
    *(undefined4 *)(iVar1 + 0x3d10) = uVar5;
    func_0x82b33760();
    func_0x82b33830();
  }
  return 0;
}

