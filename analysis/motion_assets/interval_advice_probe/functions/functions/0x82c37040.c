// rea decompile_all
// name: FUN_82c37040
// address: 0x82c37040
// body: available
// range: 0x82c37040-0x82c3704f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c37040(void)

{
  uint *puVar1;
  undefined4 uVar2;
  int *piVar4;
  int iVar5;
  uint uVar6;
  ulonglong uVar3;
  uint uVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  longlong lVar11;
  ulonglong uVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  uint *puVar15;
  int *piVar16;
  double dVar17;
  double dVar18;
  
  piVar4 = (int *)FUN_82efc8e4();
  iVar5 = FUN_82c36ff0();
  puVar1 = *(uint **)(iVar5 + 4);
  uVar12 = 0;
  if (puVar1 != (uint *)0x0) {
    uVar12 = (ulonglong)*puVar1;
  }
  uVar6 = func_0x82ee8980(DAT_83574a00);
  piVar16 = piVar4 + 2;
  dVar18 = 100.0;
  lVar11 = 2;
  do {
    if (0 < (int)uVar12) {
      puVar15 = puVar1 + 0x11;
      uVar13 = uVar12;
      uVar14 = uVar12;
      do {
        switch((uVar6 & 0xff) - 3) {
        case 0:
          uVar9 = *puVar15;
          uVar7 = uVar9 & 8;
          break;
        default:
          goto switchD_82c370e0_caseD_1;
        case 3:
          uVar9 = *puVar15;
          uVar7 = uVar9 & 0x10;
          break;
        case 4:
          uVar9 = *puVar15;
          uVar7 = uVar9 & 0x20;
          break;
        case 5:
          uVar9 = *puVar15;
          uVar7 = uVar9 & 0x40;
          break;
        case 6:
          uVar9 = *puVar15;
          uVar7 = uVar9 & 0x80;
          break;
        case 7:
          uVar9 = *puVar15;
          uVar7 = uVar9 & 0x100;
          break;
        case 8:
          uVar9 = *puVar15;
          uVar7 = uVar9 & 0x200;
          break;
        case 9:
          uVar9 = *puVar15;
          uVar7 = uVar9 & 0x1000;
          break;
        case 10:
          uVar9 = *puVar15;
          uVar7 = uVar9 & 0x2000;
          break;
        case 0xd:
        case 0x1b:
          uVar9 = *puVar15;
          uVar7 = uVar9 & 0x400;
          break;
        case 0xe:
          uVar9 = *puVar15;
          uVar7 = uVar9 & 0x800;
          break;
        case 0x17:
          uVar9 = *puVar15;
          uVar7 = uVar9 & 0x4000;
        }
        if ((uVar7 != 0) && (-1 < (int)puVar15[-8])) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            uVar9 = uVar9 & 2;
          }
          else {
            uVar9 = uVar9 & 1;
          }
          if (uVar9 != 0) {
            iVar5 = *piVar16;
            if (puVar15[-1] == piVar4[0x12]) {
              iVar8 = 0;
              if (0 < iVar5) {
                iVar5 = piVar16[6];
                iVar10 = 0;
                do {
                  if (*(uint *)(*(int *)(iVar5 + iVar10) + 0x20) != piVar4[0x12]) {
                    uVar2 = *(undefined4 *)(iVar8 * 4 + iVar5);
                    *(uint **)(iVar8 * 4 + iVar5) = puVar15 + -9;
                    if (*piVar16 < 100) {
                      *(undefined4 *)(*piVar16 * 4 + piVar16[6]) = uVar2;
                      goto LAB_82c37318;
                    }
                    break;
                  }
                  iVar8 = iVar8 + 1;
                  iVar10 = iVar10 + 4;
                } while (iVar8 < *piVar16);
              }
            }
            else if (iVar5 < 100) {
              dVar17 = (double)(float)((double)(float)((double)(longlong)(100 - iVar5) /
                                                      (double)(longlong)(int)uVar14) * dVar18);
              uVar3 = func_0x827a87d0();
              if ((double)(uVar3 + ((uVar3 & 0xffffffff) / 100) * -100 & 0xffffffff) <= dVar17) {
                *(uint **)(*piVar16 * 4 + piVar16[6]) = puVar15 + -9;
LAB_82c37318:
                *piVar16 = *piVar16 + 1;
              }
            }
          }
        }
switchD_82c370e0_caseD_1:
        uVar13 = uVar13 - 1;
        puVar15 = puVar15 + 0x10;
        uVar14 = uVar14 - 1;
      } while (uVar13 != 0);
    }
    lVar11 = lVar11 + -1;
    piVar16 = piVar16 + 1;
    if (lVar11 == 0) {
      (**(code **)(*piVar4 + 4))(piVar4);
      return;
    }
  } while( true );
}

