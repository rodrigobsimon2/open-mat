// rea decompile_all
// name: FUN_822c2ca8
// address: 0x822c2ca8
// body: available
// range: 0x822c2ca8-0x822c2f97 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822c2ca8(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  int *piVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint *puVar9;
  int *piVar10;
  uint uVar11;
  int iVar12;
  undefined4 *puVar13;
  int *piVar14;
  uint uVar15;
  longlong lVar16;
  int local_90 [4];
  int local_80 [32];
  
  iVar2 = FUN_82efc8fc();
  piVar10 = (int *)(iVar2 + 0x188);
  local_80[0] = 0x245;
  lVar16 = 6;
  local_80[1] = 0x246;
  local_80[2] = 0x247;
  local_80[3] = 0x248;
  local_80[4] = 0x249;
  local_80[5] = 0x24a;
  puVar13 = (undefined4 *)(iVar2 + 0x184);
  local_80[6] = 0x24b;
  local_80[7] = 0x24c;
  do {
    puVar13 = puVar13 + 1;
    *puVar13 = 100000;
    lVar16 = lVar16 + -1;
  } while (lVar16 != 0);
  uVar15 = 0;
  piVar4 = (int *)(iVar2 + 0xbc);
  uVar6 = 0;
  local_80[10] = 0;
  local_80[0xb] = 0;
  local_80[0xc] = 0;
  local_80[0xd] = 0;
  local_80[0xe] = 0;
  local_80[0xf] = 0;
  do {
    uVar3 = 0;
    piVar5 = local_90;
    local_90[2] = *piVar4 * 100;
    do {
      iVar1 = *piVar5;
      if ((0 < iVar1) && (iVar1 != 100000)) {
        uVar11 = uVar6 + uVar3;
        uVar8 = 0;
        piVar14 = piVar10;
        if (uVar11 != 0) {
          do {
            if (*piVar14 == iVar1) goto LAB_822c2df4;
            uVar8 = uVar8 + 1;
            piVar14 = piVar14 + 1;
          } while (uVar8 < uVar11);
        }
        iVar12 = 0;
        lVar16 = 8;
        *(int *)((uVar11 + 0x62) * 4 + iVar2) = iVar1;
        do {
          if (*(int *)((int)local_80 + iVar12) * 100 == iVar1) {
            *(undefined4 *)((int)local_80 + iVar12 + 0x20) = 1;
          }
          iVar12 = iVar12 + 4;
          lVar16 = lVar16 + -1;
        } while (lVar16 != 0);
      }
LAB_822c2df4:
      uVar3 = uVar3 + 1;
      piVar5 = piVar5 + 1;
    } while (uVar3 < 3);
    uVar6 = uVar6 + 3;
    piVar4 = piVar4 + 2;
  } while (uVar6 < 6);
  uVar6 = 0;
  while (*piVar10 != 100000) {
    uVar6 = uVar6 + 1;
    piVar10 = piVar10 + 1;
    if (5 < uVar6) {
      return;
    }
  }
  puVar9 = (uint *)(iVar2 + 0xb0);
  local_90[0] = 0x7fffffff;
  piVar10 = local_90;
  local_90[1] = 0x7fffffff;
  lVar16 = 2;
  do {
    uVar6 = *puVar9;
    if (uVar6 == 0) {
      *piVar10 = 1;
    }
    else if (uVar6 == 1) {
      *piVar10 = 2;
    }
    else if (uVar6 < 3) {
      *piVar10 = 0;
    }
    else {
      *piVar10 = 3;
    }
    lVar16 = lVar16 + -1;
    puVar9 = puVar9 + 1;
    piVar10 = piVar10 + 1;
  } while (lVar16 != 0);
  do {
    iVar1 = (uVar15 % 6 + 0x62) * 4;
    if (*(int *)(iVar1 + iVar2) == 100000) {
      uVar3 = func_0x82ecf7e8(0,0xd);
      uVar6 = uVar3 & 7;
      iVar12 = (uVar3 & 7) * 4;
      piVar10 = local_80 + (uVar3 & 7) + 8;
      if (*piVar10 != 0) {
        iVar7 = 1;
        do {
          uVar6 = uVar6 + 1;
          uVar6 = uVar6 + (((int)uVar6 >> 3) + (uint)((int)uVar6 < 0 && (uVar6 & 7) != 0) &
                          0x1fffffff) * -8;
          iVar12 = uVar6 * 4;
          piVar10 = local_80 + uVar6 + 8;
          if (*piVar10 == 0) break;
          iVar7 = iVar7 + 1;
        } while (iVar7 < 8);
      }
      *piVar10 = 1;
      *(int *)(iVar1 + iVar2) = *(int *)((int)local_80 + iVar12) * 100;
    }
    uVar15 = uVar15 + 1;
    if (5 < uVar15) {
      return;
    }
  } while( true );
}

