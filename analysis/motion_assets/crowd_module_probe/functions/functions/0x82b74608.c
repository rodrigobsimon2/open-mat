// rea decompile_all
// name: FUN_82b74608
// address: 0x82b74608
// body: available
// range: 0x82b74608-0x82b74997 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b74608(undefined8 param_1,ulonglong param_2,int param_3)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  int iVar7;
  undefined4 *puVar8;
  char *pcVar10;
  ulonglong uVar9;
  int iVar11;
  int iVar12;
  int iVar13;
  
  iVar3 = FUN_82efc908();
  uVar9 = param_2;
  if ((param_2 & 0xffffffff) == 0) {
    return;
  }
  do {
    pcVar10 = (char *)uVar9;
    uVar9 = uVar9 + 1;
  } while (*pcVar10 != '\0');
  piVar6 = (int *)param_2;
  iVar11 = ((int)uVar9 - (int)piVar6) + -1;
  if (iVar11 == 3) {
    if ((((*(char *)piVar6 == 'a') && (*(char *)((int)piVar6 + 1) == 'u')) &&
        (*(char *)((int)piVar6 + 2) == 'd')) && (iVar11 = 0, 0 < *(int *)(iVar3 + 0x1664))) {
      piVar5 = (int *)(iVar3 + 0x163c);
      do {
        piVar5 = piVar5 + 0xc;
        iVar11 = iVar11 + 1;
        *(bool *)(*piVar5 + 5) = param_3 == 0;
      } while (iVar11 < *(int *)(iVar3 + 0x1664));
    }
    if (*(char *)piVar6 != 'o') {
      return;
    }
    if (*(char *)((int)piVar6 + 1) != 's') {
      return;
    }
    if (*(char *)((int)piVar6 + 2) != 'p') {
      return;
    }
    iVar11 = 0;
    if (*(int *)(iVar3 + 0x31be8) < 1) {
      return;
    }
    piVar6 = (int *)(iVar3 + 0x31bac);
    do {
      piVar6 = piVar6 + 0x11;
      iVar11 = iVar11 + 1;
      *(bool *)(*piVar6 + 5) = param_3 == 0;
    } while (iVar11 < *(int *)(iVar3 + 0x31be8));
    return;
  }
  if (iVar11 < 4) {
    return;
  }
  iVar7 = *piVar6;
  if (iVar7 == 0x6f73705f) {
    iVar7 = 4;
  }
  else {
    if ((iVar7 != 0x725f6f73) && (iVar7 != 0x625f6f73)) {
      if ((iVar7 != 0x6c5f6175) && (iVar7 != 0x685f6175)) {
        return;
      }
      iVar7 = 6;
      bVar2 = false;
      goto LAB_82b74778;
    }
    iVar7 = 6;
  }
  bVar2 = true;
LAB_82b74778:
  iVar4 = -1;
  iVar12 = -1;
  iVar13 = -1;
  if (iVar7 + 3 <= iVar11) {
    iVar4 = ((int)*(char *)((int)piVar6 + iVar7 + 1) + *(char *)(iVar7 + (int)piVar6) * 10) * 10 +
            (int)*(char *)((int)piVar6 + iVar7 + 2) + -0x14d0;
  }
  if (iVar7 + 6 <= iVar11) {
    iVar12 = *(char *)((int)piVar6 + iVar7 + 4) * 10 + (int)*(char *)((int)piVar6 + iVar7 + 5) +
             -0x210;
  }
  if (iVar7 + 8 <= iVar11) {
    iVar13 = *(char *)((int)piVar6 + iVar7 + 7) + -0x30;
    if ((iVar7 + 9 <= iVar11) && (cVar1 = *(char *)((int)piVar6 + iVar7 + 8), cVar1 != '\0')) {
      iVar13 = iVar13 * 10 + (int)cVar1 + -0x30;
    }
    if ((iVar7 + 10 <= iVar11) && (cVar1 = *(char *)((int)piVar6 + iVar7 + 9), cVar1 != '\0')) {
      iVar13 = iVar13 * 10 + (int)cVar1 + -0x30;
    }
    if ((iVar7 + 0xb <= iVar11) && (cVar1 = *(char *)((int)piVar6 + iVar7 + 10), cVar1 != '\0')) {
      iVar13 = iVar13 * 10 + (int)cVar1 + -0x30;
    }
  }
  iVar11 = 0;
  if (bVar2) {
    if (0 < *(int *)(iVar3 + 0x31be8)) {
      puVar8 = (undefined4 *)(iVar3 + 0x31bf0);
      do {
        pcVar10 = (char *)*puVar8;
        if (((*pcVar10 == iVar4) && (pcVar10[2] == iVar12)) && (*(short *)(pcVar10 + 6) == iVar13))
        {
          pcVar10[5] = param_3 == 0;
        }
        iVar11 = iVar11 + 1;
        puVar8 = puVar8 + 0x11;
      } while (iVar11 < *(int *)(iVar3 + 0x31be8));
    }
  }
  else if (0 < *(int *)(iVar3 + 0x1664)) {
    puVar8 = (undefined4 *)(iVar3 + 0x166c);
    do {
      pcVar10 = (char *)*puVar8;
      if (((*pcVar10 == iVar4) && (pcVar10[2] == iVar12)) && (*(short *)(pcVar10 + 6) == iVar13)) {
        pcVar10[5] = param_3 == 0;
      }
      iVar11 = iVar11 + 1;
      puVar8 = puVar8 + 0xc;
    } while (iVar11 < *(int *)(iVar3 + 0x1664));
  }
  return;
}

