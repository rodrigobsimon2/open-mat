// rea decompile_all
// name: FUN_82ca74d8
// address: 0x82ca74d8
// body: available
// range: 0x82ca74d8-0x82ca7943 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1101c03accdbea279499e8c938af76fe620799d631fd288bf2eb1beef717f63f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82ca7940 to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_commit_probe/seeds.tsv (sha256 eb9e12837f08baa51f333471d76252894714e3832a7f2e64be84881f17d36a8d: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ca74d8(void)

{
  float fVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  longlong lVar7;
  undefined4 *puVar8;
  longlong lVar9;
  int iVar10;
  double dVar11;
  double dVar12;
  undefined4 uStack_74;
  int local_70 [28];
  
  iVar2 = FUN_82efc8fc();
  iVar10 = *(int *)(iVar2 + 0xeec);
  *(undefined4 *)(iVar2 + 0x2ed8) = 0;
  *(undefined4 *)(iVar2 + 0x394c) = 0;
  *(undefined4 *)(iVar2 + 0x3950) = 0;
  *(undefined4 *)(iVar2 + 0x3954) = 0;
  *(undefined4 *)(iVar2 + 0x3958) = 3;
  if (iVar10 != 0) {
    *(undefined4 *)(iVar10 + 0x204) = 0;
    *(undefined4 *)(iVar10 + 0x208) = 0xffffffff;
    *(undefined4 *)(iVar10 + 0x20c) = 0xffffffff;
    *(undefined4 *)(iVar10 + 0x210) = 0xffffffff;
    *(undefined4 *)(iVar10 + 0x214) = 0xffffffff;
    *(undefined4 *)(iVar10 + 0x218) = 0xffffffff;
    *(undefined4 *)(iVar10 + 0x21c) = 0xffffffff;
  }
  if ((*(int *)(iVar2 + 0x2dd0) != 0) && (*(int *)(iVar2 + 0x5530) == 0)) {
    dVar12 = 0.0;
    if ((0.0 < *(float *)(iVar2 + 0x6db4)) &&
       (fVar1 = DAT_833c80f0 * DAT_8333a044 + *(float *)(iVar2 + 0x6db4),
       *(float *)(iVar2 + 0x6db4) = fVar1, 10.0 <= fVar1)) {
      *(undefined4 *)(iVar2 + 0x6db4) = 0;
    }
    func_0x82ba8470(iVar2);
    if (*(int *)(iVar2 + 0x6c60) == -1) {
      iVar10 = *(int *)(iVar2 + 0x664);
      local_70[0] = iVar2;
      lVar9 = 1;
      piVar5 = local_70;
      piVar3 = (int *)(DAT_83574a08 + 0x180);
      iVar4 = 2;
      do {
        iVar6 = iVar4 + -2;
        if ((((iVar6 != iVar10) && (-1 < iVar6)) && (iVar6 < 10)) &&
           ((iVar6 = piVar3[-1], iVar6 != 0 && (*(int *)(iVar6 + 0x6c60) == iVar10)))) {
          piVar5[1] = iVar6;
          lVar9 = lVar9 + 1;
          piVar5 = piVar5 + 1;
        }
        iVar6 = iVar4 + -1;
        if (((iVar6 != iVar10) && (-1 < iVar6)) &&
           ((iVar6 < 10 && ((iVar6 = *piVar3, iVar6 != 0 && (*(int *)(iVar6 + 0x6c60) == iVar10)))))
           ) {
          piVar5[1] = iVar6;
          lVar9 = lVar9 + 1;
          piVar5 = piVar5 + 1;
        }
        if ((((iVar4 != iVar10) && (-1 < iVar4)) && (iVar4 < 10)) &&
           ((iVar6 = piVar3[1], iVar6 != 0 && (*(int *)(iVar6 + 0x6c60) == iVar10)))) {
          piVar5[1] = iVar6;
          lVar9 = lVar9 + 1;
          piVar5 = piVar5 + 1;
        }
        iVar6 = iVar4 + 1;
        if (((iVar6 != iVar10) && (-1 < iVar6)) &&
           ((iVar6 < 10 && ((iVar6 = piVar3[2], iVar6 != 0 && (*(int *)(iVar6 + 0x6c60) == iVar10)))
            ))) {
          piVar5[1] = iVar6;
          lVar9 = lVar9 + 1;
          piVar5 = piVar5 + 1;
        }
        iVar6 = iVar4 + 2;
        if ((((iVar6 != iVar10) && (-1 < iVar6)) && (iVar6 < 10)) &&
           ((iVar6 = piVar3[3], iVar6 != 0 && (*(int *)(iVar6 + 0x6c60) == iVar10)))) {
          piVar5 = piVar5 + 1;
          *piVar5 = iVar6;
          lVar9 = lVar9 + 1;
        }
        piVar3 = piVar3 + 5;
        iVar6 = iVar4 + 3;
        iVar4 = iVar4 + 5;
      } while (iVar6 < 10);
      iVar10 = (int)lVar9;
      if (0 < iVar10) {
        puVar8 = &uStack_74;
        lVar7 = lVar9;
        do {
          puVar8 = puVar8 + 1;
          func_0x82c9bcf0(*puVar8);
          lVar7 = lVar7 + -1;
        } while (lVar7 != 0);
        if (0 < iVar10) {
          puVar8 = &uStack_74;
          lVar7 = lVar9;
          do {
            puVar8 = puVar8 + 1;
            func_0x82b96958(*puVar8);
            lVar7 = lVar7 + -1;
          } while (lVar7 != 0);
          if (0 < iVar10) {
            puVar8 = &uStack_74;
            lVar7 = lVar9;
            do {
              puVar8 = puVar8 + 1;
              func_0x82b984b0(*puVar8);
              lVar7 = lVar7 + -1;
            } while (lVar7 != 0);
            if (0 < iVar10) {
              puVar8 = &uStack_74;
              lVar7 = lVar9;
              do {
                puVar8 = puVar8 + 1;
                func_0x82ba0af8(*puVar8);
                lVar7 = lVar7 + -1;
              } while (lVar7 != 0);
              if (0 < iVar10) {
                puVar8 = &uStack_74;
                lVar7 = lVar9;
                do {
                  puVar8 = puVar8 + 1;
                  func_0x82ba0b60(*puVar8);
                  lVar7 = lVar7 + -1;
                } while (lVar7 != 0);
                if (0 < iVar10) {
                  puVar8 = &uStack_74;
                  lVar7 = lVar9;
                  do {
                    puVar8 = puVar8 + 1;
                    func_0x82ca64b0(*puVar8);
                    lVar7 = lVar7 + -1;
                  } while (lVar7 != 0);
                  if (0 < iVar10) {
                    puVar8 = &uStack_74;
                    do {
                      puVar8 = puVar8 + 1;
                      func_0x82c9e308(*puVar8);
                      lVar9 = lVar9 + -1;
                    } while (lVar9 != 0);
                  }
                }
              }
            }
          }
        }
      }
    }
    if (((DAT_83541ebc == '\0') && (*(int *)(iVar2 + 0x2edc) != 0)) &&
       (*(int *)(iVar2 + 0x670) != -1)) {
      func_0x82c5cca8(iVar2);
    }
    if (*(int *)(iVar2 + 0xedc) != 0) {
      func_0x82c7f0c8((double)(DAT_833c80f0 * DAT_8333a044));
    }
    func_0x82e63208((double)(DAT_833c80f0 * DAT_8333a044),*(undefined4 *)(iVar2 + 0x74b8));
    func_0x82e73f78((double)(DAT_833c80f0 * DAT_8333a044),*(undefined4 *)(iVar2 + 0x74bc));
    func_0x82e73bf0((double)(DAT_833c80f0 * DAT_8333a044),*(undefined4 *)(iVar2 + 0x74c0));
    func_0x82c7ef58((double)(DAT_833c80f0 * DAT_8333a044),*(undefined4 *)(iVar2 + 0xec0));
    func_0x82c177e8((double)(DAT_833c80f0 * DAT_8333a044),*(undefined4 *)(iVar2 + 0xec4));
    if (*(int **)(iVar2 + 0xec8) != (int *)0x0) {
      (**(code **)(**(int **)(iVar2 + 0xec8) + 0x10))((double)(DAT_833c80f0 * DAT_8333a044));
    }
    if (-1 < *(int *)(iVar2 + 0x41e8)) {
      dVar11 = -(double)(DAT_833c80f0 * DAT_8333a044 - *(float *)(iVar2 + 0x41f4));
      *(float *)(iVar2 + 0x41f4) = (float)dVar11;
      if (dVar11 <= dVar12) {
        func_0x82c8be78((double)*(float *)(iVar2 + 0x41f0),iVar2,*(int *)(iVar2 + 0x41e8),
                        *(undefined4 *)(iVar2 + 0x41ec));
        *(float *)(iVar2 + 0x41f4) = (float)dVar12;
        *(undefined4 *)(iVar2 + 0x41e8) = 0xffffffff;
        *(undefined4 *)(iVar2 + 0x41ec) = 8;
        *(undefined4 *)(iVar2 + 0x41f0) = 0x3f800000;
      }
    }
  }
  FUN_82efc94c();
  return;
}

