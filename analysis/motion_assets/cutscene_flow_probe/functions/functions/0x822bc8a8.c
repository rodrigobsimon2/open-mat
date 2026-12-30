// rea decompile_all
// name: FUN_822bc8a8
// address: 0x822bc8a8
// body: available
// range: 0x822bc8a8-0x822bcb13 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822bc8a8(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  bool bVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 *puVar11;
  undefined4 *puVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  
  iVar8 = FUN_82efc8e0();
  iVar10 = 0;
  iVar9 = iVar8;
  do {
    iVar1 = *(int *)(iVar9 + 0x44c);
    iVar7 = 0;
    while (iVar6 = iVar1, iVar6 != 0) {
      puVar11 = *(undefined4 **)(iVar6 + 4);
      while (puVar11 != (undefined4 *)0x0) {
        iVar1 = puVar11[0xc];
        iVar13 = 0;
        bVar5 = false;
        puVar12 = puVar11;
        if (((*(int *)(iVar6 + 0x30) <= iVar1) && (iVar1 <= *(int *)(iVar6 + 0x38))) &&
           ((*(int *)(iVar6 + 0x28) != puVar11[10] ||
            (((*(int *)(iVar6 + 0xc) != puVar11[3] || (*(int *)(iVar6 + 0x10) != puVar11[4])) ||
             (*(int *)(iVar6 + 0x14) != puVar11[5])))))) {
          iVar13 = 1;
          do {
            iVar15 = iVar13 + iVar10;
            iVar16 = 0;
            iVar4 = iVar15 / 10 + (iVar15 >> 0x1f);
            bVar5 = true;
            iVar15 = iVar15 + ((iVar4 - (iVar4 >> 0x1f)) * 5 & 0x7fffffffU) * -2;
            iVar14 = iVar15 * 0xc + iVar8;
            iVar4 = *(int *)(iVar14 + 0x44c);
            while( true ) {
              if (iVar4 == 0) {
                puVar12 = (undefined4 *)puVar11[1];
                func_0x822c97f8(iVar9 + 0x448,puVar11,0);
                iVar14 = iVar14 + 0x448;
                if (iVar16 == 0) {
                  func_0x822c96f8(iVar14,0,puVar11);
                  puVar11[0xc] = 0xffffffff;
                }
                else {
                  func_0x822c90f8(iVar14,iVar16);
                  puVar11[0xc] = *(int *)(iVar16 + 0x38) + 1;
                }
                puVar11[4] = iVar15;
                puVar11 = puVar12;
                goto LAB_822bca7c;
              }
              iVar2 = *(int *)(iVar4 + 0x30);
              if ((((iVar1 <= iVar2) && (iVar2 <= (int)puVar11[0xe])) ||
                  (((iVar3 = *(int *)(iVar4 + 0x38), iVar1 <= iVar3 && (iVar3 < (int)puVar11[0xe]))
                   || ((iVar2 <= iVar1 && (iVar1 <= iVar3)))))) ||
                 ((iVar2 <= (int)puVar11[0xe] && ((int)puVar11[0xe] < iVar3)))) break;
              if ((iVar3 <= iVar1) && ((iVar16 == 0 || (*(int *)(iVar16 + 0x38) < iVar3)))) {
                iVar16 = iVar4;
              }
              iVar4 = *(int *)(iVar4 + 4);
            }
            iVar13 = iVar13 + 1;
            bVar5 = false;
          } while (iVar13 < 9);
LAB_822bca7c:
          puVar12 = puVar11;
          if (iVar13 == 9) {
            puVar12 = (undefined4 *)puVar11[1];
            func_0x822c97f8(iVar9 + 0x448,puVar11,0);
            (**(code **)*puVar11)(puVar11,1);
          }
        }
        if (puVar12 == (undefined4 *)0x0) break;
        puVar11 = puVar12;
        if ((!bVar5) && (iVar13 != 9)) {
          puVar11 = (undefined4 *)puVar12[1];
        }
      }
      if (iVar7 == 0) {
        *(undefined4 *)(iVar6 + 0x30) = 0xffffffff;
      }
      iVar7 = iVar6;
      iVar1 = *(int *)(iVar6 + 4);
    }
    iVar10 = iVar10 + 1;
    iVar9 = iVar9 + 0xc;
    if (9 < iVar10) {
      *(undefined4 *)(iVar8 + 0x4cc) = 1;
      return;
    }
  } while( true );
}

