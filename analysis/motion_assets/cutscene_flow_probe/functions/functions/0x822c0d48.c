// rea decompile_all
// name: FUN_822c0d48
// address: 0x822c0d48
// body: available
// range: 0x822c0d48-0x822c1067 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822c0d48(undefined8 param_1,undefined8 param_2)

{
  uint uVar1;
  int iVar3;
  uint *puVar4;
  undefined8 uVar2;
  undefined4 uVar5;
  char cVar6;
  ulonglong uVar7;
  uint *puVar8;
  int *piVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  longlong lVar14;
  ulonglong uVar15;
  int iVar16;
  undefined1 auStack_180 [32];
  undefined1 auStack_160 [352];
  
  iVar3 = FUN_82efc8f0();
  if ((0 < *(int *)(iVar3 + 0xc)) && (*(int *)(iVar3 + 0x18) != 0)) {
    iVar11 = *(int *)(iVar3 + 0x444);
    if (iVar11 != 0) {
      if (*(int *)(iVar11 + 4) != 0) {
        func_0x8279dfd0(*(int *)(iVar11 + 4),2);
      }
      *(undefined4 *)(iVar11 + 4) = 0;
      iVar11 = *(int *)(iVar3 + 0x444);
      if (iVar11 != 0) {
        lVar14 = (ulonglong)*(uint *)(iVar11 + -4) - 1;
        if (-1 < lVar14) {
          piVar9 = (int *)(*(uint *)(iVar11 + -4) * 8 + iVar11 + 4);
          do {
            piVar9 = piVar9 + -2;
            if (*piVar9 != 0) {
              func_0x8279dfd0(*piVar9,2);
            }
            lVar14 = lVar14 + -1;
            *piVar9 = 0;
          } while (-1 < lVar14);
        }
        func_0x8279dfd0(iVar11 + -4,2);
      }
      *(undefined4 *)(iVar3 + 0x444) = 0;
    }
    uVar1 = *(uint *)(iVar3 + 0xc);
    uVar15 = (ulonglong)uVar1;
    if ((0x1fffffff < uVar15) ||
       (uVar7 = ((ulonglong)uVar1 & 0x1fffffff) * 8, lVar14 = uVar7 + 4, 0xfffffffb < uVar7)) {
      lVar14 = -1;
    }
    puVar4 = (uint *)func_0x827a9df0(lVar14);
    if (puVar4 == (uint *)0x0) {
      puVar8 = (uint *)0x0;
    }
    else {
      *puVar4 = uVar1;
      puVar8 = puVar4 + 1;
      if (-1 < (longlong)(uVar15 - 1)) {
        do {
          puVar4[1] = 0;
          puVar4 = puVar4 + 2;
          *puVar4 = 0;
          uVar15 = uVar15 - 1;
        } while (uVar15 != 0);
      }
    }
    *(uint **)(iVar3 + 0x444) = puVar8;
    if (puVar8 != (uint *)0x0) {
      func_0x827a8198(auStack_180,param_2,0);
      lVar14 = ((ulonglong)*(uint *)(iVar3 + 0xc) & 0x3fffffff) << 2;
      if (0x3fffffff < *(uint *)(iVar3 + 0xc)) {
        lVar14 = -1;
      }
      uVar2 = func_0x827a9df0(lVar14);
      *(int *)(iVar3 + 0x4e4) = (int)uVar2;
      FUN_82efca20(uVar2,0,*(int *)(iVar3 + 0xc) << 2);
      func_0x827a8080(auStack_180);
      iVar11 = 0;
      if (0 < *(int *)(iVar3 + 0xc)) {
        iVar13 = 0;
        iVar16 = 0;
        iVar12 = 0;
        do {
          piVar9 = (int *)(iVar16 + *(int *)(iVar3 + 0x18));
          if ((-1 < *piVar9) && (-1 < piVar9[1])) {
            FUN_82efe788(auStack_160,0xffffffff8200f510);
            uVar5 = func_0x827a7c68(auStack_180,auStack_160);
            *(undefined4 *)(iVar12 + *(int *)(iVar3 + 0x4e4)) = uVar5;
            if (*(int *)(iVar12 + *(int *)(iVar3 + 0x4e4)) == 0) {
              *(undefined4 *)(iVar3 + 0xc) = 0;
            }
            else {
              FUN_822bdbc8(iVar3,iVar13 + *(int *)(iVar3 + 0x444));
              piVar9 = (int *)(iVar16 + *(int *)(iVar3 + 0x18));
              iVar10 = *piVar9;
              if ((((iVar10 == 0x17c) || (iVar10 == 0x94c)) &&
                  (uVar1 = piVar9[1], iVar10 = ((int)uVar1 >> 0x1f) + (uint)(99 < uVar1),
                  DAT_83574a08 != 0)) &&
                 ((((-1 < iVar10 && (iVar10 < 10)) &&
                   ((iVar10 = *(int *)((iVar10 + 0x5f) * 4 + DAT_83574a08), iVar10 != 0 &&
                    (*(int *)(iVar10 + 0x674) < 0)))) ||
                  (cVar6 = func_0x82ee8980(DAT_83574a00), cVar6 == '\t')))) {
                *(undefined4 *)(*(int *)(iVar13 + *(int *)(iVar3 + 0x444) + 4) + 0x7c) = 1;
              }
            }
          }
          iVar11 = iVar11 + 1;
          iVar12 = iVar12 + 4;
          iVar16 = iVar16 + 0x88;
          iVar13 = iVar13 + 8;
        } while (iVar11 < *(int *)(iVar3 + 0xc));
      }
      FUN_822bd770(iVar3,auStack_180);
      FUN_822bde90(iVar3);
      if (*(int *)(iVar3 + 0x10) != 0) {
        FUN_822bd0d0();
        func_0x827a8250(auStack_180);
        return;
      }
      FUN_822bc8a8(iVar3);
      FUN_822be3a8(iVar3);
      func_0x827a8250(auStack_180);
      return;
    }
  }
  *(undefined4 *)(iVar3 + 0x4c8) = 5;
  return;
}

