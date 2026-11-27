// rea decompile_all
// name: FUN_82903898
// address: 0x82903898
// body: available
// range: 0x82903898-0x82903b83 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82903898(undefined8 param_1,ulonglong param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  bool bVar6;
  longlong lVar7;
  int *piVar8;
  longlong lVar9;
  int iVar10;
  undefined1 *puVar11;
  longlong lVar12;
  undefined1 *puVar13;
  longlong lVar14;
  ulonglong uVar15;
  longlong lVar16;
  int *piVar17;
  longlong lVar18;
  int iVar19;
  
  lVar7 = FUN_82efc8f4();
  iVar2 = (int)((param_2 + 1 & 0x3fffffff) << 2);
  iVar3 = (int)lVar7;
  uVar1 = *(uint *)(iVar2 + iVar3);
  do {
    bVar6 = false;
    if ((int)uVar1 < 1) {
      return;
    }
    lVar18 = (param_2 & 0x1ffffff) * 0x80;
    lVar16 = (param_2 & 0x1ffffff) * 0x1aa00 + lVar7 + 0x358;
    uVar15 = (ulonglong)uVar1;
    do {
      piVar17 = (int *)lVar16;
      piVar8 = piVar17 + -0xd3;
      iVar19 = 0;
      if (0 < *piVar17) {
        lVar9 = lVar16 + -0x220;
        do {
          lVar12 = 0;
          if (0 < *(int *)(iVar2 + iVar3)) {
            do {
              lVar14 = (lVar18 + lVar12) * 0x354 + lVar7 + 0xc;
              if (*(int *)lVar14 == ((undefined4 *)lVar9)[-0x48]) goto LAB_82903928;
              lVar12 = lVar12 + 1;
            } while ((int)lVar12 < *(int *)(iVar2 + iVar3));
          }
          lVar14 = 0;
LAB_82903928:
          iVar4 = (int)lVar14;
          iVar10 = 0;
          if (0 < *(int *)(iVar4 + 0x350)) {
            lVar14 = lVar14 + 0x1ac;
            do {
              if (*(int *)lVar14 == *piVar8) goto LAB_82903a0c;
              iVar10 = iVar10 + 1;
              lVar14 = lVar14 + 4;
            } while (iVar10 < *(int *)(iVar4 + 0x350));
          }
          bVar6 = true;
          *(int *)((*(int *)(iVar4 + 0x350) + 0x6b) * 4 + iVar4) = *piVar8;
          iVar10 = *piVar8;
          iVar5 = *(int *)(iVar4 + 0x350) * 5 + iVar4;
          if ((((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
              (iVar10 < 0)) || (*(int *)(DAT_8357498c + 4) <= iVar10)) {
            puVar11 = (undefined1 *)0x0;
          }
          else {
            puVar11 = (undefined1 *)(iVar10 * 8 + *(int *)(DAT_8357498c + 8));
          }
          *(undefined1 *)(iVar5 + 0x22c) = *puVar11;
          *(undefined1 *)(iVar5 + 0x22d) = puVar11[1];
          *(undefined1 *)(iVar5 + 0x22e) = puVar11[2];
          *(undefined1 *)(iVar5 + 0x22f) = puVar11[3];
          *(undefined4 *)((*(int *)(iVar4 + 0x350) + 0xb3) * 4 + iVar4) = *(undefined4 *)lVar9;
          *(int *)(iVar4 + 0x350) = *(int *)(iVar4 + 0x350) + 1;
LAB_82903a0c:
          iVar19 = iVar19 + 1;
          lVar9 = lVar9 + 4;
        } while (iVar19 < *piVar17);
      }
      iVar19 = 0;
      if (0 < piVar17[1]) {
        lVar9 = lVar16 + -0x80;
        do {
          lVar12 = 0;
          if (0 < *(int *)(iVar2 + iVar3)) {
            do {
              lVar14 = (lVar18 + lVar12) * 0x354 + lVar7 + 0xc;
              if (*(int *)lVar14 == ((undefined4 *)lVar9)[-0x48]) goto LAB_82903a74;
              lVar12 = lVar12 + 1;
            } while ((int)lVar12 < *(int *)(iVar2 + iVar3));
          }
          lVar14 = 0;
LAB_82903a74:
          iVar4 = (int)lVar14;
          iVar10 = 0;
          if (0 < *(int *)(iVar4 + 0x34c)) {
            lVar14 = lVar14 + 0xc;
            do {
              if (*(int *)lVar14 == *piVar8) goto LAB_82903b58;
              iVar10 = iVar10 + 1;
              lVar14 = lVar14 + 4;
            } while (iVar10 < *(int *)(iVar4 + 0x34c));
          }
          bVar6 = true;
          *(int *)((*(int *)(iVar4 + 0x34c) + 3) * 4 + iVar4) = *piVar8;
          iVar10 = *piVar8;
          puVar11 = (undefined1 *)((*(int *)(iVar4 + 0x34c) + 0x1c) * 5 + iVar4);
          if (((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
             ((iVar10 < 0 || (*(int *)(DAT_8357498c + 4) <= iVar10)))) {
            puVar13 = (undefined1 *)0x0;
          }
          else {
            puVar13 = (undefined1 *)(iVar10 * 8 + *(int *)(DAT_8357498c + 8));
          }
          *puVar11 = *puVar13;
          puVar11[1] = puVar13[1];
          puVar11[2] = puVar13[2];
          puVar11[3] = puVar13[3];
          *(undefined4 *)((*(int *)(iVar4 + 0x350) + 0x4b) * 4 + iVar4) = *(undefined4 *)lVar9;
          *(int *)(iVar4 + 0x34c) = *(int *)(iVar4 + 0x34c) + 1;
LAB_82903b58:
          iVar19 = iVar19 + 1;
          lVar9 = lVar9 + 4;
        } while (iVar19 < piVar17[1]);
      }
      uVar15 = uVar15 - 1;
      lVar16 = lVar16 + 0x354;
    } while (uVar15 != 0);
    if (!bVar6) {
      return;
    }
  } while( true );
}

