// rea decompile_all
// name: FUN_822c28b0
// address: 0x822c28b0
// body: available
// range: 0x822c28b0-0x822c2b8b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822c28b0(undefined8 param_1,longlong param_2)

{
  uint uVar1;
  int iVar3;
  undefined8 uVar2;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  longlong lVar8;
  uint *puVar9;
  float *pfVar10;
  int *piVar11;
  longlong lVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  
  iVar3 = FUN_82efc8fc();
  pfVar10 = (float *)(iVar3 + 0x130);
  piVar11 = (int *)(iVar3 + 0x114);
  dVar15 = 100.0;
  lVar8 = 2;
  dVar14 = 0.0;
  do {
    puVar9 = (uint *)param_2;
    uVar1 = *puVar9;
    if (uVar1 != 0) {
      if (*(int *)(*(int *)(uVar1 + 0x6ee4) + 0x334) == 3) {
        uVar2 = func_0x82b9c7e8(uVar1,*(int *)(uVar1 + 0x6ee4) + 0x330);
        iVar3 = func_0x82b97330(uVar1,uVar2);
      }
      else {
        uVar2 = func_0x82b994e8();
        iVar3 = func_0x82b99578(uVar1,uVar2);
      }
      if (iVar3 == 0) {
        piVar11[-2] = 0;
      }
      else if ((*(short *)(iVar3 + 2) == 8) || (*(short *)(iVar3 + 2) == 9)) {
        piVar11[-2] = 1;
      }
      else {
        piVar11[-2] = 0;
      }
      iVar3 = *(int *)(*puVar9 + 0xeec);
      if (iVar3 == 0) {
        *piVar11 = -1;
      }
      else {
        iVar4 = -1;
        if (iVar3 != -4) {
          iVar6 = 0;
          iVar7 = 0;
          piVar5 = (int *)(iVar3 + 0x110);
          lVar12 = 0xb;
          iVar4 = -1;
          do {
            if (iVar6 < *piVar5) {
              iVar6 = *piVar5;
              iVar4 = iVar7;
            }
            iVar7 = iVar7 + 1;
            piVar5 = piVar5 + 1;
            lVar12 = lVar12 + -1;
          } while (lVar12 != 0);
        }
        *piVar11 = iVar4;
      }
      uVar1 = *puVar9;
      if ((ulonglong)uVar1 != 0xfffffffffffff110) {
        piVar11[2] = *(int *)(uVar1 + 0xf1c);
        dVar13 = dVar15;
        if (dVar14 < (double)*(float *)(uVar1 + 0xf10)) {
          dVar13 = (double)(float)((double)*(float *)(uVar1 + 0xf1c) /
                                  (double)*(float *)(uVar1 + 0xf10));
        }
        piVar11[4] = (int)(float)dVar13;
        dVar13 = dVar15;
        if (0 < *(int *)(uVar1 + 0xf24)) {
          dVar13 = (double)((float)(longlong)*(int *)(uVar1 + 0xf40) /
                           (float)(longlong)*(int *)(uVar1 + 0xf24));
        }
        pfVar10[-1] = (float)dVar13;
        dVar13 = dVar15;
        if (0 < *(int *)(uVar1 + 0xf28)) {
          dVar13 = (double)((float)(longlong)*(int *)(uVar1 + 0xf44) /
                           (float)(longlong)*(int *)(uVar1 + 0xf28));
        }
        *pfVar10 = (float)dVar13;
        dVar13 = dVar15;
        if (0 < *(int *)(uVar1 + 0xf2c)) {
          dVar13 = (double)((float)(longlong)*(int *)(uVar1 + 0xf48) /
                           (float)(longlong)*(int *)(uVar1 + 0xf2c));
        }
        pfVar10[1] = (float)dVar13;
        dVar13 = dVar15;
        if (0 < *(int *)(uVar1 + 0xf38)) {
          dVar13 = (double)((float)(longlong)*(int *)(uVar1 + 0xf54) /
                           (float)(longlong)*(int *)(uVar1 + 0xf38));
        }
        pfVar10[2] = (float)dVar13;
        dVar13 = dVar15;
        if (0 < *(int *)(uVar1 + 0xf3c)) {
          dVar13 = (double)((float)(longlong)*(int *)(uVar1 + 0xf58) /
                           (float)(longlong)*(int *)(uVar1 + 0xf3c));
        }
        pfVar10[3] = (float)dVar13;
      }
    }
    lVar8 = lVar8 + -1;
    piVar11 = piVar11 + 1;
    param_2 = param_2 + 4;
    pfVar10 = pfVar10 + 5;
  } while (lVar8 != 0);
  return;
}

