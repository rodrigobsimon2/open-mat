// rea decompile_all
// name: FUN_82db0a28
// address: 0x82db0a28
// body: available
// range: 0x82db0a28-0x82db0c1b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


byte FUN_82db0a28(undefined8 param_1,int param_2)

{
  bool bVar1;
  bool bVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  byte bVar6;
  double dVar7;
  double dVar8;
  
  piVar3 = (int *)FUN_82efc908();
  iVar4 = func_0x82b9a478(piVar3[1],0);
  iVar5 = piVar3[1];
  bVar1 = *(int *)(iVar5 + 0x3c7c) == 1;
  if ((param_2 == 1) && (*(int *)(iVar5 + 0x3c8c) != -1)) {
    bVar1 = *(int *)(iVar5 + 0x3c8c) == 1;
  }
  if (*(int *)(iVar5 + 0x3c88) != -1) {
    bVar1 = *(int *)(iVar5 + 0x3c88) == 1;
  }
  if (((iVar4 == 0) && (param_2 == 3)) && (*(int *)(iVar5 + 0x3c80) != -1)) {
    bVar1 = *(int *)(iVar5 + 0x3c80) == 1;
  }
  bVar6 = -bVar1 & 0x14;
  if ((iVar4 == 0) && (iVar5 = (**(code **)(*piVar3 + 0xfc))(piVar3), iVar5 != 0)) {
    iVar5 = func_0x82ec55c0(piVar3);
    dVar8 = 0.0;
    if ((iVar5 == 0) ||
       ((iVar5 = func_0x82ec55c0(piVar3), *(int *)(iVar5 + 0x3c90) == 0 ||
        (bVar2 = true, (double)*(float *)(iVar5 + 0x3c94) <= dVar8)))) {
      bVar2 = false;
    }
    if (((param_2 == 2) || (param_2 == 1)) && (bVar2)) {
      if (bVar1) {
        dVar7 = (double)func_0x82edbfd8(DAT_83576fd0,600);
        iVar5 = func_0x82ec55c0(piVar3);
        if (((*(int *)(iVar5 + 0x3c90) != 0) && (dVar8 < (double)*(float *)(iVar5 + 0x3c94))) &&
           (dVar8 < (double)*(float *)(iVar5 + 0x3c98))) {
          dVar8 = (double)((float)((double)*(float *)(iVar5 + 0x3c94) /
                                  (double)*(float *)(iVar5 + 0x3c98)) * 100.0);
        }
        if (dVar7 < dVar8) {
          bVar6 = 0x16;
        }
        else {
          bVar6 = 0x1c;
        }
      }
      else {
        bVar6 = 0x15;
      }
    }
  }
  return bVar6;
}

