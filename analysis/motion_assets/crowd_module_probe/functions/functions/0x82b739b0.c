// rea decompile_all
// name: FUN_82b739b0
// address: 0x82b739b0
// body: available
// range: 0x82b739b0-0x82b73e3b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b739b0(void)

{
  int iVar1;
  int iVar2;
  char *pcVar3;
  undefined8 *puVar4;
  char *pcVar5;
  char *pcVar6;
  int iVar7;
  float *pfVar8;
  int *piVar9;
  undefined8 uVar10;
  char cVar12;
  undefined8 uVar11;
  char cVar13;
  char cVar16;
  ulonglong uVar14;
  longlong lVar15;
  int *piVar17;
  int iVar18;
  longlong lVar19;
  int *piVar20;
  double dVar21;
  double dVar22;
  double dVar23;
  float local_b0;
  float fStack_ac;
  float local_a8;
  undefined1 auStack_a0 [160];
  
  iVar1 = FUN_82efc8e0();
  iVar18 = iVar1 + 0x36c80;
  iVar2 = func_0x82a78608(iVar18);
  iVar2 = *(int *)(iVar2 + 8);
  iVar7 = 0;
  lVar19 = 0;
  if (0 < iVar2) {
    do {
      pcVar3 = (char *)func_0x82c48ea0(iVar18,lVar19);
      if (((*pcVar3 == 'o') && (pcVar3[1] == 's')) && (pcVar3[2] == 'p')) {
        cVar16 = pcVar3[4];
        cVar13 = pcVar3[5];
        cVar12 = pcVar3[6];
      }
      else {
        cVar16 = pcVar3[6];
        cVar13 = pcVar3[7];
        cVar12 = pcVar3[8];
      }
      uVar14 = ((longlong)cVar16 + ((longlong)cVar16 & 0x3fffffffU) * 4 & 0x7fffffff) * 2 +
               (longlong)cVar13;
      lVar15 = (uVar14 + (uVar14 & 0x3fffffff) * 4 & 0x7fffffff) * 2 + (longlong)cVar12 + -0x14d0;
      if (((-1 < lVar15) && ((int)lVar15 < 0x14)) && (iVar7 < 0x78)) {
        iVar7 = *(int *)(pcVar3 + 0x14) + iVar7;
      }
      lVar19 = lVar19 + 1;
    } while ((int)lVar19 < iVar2);
  }
  *(int *)(iVar1 + 0x31be8) = iVar7;
  if (0x78 < iVar7) {
    *(int *)(iVar1 + 0x31be8) = 0x78;
  }
  puVar4 = (undefined8 *)func_0x82c42300(auStack_a0,0xffffffff83541fe0,0);
  lVar15 = 0;
  uVar11 = *puVar4;
  uVar10 = puVar4[1];
  pcVar3 = (char *)func_0x82c48ea0(iVar18,0);
  lVar19 = 1;
  pcVar5 = (char *)func_0x82c48ea0(iVar18,1);
  local_a8 = (float)((ulonglong)uVar10 >> 0x20);
  dVar23 = (double)local_a8;
  fStack_ac = (float)uVar11;
  dVar22 = (double)fStack_ac;
  local_b0 = (float)((ulonglong)uVar11 >> 0x20);
  dVar21 = (double)local_b0;
  piVar17 = (int *)(iVar1 + 0x42a1c);
  piVar20 = (int *)(iVar1 + 0x33c0c);
  do {
    iVar2 = (int)lVar15;
    if (pcVar5 == (char *)0x0) {
      if (*(int *)(pcVar3 + 0x14) + *(int *)(pcVar3 + 0x10) <= iVar2) {
        return;
      }
    }
    else if (*(int *)(pcVar5 + 0x10) <= iVar2) {
      lVar19 = lVar19 + 1;
      pcVar6 = (char *)func_0x82c48ea0(iVar18,lVar19);
      pcVar3 = pcVar5;
      pcVar5 = pcVar6;
    }
    cVar16 = *pcVar3;
    if (((cVar16 == 'o') && (pcVar3[1] == 's')) && (pcVar3[2] == 'p')) {
      iVar7 = 4;
LAB_82b73ba8:
      iVar1 = iVar7;
      piVar20[-0xd] = -1;
    }
    else {
      iVar1 = 6;
      if (cVar16 == 'r') {
        piVar20[-0xd] = 0;
      }
      else {
        iVar7 = 6;
        if (cVar16 != 'b') goto LAB_82b73ba8;
        piVar20[-0xd] = 1;
      }
    }
    cVar12 = pcVar3[iVar1];
    pcVar6 = pcVar3 + iVar1;
    cVar16 = pcVar6[1];
    cVar13 = pcVar6[2];
    piVar20[-0xe] = 0;
    piVar20[-0xf] = ((int)cVar16 + cVar12 * 10) * 10 + (int)cVar13 + -0x14d0;
    piVar20[-0xc] = pcVar6[4] * 10 + (int)pcVar6[5] + -0x210;
    iVar7 = func_0x82c49080(iVar18,lVar15);
    if (iVar7 == 0) {
      *piVar20 = -1;
    }
    else {
      iVar7 = iVar7 + iVar1;
      iVar1 = *(char *)(iVar7 + 7) + -0x30;
      *piVar20 = iVar1;
      if (*(char *)(iVar7 + 8) != '\0') {
        iVar1 = iVar1 * 10;
        *piVar20 = iVar1;
        iVar1 = *(char *)(iVar7 + 8) + iVar1 + -0x30;
        *piVar20 = iVar1;
        if (*(char *)(iVar7 + 9) != '\0') {
          iVar1 = iVar1 * 10;
          *piVar20 = iVar1;
          iVar1 = *(char *)(iVar7 + 9) + iVar1 + -0x30;
          *piVar20 = iVar1;
          if (*(char *)(iVar7 + 10) != '\0') {
            iVar1 = iVar1 * 10;
            *piVar20 = iVar1;
            *piVar20 = *(char *)(iVar7 + 10) + iVar1 + -0x30;
          }
        }
      }
    }
    pfVar8 = (float *)func_0x82c48f38(iVar18,lVar15);
    piVar20[-0xb] = (int)(float)((double)*pfVar8 + dVar21);
    piVar20[-10] = (int)(float)((double)pfVar8[1] + dVar22);
    piVar20[-9] = (int)(float)((double)pfVar8[2] + dVar23);
    piVar9 = (int *)func_0x82c48fe8(iVar18,lVar15);
    piVar20[-7] = *piVar9;
    iVar7 = 0;
    piVar20[-6] = piVar9[1];
    iVar1 = piVar9[2];
    *(undefined1 *)(piVar20 + -3) = 0xff;
    piVar20[-5] = iVar1;
    *(undefined1 *)((int)piVar20 + -0xb) = 0xff;
    *(undefined1 *)((int)piVar20 + -10) = 0xff;
    *(undefined1 *)((int)piVar20 + -9) = 0xff;
    piVar20[1] = iVar2;
    iVar1 = *(int *)(pcVar3 + 0x40);
    if (0 < iVar1) {
      do {
        piVar9 = (int *)func_0x82c48ee0(iVar18,lVar19 + -1,iVar7);
        if (((piVar9 != (int *)0x0) && (*(int *)(pcVar3 + 0x10) + *piVar9 <= iVar2)) &&
           (iVar2 < piVar9[1] + *(int *)(pcVar3 + 0x10) + *piVar9)) {
          piVar20[-2] = *(int *)(iVar7 * 4 + *(int *)(pcVar3 + 0x44));
          break;
        }
        iVar7 = iVar7 + 1;
      } while (iVar7 < iVar1);
    }
    piVar17[1] = iVar2;
    lVar15 = lVar15 + 1;
    piVar17[2] = piVar20[-2];
    piVar17[3] = piVar20[-0xb];
    piVar17[4] = piVar20[-10];
    piVar17[5] = piVar20[-9];
    piVar17[6] = piVar20[-7];
    piVar17[7] = piVar20[-6];
    piVar9 = piVar20 + -5;
    piVar20 = piVar20 + 0x14;
    piVar17 = piVar17 + 8;
    *piVar17 = *piVar9;
    if (0x78 < (int)lVar15) {
      return;
    }
  } while( true );
}

