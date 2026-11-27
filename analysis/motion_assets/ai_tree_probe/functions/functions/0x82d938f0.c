// rea decompile_all
// name: FUN_82d938f0
// address: 0x82d938f0
// body: available
// range: 0x82d938f0-0x82d93e4b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 055b7e3a179519bdc1f0dd03f164d0b26e7ae5be75e721640722c1603f457c50
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ai_tree_probe/seeds.tsv (sha256 73699ca58ecaef098535245f5c3254dd9d287c1de09921511bbbdb74bed393ba: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d938f0(undefined8 param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  longlong lVar9;
  int iVar10;
  longlong lVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  
  iVar4 = FUN_82efc8fc();
  if (*(int *)(iVar4 + 4) == 0) {
    return;
  }
  uVar1 = *(undefined4 *)(DAT_83574a68 + 100);
  if ((*(int *)(iVar4 + 0x10) == 0) && (*(int *)(iVar4 + 0x14) == 0)) {
    lVar11 = 0;
    lVar9 = 0;
    dVar14 = 0.0;
    if (0 < *(int *)(iVar4 + 8)) {
      iVar10 = 0;
      dVar13 = 0.009999999776482582;
      dVar15 = dVar14;
      do {
        iVar6 = iVar10 + *(int *)(iVar4 + 4);
        if (*(int *)(iVar6 + 0x1c) != 0) {
          iVar5 = func_0x82d934c8(iVar6);
          if (iVar5 == 0) {
            *(undefined4 *)(iVar6 + 0x1c) = 0;
          }
          else if ((ulonglong)*(uint *)(iVar6 + 0x10) + (ulonglong)*(uint *)(iVar6 + 0xc) +
                   (ulonglong)*(uint *)(iVar6 + 8) + (ulonglong)*(uint *)(iVar6 + 4) == 0) {
            *(undefined4 *)(iVar6 + 0x1c) = 0;
          }
          else {
            iVar6 = func_0x82d9aa10(uVar1,(ulonglong)*(uint *)(iVar4 + 0x18) + lVar9,
                                    *(undefined4 *)(*(int *)(param_2 + 0x3284) + 4));
            if (iVar6 == 0xff) {
              *(undefined4 *)(iVar10 + *(int *)(iVar4 + 4) + 0x1c) = 0;
            }
          }
        }
        iVar6 = iVar10 + *(int *)(iVar4 + 4);
        if (*(int *)(iVar6 + 0x1c) != 0) {
          iVar5 = *(int *)(iVar6 + 0x10);
          iVar2 = *(int *)(iVar6 + 0xc);
          iVar3 = *(int *)(iVar6 + 8);
          iVar6 = *(int *)(iVar6 + 4);
          uVar7 = func_0x82d9aa10(uVar1,(ulonglong)*(uint *)(iVar4 + 0x18) + lVar9,
                                  *(undefined4 *)(*(int *)(param_2 + 0x3284) + 4));
          dVar12 = (double)((float)((double)uVar7 * dVar13) *
                           (float)(longlong)(iVar5 + iVar2 + iVar3 + iVar6));
          if (dVar14 < dVar12) {
            dVar15 = (double)(float)(dVar12 + dVar15);
          }
        }
        lVar9 = lVar9 + 1;
        iVar10 = iVar10 + 0x34;
      } while ((int)lVar9 < *(int *)(iVar4 + 8));
      if (1.0 <= dVar15) {
        *(undefined4 *)(iVar4 + 0xc) = 0xffffffff;
        uVar8 = func_0x827a89e8(0);
        uVar7 = (uint)dVar15;
        trapWord(6,(ulonglong)uVar7,0);
        dVar15 = (double)(uVar8 - (uVar8 / uVar7) * uVar7);
        if (*(int *)(iVar4 + 8) < 1) {
          return;
        }
        iVar10 = 0;
        do {
          iVar6 = iVar10 + *(int *)(iVar4 + 4);
          if (*(int *)(iVar6 + 0x1c) != 0) {
            iVar5 = *(int *)(iVar6 + 0x10);
            iVar2 = *(int *)(iVar6 + 0xc);
            iVar3 = *(int *)(iVar6 + 8);
            iVar6 = *(int *)(iVar6 + 4);
            uVar7 = func_0x82d9aa10(uVar1,(ulonglong)*(uint *)(iVar4 + 0x18) + lVar11,
                                    *(undefined4 *)(*(int *)(param_2 + 0x3284) + 4));
            dVar12 = (double)((float)((double)uVar7 * dVar13) *
                             (float)(longlong)(iVar5 + iVar2 + iVar3 + iVar6));
            if (dVar14 < dVar12) {
              dVar15 = (double)(float)(dVar15 - dVar12);
            }
            if (dVar15 <= dVar14) {
LAB_82d93e34:
              *(int *)(iVar4 + 0xc) = (int)lVar11;
              return;
            }
          }
          lVar11 = lVar11 + 1;
          iVar10 = iVar10 + 0x34;
          if (*(int *)(iVar4 + 8) <= (int)lVar11) {
            return;
          }
        } while( true );
      }
    }
  }
  else {
    lVar11 = 0;
    lVar9 = 0;
    dVar14 = 0.0;
    if (0 < *(int *)(iVar4 + 8)) {
      iVar10 = 0;
      dVar13 = 0.009999999776482582;
      dVar15 = dVar14;
      do {
        iVar6 = iVar10 + *(int *)(iVar4 + 4);
        if (*(int *)(iVar6 + 0x1c) != 0) {
          if ((ulonglong)*(uint *)(iVar6 + 0x10) + (ulonglong)*(uint *)(iVar6 + 0xc) +
              (ulonglong)*(uint *)(iVar6 + 8) + (ulonglong)*(uint *)(iVar6 + 4) != 0) {
            if (*(int *)(iVar6 + 0x20) == 0) {
              if ((*(short *)(iVar6 + 0x2c) < 1) && (*(short *)(iVar6 + 0x2e) < 1)) {
LAB_82d93c40:
                iVar6 = func_0x82d9aa10(uVar1,(ulonglong)*(uint *)(iVar4 + 0x18) + lVar9,
                                        *(undefined4 *)(*(int *)(param_2 + 0x3284) + 4));
                if (iVar6 != 0xff) goto LAB_82d93c6c;
              }
            }
            else if ((0 < *(short *)(iVar6 + 0x2c)) || (0 < *(short *)(iVar6 + 0x2e)))
            goto LAB_82d93c40;
          }
          *(undefined4 *)(iVar10 + *(int *)(iVar4 + 4) + 0x1c) = 0;
        }
LAB_82d93c6c:
        iVar6 = iVar10 + *(int *)(iVar4 + 4);
        if (*(int *)(iVar6 + 0x1c) != 0) {
          iVar5 = *(int *)(iVar6 + 0x10);
          iVar2 = *(int *)(iVar6 + 0xc);
          iVar3 = *(int *)(iVar6 + 8);
          iVar6 = *(int *)(iVar6 + 4);
          uVar7 = func_0x82d9aa10(uVar1,(ulonglong)*(uint *)(iVar4 + 0x18) + lVar9,
                                  *(undefined4 *)(*(int *)(param_2 + 0x3284) + 4));
          dVar12 = (double)((float)((double)uVar7 * dVar13) *
                           (float)(longlong)(iVar5 + iVar2 + iVar3 + iVar6));
          if (dVar14 < dVar12) {
            dVar15 = (double)(float)(dVar12 + dVar15);
          }
        }
        lVar9 = lVar9 + 1;
        iVar10 = iVar10 + 0x34;
      } while ((int)lVar9 < *(int *)(iVar4 + 8));
      if (1.0 <= dVar15) {
        *(undefined4 *)(iVar4 + 0xc) = 0xffffffff;
        uVar8 = func_0x827a89e8(0);
        uVar7 = (uint)dVar15;
        trapWord(6,(ulonglong)uVar7,0);
        dVar15 = (double)(uVar8 - (uVar8 / uVar7) * uVar7);
        if (*(int *)(iVar4 + 8) < 1) {
          return;
        }
        iVar10 = 0;
        do {
          iVar6 = iVar10 + *(int *)(iVar4 + 4);
          if (*(int *)(iVar6 + 0x1c) != 0) {
            iVar5 = *(int *)(iVar6 + 0x10);
            iVar2 = *(int *)(iVar6 + 0xc);
            iVar3 = *(int *)(iVar6 + 8);
            iVar6 = *(int *)(iVar6 + 4);
            uVar7 = func_0x82d9aa10(uVar1,(ulonglong)*(uint *)(iVar4 + 0x18) + lVar11,
                                    *(undefined4 *)(*(int *)(param_2 + 0x3284) + 4));
            dVar12 = (double)((float)((double)uVar7 * dVar13) *
                             (float)(longlong)(iVar5 + iVar2 + iVar3 + iVar6));
            if (dVar14 < dVar12) {
              dVar15 = (double)(float)(dVar15 - dVar12);
            }
            if (dVar15 <= dVar14) goto LAB_82d93e34;
          }
          lVar11 = lVar11 + 1;
          iVar10 = iVar10 + 0x34;
          if (*(int *)(iVar4 + 8) <= (int)lVar11) {
            return;
          }
        } while( true );
      }
    }
  }
  *(undefined4 *)(iVar4 + 0xc) = 0xffffffff;
  return;
}

