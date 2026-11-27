// rea decompile_all
// name: FUN_829030a8
// address: 0x829030a8
// body: available
// range: 0x829030a8-0x829032b7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_829030a8(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  longlong lVar4;
  ulonglong uVar5;
  longlong lVar6;
  int iVar7;
  longlong lVar8;
  longlong lVar9;
  int iVar10;
  undefined1 *puVar11;
  int iVar12;
  longlong lVar13;
  int *piVar14;
  
  lVar4 = FUN_82efc908();
  iVar12 = 0;
  iVar3 = (int)lVar4;
  uVar2 = *(uint *)((int)((param_2 + 1 & 0xffffffff) << 2) + iVar3);
  uVar5 = (ulonglong)uVar2;
  if (0 < (int)uVar2) {
    lVar6 = (param_2 & 0x1ffffff) * 0x80;
    lVar13 = (param_2 & 0x1ffffff) * 0x1aa00 + lVar4 + 0x358;
    do {
      piVar14 = (int *)lVar13;
      iVar7 = 0;
      if (0 < *piVar14) {
        lVar8 = lVar13 + -0x340;
        lVar9 = (lVar6 + uVar5) * 0x354 + lVar4 + -0x344;
        do {
          iVar1 = *(int *)lVar8;
          iVar10 = 0;
          if (0 < (int)uVar5) {
            do {
              if ((iVar12 != iVar10) &&
                 (*(int *)(((int)lVar6 + iVar10) * 0x354 + iVar3 + 0xc) == iVar1))
              goto LAB_829031b0;
              iVar10 = iVar10 + 1;
            } while (iVar10 < (int)uVar5);
          }
          iVar10 = (int)lVar9;
          *(int *)(iVar10 + 0x350) = iVar1;
          if ((((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
              (iVar1 < 0)) || (*(int *)(DAT_8357498c + 4) <= iVar1)) {
            puVar11 = (undefined1 *)0x0;
          }
          else {
            puVar11 = (undefined1 *)(iVar1 * 8 + *(int *)(DAT_8357498c + 8));
          }
          lVar9 = lVar9 + 0x354;
          uVar5 = uVar5 + 1;
          *(undefined1 *)lVar9 = *puVar11;
          *(undefined1 *)(iVar10 + 0x355) = puVar11[1];
          *(undefined1 *)(iVar10 + 0x356) = puVar11[2];
          *(undefined1 *)(iVar10 + 0x357) = puVar11[3];
LAB_829031b0:
          iVar7 = iVar7 + 1;
          lVar8 = lVar8 + 4;
        } while (iVar7 < *piVar14);
      }
      iVar7 = 0;
      if (0 < piVar14[1]) {
        lVar8 = lVar13 + -0x1a0;
        lVar9 = (lVar6 + uVar5) * 0x354 + lVar4 + -0x344;
        do {
          iVar1 = *(int *)lVar8;
          iVar10 = 0;
          if (0 < (int)uVar5) {
            do {
              if ((iVar12 != iVar10) &&
                 (*(int *)(((int)lVar6 + iVar10) * 0x354 + iVar3 + 0xc) == iVar1))
              goto LAB_82903290;
              iVar10 = iVar10 + 1;
            } while (iVar10 < (int)uVar5);
          }
          iVar10 = (int)lVar9;
          *(int *)(iVar10 + 0x350) = iVar1;
          if (((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
             ((iVar1 < 0 || (*(int *)(DAT_8357498c + 4) <= iVar1)))) {
            puVar11 = (undefined1 *)0x0;
          }
          else {
            puVar11 = (undefined1 *)(iVar1 * 8 + *(int *)(DAT_8357498c + 8));
          }
          lVar9 = lVar9 + 0x354;
          uVar5 = uVar5 + 1;
          *(undefined1 *)lVar9 = *puVar11;
          *(undefined1 *)(iVar10 + 0x355) = puVar11[1];
          *(undefined1 *)(iVar10 + 0x356) = puVar11[2];
          *(undefined1 *)(iVar10 + 0x357) = puVar11[3];
LAB_82903290:
          iVar7 = iVar7 + 1;
          lVar8 = lVar8 + 4;
        } while (iVar7 < piVar14[1]);
      }
      iVar12 = iVar12 + 1;
      lVar13 = lVar13 + 0x354;
    } while (iVar12 < (int)uVar5);
  }
  return;
}

