// rea decompile_all
// name: FUN_82cb6c88
// address: 0x82cb6c88
// body: available
// range: 0x82cb6c88-0x82cb6e17 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cb6c88(void)

{
  int *piVar1;
  float *pfVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  float local_80;
  float fStack_7c;
  float local_78;
  
  FUN_82efc900();
  pfVar2 = (float *)FUN_82efd1b0();
  iVar4 = 0;
  iVar5 = 0;
  iVar6 = 0x17c;
  dVar12 = 0.0;
  dVar9 = dVar12;
  dVar10 = dVar12;
  dVar8 = dVar12;
  dVar11 = dVar12;
  dVar13 = dVar12;
  do {
    if ((-1 < iVar5) && (iVar5 < 10)) {
      piVar1 = *(int **)(iVar6 + DAT_83574a08);
      if ((piVar1 != (int *)0x0) && (iVar3 = (**(code **)(*piVar1 + 0xb8))(piVar1), iVar3 == 0)) {
        iVar3 = (**(code **)(*piVar1 + 8))(piVar1,piVar1[0x16a]);
        local_80 = (float)((ulonglong)*(undefined8 *)(iVar3 + 0x30) >> 0x20);
        dVar7 = (double)local_80;
        fStack_7c = (float)*(undefined8 *)(iVar3 + 0x30);
        local_78 = (float)((ulonglong)*(undefined8 *)(iVar3 + 0x38) >> 0x20);
        if (iVar4 == 0) {
          dVar9 = (double)fStack_7c;
          dVar8 = (double)local_78;
          dVar12 = dVar7;
          dVar10 = dVar9;
          dVar11 = dVar8;
          dVar13 = dVar7;
        }
        else {
          if (dVar7 < dVar13) {
            dVar13 = dVar7;
          }
          if (dVar12 < dVar7) {
            dVar12 = dVar7;
          }
          dVar7 = (double)fStack_7c;
          if (dVar7 < dVar9) {
            dVar9 = dVar7;
          }
          if (dVar10 < dVar7) {
            dVar10 = dVar7;
          }
          dVar7 = (double)local_78;
          if (dVar7 < dVar8) {
            dVar8 = dVar7;
          }
          if (dVar11 < dVar7) {
            dVar11 = dVar7;
          }
        }
        iVar4 = iVar4 + 1;
      }
    }
    iVar6 = iVar6 + 4;
    iVar5 = iVar5 + 1;
  } while (iVar6 < 0x184);
  pfVar2[3] = 1.0;
  *pfVar2 = (float)(dVar12 + dVar13) * 0.5;
  pfVar2[1] = (float)(dVar10 + dVar9) * 0.5;
  pfVar2[2] = (float)(dVar11 + dVar8) * 0.5;
  FUN_82efd1fc(pfVar2);
  return;
}

