// rea decompile_all
// name: FUN_82ced5e0
// address: 0x82ced5e0
// body: available
// range: 0x82ced5e0-0x82ced8c3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2b4895d64b3263dd4592e38dc557eaafa2ba2b7eeb106e303d0a6e94041c315f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest_probe/seeds.tsv (sha256 046195926b4c22ac094930d73c667c68c6adc7e696e5b35323b420adfaf24d85: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ced5e0(void)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int *piVar6;
  longlong lVar7;
  double dVar8;
  double dVar9;
  
  piVar1 = (int *)FUN_82efc904();
  *(uint *)(*piVar1 + 0x3d70) = *(uint *)(*piVar1 + 0x3d70) & 0xfffff7ff;
  iVar3 = DAT_833c88bc;
  dVar9 = 0.0;
  if ((DAT_83574960 & 1) == 0) {
    if (DAT_833c88bc != 0) {
      *(undefined4 *)(DAT_833c88bc + 0x20) = 0;
      *(undefined4 *)(iVar3 + 0x14) = 1;
      *(undefined4 *)(iVar3 + 0x1c) = 0xbd4ccccd;
      *(undefined4 *)(iVar3 + 0x24) = 0x3f000000;
    }
  }
  else {
    if (DAT_833dfa84 != 0) {
      func_0x827d28b8();
    }
    iVar3 = DAT_8335e8a8;
    if ((DAT_8335e8a8 != 0) && (dVar8 = (double)func_0x82345ed8(DAT_8335e8a8), dVar8 < 1.0)) {
      func_0x82347278(iVar3,1);
    }
  }
  *(undefined4 *)(*piVar1 + 0x328) = 1;
  if (piVar1[0x14] == 0) {
    (**(code **)(*(int *)*piVar1 + 0x18))();
    iVar3 = DAT_8344ac48;
    if (DAT_8344ac48 != 0) {
      func_0x82b40178(DAT_8344ac48);
      func_0x82b3ee10(iVar3);
    }
    piVar1[7] = 0;
    piVar1[6] = -1;
    piVar1[8] = 0;
    piVar2 = piVar1 + 9;
    piVar1[9] = 0;
    lVar7 = 10;
    do {
      piVar2 = piVar2 + 1;
      *piVar2 = -1;
      lVar7 = lVar7 + -1;
    } while (lVar7 != 0);
    if (*(int **)(*piVar1 + 0x3e28) != (int *)0x0) {
      (**(code **)(**(int **)(*piVar1 + 0x3e28) + 0x24))();
    }
    if (iVar3 != 0) {
      func_0x82b3f108(iVar3);
      piVar6 = piVar1 + 10;
      func_0x82b41618(iVar3,piVar6,2);
      iVar5 = 0;
      iVar4 = 0;
      piVar2 = piVar6;
      do {
        if (*piVar2 == -1) break;
        iVar4 = iVar4 + 1;
        iVar5 = iVar5 + 1;
        piVar2 = piVar2 + 1;
      } while (iVar4 < 10);
      piVar1[7] = iVar5;
      if (iVar5 == 0) {
        func_0x82b41618(iVar3,piVar6,0);
        iVar3 = 0;
        iVar5 = 0;
        do {
          if (*piVar6 == -1) break;
          iVar5 = iVar5 + 1;
          iVar3 = iVar3 + 1;
          piVar6 = piVar6 + 1;
        } while (iVar5 < 10);
        piVar1[7] = iVar3;
      }
    }
    iVar3 = *piVar1;
    *(float *)(iVar3 + 0x3d14) = (float)dVar9;
    *(undefined4 *)(iVar3 + 0x3d10) = 0x191;
    *(float *)(*piVar1 + 0x3d18) = DAT_833c80f0 * DAT_8333a044 * 2.0;
  }
  else {
    *(undefined4 *)(*piVar1 + 0x3e24) = 1;
    *(undefined4 *)(*piVar1 + 0x3a8c) = 5;
    iVar3 = *piVar1;
    *(float *)(iVar3 + 0x3d14) = (float)dVar9;
    *(undefined4 *)(iVar3 + 0x3d10) = 0x194;
    *(float *)(*piVar1 + 0x3d18) = DAT_833c80f0 * DAT_8333a044 * 2.0;
    func_0x82b48500(0);
  }
  if ((piVar1[1] != 0) && (DAT_8333a370 == 0)) {
    *(undefined4 *)(*piVar1 + 0x3a80) = 1;
    func_0x82cf1cf0(piVar1[1],3,7,0);
  }
  return 0;
}

