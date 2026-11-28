// rea decompile_all
// name: FUN_82c37050
// address: 0x82c37050
// body: available
// range: 0x82c37050-0x82c370e3 inclusive
// range: 0x82c37154-0x82c37363 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c37050(int *param_1)

{
  uint *puVar1;
  undefined4 uVar2;
  int iVar4;
  uint uVar5;
  ulonglong uVar3;
  uint uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  longlong lVar10;
  ulonglong uVar11;
  ulonglong uVar12;
  ulonglong uVar13;
  uint *puVar14;
  int *piVar15;
  double dVar16;
  double dVar17;
  
  iVar4 = FUN_82c36ff0();
  puVar1 = *(uint **)(iVar4 + 4);
  uVar11 = 0;
  if (puVar1 != (uint *)0x0) {
    uVar11 = (ulonglong)*puVar1;
  }
  uVar5 = func_0x82ee8980(DAT_83574a00);
  piVar15 = param_1 + 2;
  dVar17 = 100.0;
  lVar10 = 2;
  do {
    if (0 < (int)uVar11) {
      puVar14 = puVar1 + 0x11;
      uVar12 = uVar11;
      uVar13 = uVar11;
      do {
        switch((uVar5 & 0xff) - 3) {
        case 0:
          uVar8 = *puVar14;
          uVar6 = uVar8 & 8;
          break;
        default:
          goto switchD_82c370e0_caseD_1;
        case 3:
          uVar8 = *puVar14;
          uVar6 = uVar8 & 0x10;
          break;
        case 4:
          uVar8 = *puVar14;
          uVar6 = uVar8 & 0x20;
          break;
        case 5:
          uVar8 = *puVar14;
          uVar6 = uVar8 & 0x40;
          break;
        case 6:
          uVar8 = *puVar14;
          uVar6 = uVar8 & 0x80;
          break;
        case 7:
          uVar8 = *puVar14;
          uVar6 = uVar8 & 0x100;
          break;
        case 8:
          uVar8 = *puVar14;
          uVar6 = uVar8 & 0x200;
          break;
        case 9:
          uVar8 = *puVar14;
          uVar6 = uVar8 & 0x1000;
          break;
        case 10:
          uVar8 = *puVar14;
          uVar6 = uVar8 & 0x2000;
          break;
        case 0xd:
        case 0x1b:
          uVar8 = *puVar14;
          uVar6 = uVar8 & 0x400;
          break;
        case 0xe:
          uVar8 = *puVar14;
          uVar6 = uVar8 & 0x800;
          break;
        case 0x17:
          uVar8 = *puVar14;
          uVar6 = uVar8 & 0x4000;
        }
        if ((uVar6 != 0) && (-1 < (int)puVar14[-8])) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            uVar8 = uVar8 & 2;
          }
          else {
            uVar8 = uVar8 & 1;
          }
          if (uVar8 != 0) {
            iVar4 = *piVar15;
            if (puVar14[-1] == param_1[0x12]) {
              iVar7 = 0;
              if (0 < iVar4) {
                iVar4 = piVar15[6];
                iVar9 = 0;
                do {
                  if (*(uint *)(*(int *)(iVar4 + iVar9) + 0x20) != param_1[0x12]) {
                    uVar2 = *(undefined4 *)(iVar7 * 4 + iVar4);
                    *(uint **)(iVar7 * 4 + iVar4) = puVar14 + -9;
                    if (*piVar15 < 100) {
                      *(undefined4 *)(*piVar15 * 4 + piVar15[6]) = uVar2;
                      goto LAB_82c37318;
                    }
                    break;
                  }
                  iVar7 = iVar7 + 1;
                  iVar9 = iVar9 + 4;
                } while (iVar7 < *piVar15);
              }
            }
            else if (iVar4 < 100) {
              dVar16 = (double)(float)((double)(float)((double)(longlong)(100 - iVar4) /
                                                      (double)(longlong)(int)uVar13) * dVar17);
              uVar3 = func_0x827a87d0();
              if ((double)(uVar3 + ((uVar3 & 0xffffffff) / 100) * -100 & 0xffffffff) <= dVar16) {
                *(uint **)(*piVar15 * 4 + piVar15[6]) = puVar14 + -9;
LAB_82c37318:
                *piVar15 = *piVar15 + 1;
              }
            }
          }
        }
switchD_82c370e0_caseD_1:
        uVar12 = uVar12 - 1;
        puVar14 = puVar14 + 0x10;
        uVar13 = uVar13 - 1;
      } while (uVar12 != 0);
    }
    lVar10 = lVar10 + -1;
    piVar15 = piVar15 + 1;
    if (lVar10 == 0) {
      (**(code **)(*param_1 + 4))(param_1);
      return;
    }
  } while( true );
}

