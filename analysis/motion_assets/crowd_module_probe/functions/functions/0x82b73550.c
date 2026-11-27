// rea decompile_all
// name: FUN_82b73550
// address: 0x82b73550
// body: available
// range: 0x82b73550-0x82b739ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b73550(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined8 *puVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  float *pfVar9;
  int *piVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  ulonglong uVar13;
  longlong lVar14;
  int iVar15;
  longlong lVar16;
  int *piVar17;
  int iVar18;
  longlong lVar19;
  int *piVar20;
  double dVar21;
  double dVar22;
  double dVar23;
  float local_c0;
  float fStack_bc;
  float local_b8;
  undefined1 auStack_b0 [176];
  
  iVar1 = FUN_82efc8d8();
  iVar15 = iVar1 + 0x36a70;
  iVar2 = func_0x82a78608(iVar15);
  iVar2 = *(int *)(iVar2 + 8);
  iVar18 = 0;
  lVar19 = 0;
  if (0 < iVar2) {
    do {
      iVar3 = func_0x82c48ea0(iVar15,lVar19);
      iVar4 = func_0x827a0308(iVar3,0xffffffff82134fec,3);
      if ((((iVar4 != 0) &&
           (uVar13 = ((longlong)*(char *)(iVar3 + 6) +
                      ((longlong)*(char *)(iVar3 + 6) & 0x3fffffffU) * 4 & 0x7fffffff) * 2 +
                     (longlong)*(char *)(iVar3 + 7),
           lVar14 = (uVar13 + (uVar13 & 0x3fffffff) * 4 & 0x7fffffff) * 2 +
                    (longlong)*(char *)(iVar3 + 8) + -0x14d0, -1 < lVar14)) && ((int)lVar14 < 0x14))
         && (iVar18 < 0x5dc)) {
        iVar18 = *(int *)(iVar3 + 0x14) + iVar18;
      }
      lVar19 = lVar19 + 1;
    } while ((int)lVar19 < iVar2);
  }
  *(int *)(iVar1 + 0x1664) = iVar18;
  if (0x5dc < iVar18) {
    *(undefined4 *)(iVar1 + 0x1664) = 0x5dc;
  }
  puVar5 = (undefined8 *)func_0x82c42300(auStack_b0,0xffffffff83541fe0,0);
  lVar16 = 0;
  uVar12 = *puVar5;
  lVar14 = 0;
  uVar11 = puVar5[1];
  pcVar6 = (char *)func_0x82c48ea0(iVar15,0);
  lVar19 = 1;
  pcVar7 = (char *)func_0x82c48ea0(iVar15,1);
  piVar20 = (int *)(iVar1 + 0x12fec);
  local_b8 = (float)((ulonglong)uVar11 >> 0x20);
  dVar23 = (double)local_b8;
  fStack_bc = (float)uVar12;
  dVar22 = (double)fStack_bc;
  piVar17 = (int *)(iVar1 + 0x36e9c);
  local_c0 = (float)((ulonglong)uVar12 >> 0x20);
  dVar21 = (double)local_c0;
  do {
    iVar2 = (int)lVar16;
    if (pcVar7 == (char *)0x0) {
      if (*(int *)(pcVar6 + 0x14) + *(int *)(pcVar6 + 0x10) <= iVar2) {
        return;
      }
    }
    else if (*(int *)(pcVar7 + 0x10) <= iVar2) {
      lVar19 = lVar19 + 1;
      pcVar8 = (char *)func_0x82c48ea0(iVar15,lVar19);
      pcVar6 = pcVar7;
      pcVar7 = pcVar8;
    }
    iVar1 = func_0x827a0308(pcVar6,0xffffffff82134fec,3);
    if (iVar1 != 0) {
      piVar20[-0xf] = (pcVar6[6] * 10 + (int)pcVar6[7]) * 10 + (int)pcVar6[8] + -0x14d0;
      if ((*pcVar6 == 'h') || (*pcVar6 != 'l')) {
        piVar20[-0xe] = 0;
      }
      else {
        piVar20[-0xe] = 1;
      }
      piVar20[-0xc] = pcVar6[10] * 10 + (int)pcVar6[0xb] + -0x210;
      iVar1 = func_0x82c49080(iVar15,lVar14);
      if (iVar1 == 0) {
        *piVar20 = -1;
      }
      else {
        iVar18 = *(char *)(iVar1 + 0xd) + -0x30;
        *piVar20 = iVar18;
        if (*(char *)(iVar1 + 0xe) != '\0') {
          iVar18 = iVar18 * 10;
          *piVar20 = iVar18;
          iVar18 = *(char *)(iVar1 + 0xe) + iVar18 + -0x30;
          *piVar20 = iVar18;
          if (*(char *)(iVar1 + 0xf) != '\0') {
            iVar18 = iVar18 * 10;
            *piVar20 = iVar18;
            iVar18 = *(char *)(iVar1 + 0xf) + iVar18 + -0x30;
            *piVar20 = iVar18;
            if (*(char *)(iVar1 + 0x10) != '\0') {
              iVar18 = iVar18 * 10;
              *piVar20 = iVar18;
              *piVar20 = *(char *)(iVar1 + 0x10) + iVar18 + -0x30;
            }
          }
        }
      }
      piVar20[-0xd] = -1;
      pfVar9 = (float *)func_0x82c48f38(iVar15,lVar16);
      piVar20[-0xb] = (int)(float)((double)*pfVar9 + dVar21);
      piVar20[-10] = (int)(float)((double)pfVar9[1] + dVar22);
      piVar20[-9] = (int)(float)((double)pfVar9[2] + dVar23);
      piVar10 = (int *)func_0x82c48fe8(iVar15,lVar16);
      piVar20[-7] = *piVar10;
      iVar18 = 0;
      piVar20[-6] = piVar10[1];
      iVar1 = piVar10[2];
      *(undefined1 *)(piVar20 + -3) = 0xff;
      piVar20[-5] = iVar1;
      *(undefined1 *)((int)piVar20 + -0xb) = 0xff;
      *(undefined1 *)((int)piVar20 + -10) = 0xff;
      *(undefined1 *)((int)piVar20 + -9) = 0xff;
      piVar20[1] = iVar2;
      iVar1 = *(int *)(pcVar6 + 0x40);
      if (0 < iVar1) {
        do {
          piVar10 = (int *)func_0x82c48ee0(iVar15,lVar19 + -1,iVar18);
          if (((piVar10 != (int *)0x0) && (*(int *)(pcVar6 + 0x10) + *piVar10 <= iVar2)) &&
             (iVar2 < piVar10[1] + *(int *)(pcVar6 + 0x10) + *piVar10)) {
            piVar20[-2] = *(int *)(iVar18 * 4 + *(int *)(pcVar6 + 0x44));
            break;
          }
          iVar18 = iVar18 + 1;
        } while (iVar18 < iVar1);
      }
      piVar17[1] = iVar2;
      lVar14 = lVar14 + 1;
      piVar17[2] = piVar20[-2];
      piVar17[3] = piVar20[-0xb];
      piVar17[4] = piVar20[-10];
      piVar17[5] = piVar20[-9];
      piVar17[6] = piVar20[-7];
      piVar17[7] = piVar20[-6];
      piVar10 = piVar20 + -5;
      piVar20 = piVar20 + 0x14;
      piVar17 = piVar17 + 8;
      *piVar17 = *piVar10;
      if (0x5dc < (int)lVar14) {
        return;
      }
    }
    lVar16 = lVar16 + 1;
  } while( true );
}

