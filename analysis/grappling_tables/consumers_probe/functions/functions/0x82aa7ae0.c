// rea decompile_all
// name: FUN_82aa7ae0
// address: 0x82aa7ae0
// body: available
// range: 0x82aa7ae0-0x82aa7d87 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82aa7ae0(undefined8 param_1,undefined8 param_2,uint param_3,ulonglong param_4)

{
  int iVar1;
  bool bVar2;
  undefined4 *puVar3;
  int iVar4;
  longlong lVar5;
  int iVar6;
  int iVar8;
  ulonglong uVar7;
  ulonglong uVar9;
  longlong lVar10;
  ulonglong uVar11;
  int iVar12;
  int *piVar13;
  undefined4 uVar14;
  char *pcVar15;
  ulonglong uVar16;
  int iVar17;
  
  puVar3 = (undefined4 *)FUN_82efc8d8();
  lVar10 = 0;
  if (DAT_8357498c == 0) {
    lVar10 = 0;
  }
  else {
    iVar4 = *(int *)(DAT_8357498c + 4);
    uVar9 = 0xffffffffffffffff;
    uVar16 = 0;
    if (0 < iVar4) {
      iVar12 = 0;
      piVar13 = puVar3 + 0x842;
      uVar11 = param_4;
      iVar6 = DAT_8357498c;
      do {
        iVar1 = *(int *)(iVar6 + 8);
        iVar17 = (int)uVar16;
        if ((int)uVar9 == -1) {
          if (((iVar1 != 0) && (iVar4 != 0)) &&
             ((-1 < iVar17 &&
              (((iVar17 < iVar4 && (iVar1 + iVar12 != 0)) &&
               (uVar7 = uVar16, *(byte *)(iVar1 + iVar12 + 5) == param_3)))))) {
LAB_82aa7bd0:
            uVar9 = uVar7;
            if (((iVar1 != 0) && (iVar4 != 0)) &&
               ((-1 < iVar17 &&
                ((iVar17 < iVar4 &&
                 (pcVar15 = (char *)(*(int *)(iVar6 + 8) + iVar12), pcVar15 != (char *)0x0)))))) {
              bVar2 = false;
              uVar14 = 0;
              if ((*pcVar15 == 'M') && ((pcVar15[1] == '1' && (pcVar15[2] == '5')))) {
                uVar14 = 1;
              }
              uVar7 = uVar16;
              if (pcVar15[3] == '0') {
                bVar2 = false;
                if ((param_4 & 0xffffffff) == 0) {
                  iVar4 = FUN_82909370(param_2,uVar16,*puVar3);
                  iVar6 = DAT_8357498c;
                  if (iVar4 != 0) {
LAB_82aa7c70:
                    piVar13[-0x840] = iVar17;
                    *piVar13 = ((uint)LZCOUNT(uVar14) >> 5 ^ 1) + 1;
                    iVar6 = DAT_8357498c;
                    bVar2 = true;
                  }
                }
                else if (*(int *)uVar11 == 1) goto LAB_82aa7c70;
                uVar7 = uVar16 + 1;
              }
              if ((((*(int *)(iVar6 + 8) == 0) || (*(int *)(iVar6 + 4) == 0)) || ((int)uVar7 < 0))
                 || (*(int *)(iVar6 + 4) <= (int)uVar7)) {
                lVar5 = 0;
              }
              else {
                lVar5 = (uVar7 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(iVar6 + 8);
              }
              iVar4 = FUN_82906a20(pcVar15,lVar5);
              if (iVar4 == 0) {
                iVar6 = DAT_8357498c;
                if (bVar2) {
                  *piVar13 = 3;
                  goto LAB_82aa7d50;
                }
              }
              else {
                uVar16 = uVar16 + 1;
                iVar12 = iVar12 + 8;
                uVar11 = uVar11 + 4;
                if ((param_4 & 0xffffffff) == 0) {
                  iVar4 = FUN_82909370(param_2,uVar16,*puVar3);
                  if (iVar4 == 0) goto LAB_82aa7d50;
LAB_82aa7d1c:
                  if (bVar2) {
                    *piVar13 = 0;
                    goto LAB_82aa7d50;
                  }
                  piVar13[-0x840] = (int)uVar16;
                  *piVar13 = ((uint)LZCOUNT(uVar14) >> 5) + 1;
                }
                else {
                  if (*(int *)uVar11 == 1) goto LAB_82aa7d1c;
LAB_82aa7d50:
                  iVar6 = DAT_8357498c;
                  if (!bVar2) goto LAB_82aa7d64;
                }
                lVar10 = lVar10 + 1;
                piVar13 = piVar13 + 1;
                iVar6 = DAT_8357498c;
              }
            }
          }
        }
        else if (iVar1 != 0) {
          uVar7 = uVar9;
          if ((((iVar4 != 0) && (-1 < iVar17)) && (iVar17 < iVar4)) &&
             ((iVar8 = *(int *)(iVar6 + 8) + iVar12, iVar8 != 0 && (*(byte *)(iVar8 + 5) != param_3)
              ))) {
            return lVar10;
          }
          goto LAB_82aa7bd0;
        }
LAB_82aa7d64:
        iVar4 = *(int *)(iVar6 + 4);
        uVar16 = uVar16 + 1;
        iVar12 = iVar12 + 8;
        uVar11 = uVar11 + 4;
      } while ((int)uVar16 < iVar4);
    }
  }
  return lVar10;
}

