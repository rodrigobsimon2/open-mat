// rea decompile_all
// name: FUN_822c0d48
// address: 0x822c0d48
// body: available
// range: 0x822c0d48-0x822c1067 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6d72d855cd4293c21836daa270cbe807907e5e873e81f890e5cc9e8156048c83
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony6_probe/seeds.tsv (sha256 7e7896bb7aeb9a98731b49ec2149e5ea2b3f4dbd9ebab2e1fe0bef52c58baaa3: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_822c0d48(void)

{
  int iVar1;
  uint *puVar2;
  undefined4 uVar3;
  char cVar4;
  int iVar5;
  uint *puVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  undefined8 uVar13;
  undefined1 auStack_180 [32];
  undefined1 auStack_160 [352];
  
  uVar13 = FUN_82efc8f0();
  iVar1 = (int)((ulonglong)uVar13 >> 0x20);
  if ((0 < *(int *)(iVar1 + 0xc)) && (*(int *)(iVar1 + 0x18) != 0)) {
    iVar9 = *(int *)(iVar1 + 0x444);
    if (iVar9 != 0) {
      if (*(int *)(iVar9 + 4) != 0) {
        func_0x8279dfd0(*(int *)(iVar9 + 4),2);
      }
      *(undefined4 *)(iVar9 + 4) = 0;
      iVar9 = *(int *)(iVar1 + 0x444);
      if (iVar9 != 0) {
        iVar10 = *(int *)(iVar9 + -4) + -1;
        if (-1 < iVar10) {
          piVar7 = (int *)(*(int *)(iVar9 + -4) * 8 + iVar9 + 4);
          do {
            piVar7 = piVar7 + -2;
            if (*piVar7 != 0) {
              func_0x8279dfd0(*piVar7,2);
            }
            iVar10 = iVar10 + -1;
            *piVar7 = 0;
          } while (-1 < iVar10);
        }
        func_0x8279dfd0(iVar9 + -4,2);
      }
      *(undefined4 *)(iVar1 + 0x444) = 0;
    }
    uVar11 = *(uint *)(iVar1 + 0xc);
    if ((0x1fffffff < uVar11) || (iVar9 = uVar11 * 8 + 4, 0xfffffffb < uVar11 * 8)) {
      iVar9 = -1;
    }
    puVar2 = (uint *)func_0x827a9df0(iVar9);
    if (puVar2 == (uint *)0x0) {
      puVar6 = (uint *)0x0;
    }
    else {
      *puVar2 = uVar11;
      puVar6 = puVar2 + 1;
      if (-1 < (int)(uVar11 - 1)) {
        do {
          puVar2[1] = 0;
          puVar2 = puVar2 + 2;
          *puVar2 = 0;
          uVar11 = uVar11 - 1;
        } while (uVar11 != 0);
      }
    }
    *(uint **)(iVar1 + 0x444) = puVar6;
    if (puVar6 != (uint *)0x0) {
      func_0x827a8198(auStack_180,(int)uVar13,0);
      iVar9 = *(uint *)(iVar1 + 0xc) << 2;
      if (0x3fffffff < *(uint *)(iVar1 + 0xc)) {
        iVar9 = -1;
      }
      uVar3 = func_0x827a9df0(iVar9);
      *(undefined4 *)(iVar1 + 0x4e4) = uVar3;
      FUN_82efca20(uVar3,0,*(int *)(iVar1 + 0xc) << 2);
      func_0x827a8080(auStack_180);
      iVar9 = 0;
      if (0 < *(int *)(iVar1 + 0xc)) {
        iVar8 = 0;
        iVar12 = 0;
        iVar10 = 0;
        do {
          piVar7 = (int *)(iVar12 + *(int *)(iVar1 + 0x18));
          if ((-1 < *piVar7) && (-1 < piVar7[1])) {
            FUN_82efe788(auStack_160,"e%02d_%04d.pms");
            uVar3 = func_0x827a7c68(auStack_180,auStack_160);
            *(undefined4 *)(iVar10 + *(int *)(iVar1 + 0x4e4)) = uVar3;
            if (*(int *)(iVar10 + *(int *)(iVar1 + 0x4e4)) == 0) {
              *(undefined4 *)(iVar1 + 0xc) = 0;
            }
            else {
              func_0x822bdbc8(iVar1,iVar8 + *(int *)(iVar1 + 0x444));
              piVar7 = (int *)(iVar12 + *(int *)(iVar1 + 0x18));
              iVar5 = *piVar7;
              if ((((iVar5 == 0x17c) || (iVar5 == 0x94c)) &&
                  (uVar11 = piVar7[1], iVar5 = ((int)uVar11 >> 0x1f) + (uint)(99 < uVar11),
                  DAT_83574a08 != 0)) &&
                 ((((-1 < iVar5 && (iVar5 < 10)) &&
                   ((iVar5 = *(int *)((iVar5 + 0x5f) * 4 + DAT_83574a08), iVar5 != 0 &&
                    (*(int *)(iVar5 + 0x674) < 0)))) ||
                  (cVar4 = func_0x82ee8980(DAT_83574a00), cVar4 == '\t')))) {
                *(undefined4 *)(*(int *)(iVar8 + *(int *)(iVar1 + 0x444) + 4) + 0x7c) = 1;
              }
            }
          }
          iVar9 = iVar9 + 1;
          iVar10 = iVar10 + 4;
          iVar12 = iVar12 + 0x88;
          iVar8 = iVar8 + 8;
        } while (iVar9 < *(int *)(iVar1 + 0xc));
      }
      func_0x822bd770(iVar1,auStack_180);
      func_0x822bde90(iVar1);
      if (*(int *)(iVar1 + 0x10) != 0) {
        func_0x822bd0d0();
        func_0x827a8250(auStack_180);
        halt_baddata();
      }
      func_0x822bc8a8(iVar1);
      func_0x822be3a8(iVar1);
      func_0x827a8250(auStack_180);
      halt_baddata();
    }
  }
  *(undefined4 *)(iVar1 + 0x4c8) = 5;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

