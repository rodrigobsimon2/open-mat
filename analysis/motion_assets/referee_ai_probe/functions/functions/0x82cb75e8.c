// rea decompile_all
// name: FUN_82cb75e8
// address: 0x82cb75e8
// body: available
// range: 0x82cb75e8-0x82cb776b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cb75e8(void)

{
  short sVar1;
  int iVar2;
  int iVar4;
  undefined8 uVar3;
  short *psVar5;
  int iVar6;
  int *piVar7;
  double dVar8;
  
  iVar4 = FUN_82efc900();
  iVar6 = 0;
  piVar7 = (int *)(iVar4 + 0x7518);
  while( true ) {
    iVar2 = *piVar7;
    if (*(int *)(*(int *)(iVar2 + 0x6ee4) + 0x334) == 3) {
      uVar3 = func_0x82b9c7e8(iVar2,*(int *)(iVar2 + 0x6ee4) + 0x330);
      psVar5 = (short *)func_0x82b97330(iVar2,uVar3);
    }
    else {
      uVar3 = func_0x82b994e8();
      psVar5 = (short *)func_0x82b99578(iVar2,uVar3);
    }
    if (*(int *)(iVar2 + 0x6c38) != 0) break;
    dVar8 = (double)(**(code **)(**(int **)(iVar2 + 0x6ee4) + 0x30))(*(int **)(iVar2 + 0x6ee4),0x23)
    ;
    if (((psVar5 != (short *)0x0) && ((psVar5[2] == 4 || (psVar5[2] == 0x195)))) &&
       ((float)(longlong)(int)dVar8 < *(float *)(*(int *)(iVar2 + 0x6ee4) + 0x30))) {
      *(undefined4 *)(iVar4 + 0x76e0) = 1;
    }
    iVar6 = iVar6 + 1;
    piVar7 = piVar7 + 1;
    if (1 < iVar6) {
      return 0;
    }
  }
  if (psVar5 != (short *)0x0) {
    if ((psVar5[2] == 4) && (psVar5[4] == 0x16)) {
      return 0;
    }
    if (((((*psVar5 == 0) && (psVar5[2] == 0xe)) && (psVar5[3] == 0)) ||
        ((sVar1 = psVar5[1], sVar1 == 0x10 || (sVar1 == 0x11)))) || ((sVar1 == 7 || (sVar1 == 9))))
    {
      *(undefined4 *)(iVar4 + 0x76e0) = 1;
      return 0;
    }
  }
  *(undefined4 *)(iVar4 + 0x76e0) = 6;
  return 0;
}

