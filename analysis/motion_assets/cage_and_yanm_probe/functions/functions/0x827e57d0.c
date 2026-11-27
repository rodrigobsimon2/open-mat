// rea decompile_all
// name: FUN_827e57d0
// address: 0x827e57d0
// body: available
// range: 0x827e57d0-0x827e5bcf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e8955c3b604cc04a2a6585b056d4fe12790b60984f0e3690192c9bb1b210905a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/cage_and_yanm_probe/seeds.tsv (sha256 2a37ddcaeb963077828c787af6c8a87ba6114f8a8d56323462b74dd9ab03ebd4: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_827e57d0(void)

{
  char *pcVar1;
  uint uVar2;
  uint uVar3;
  int iVar5;
  int iVar6;
  undefined8 uVar4;
  int iVar7;
  uint *puVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  undefined8 *puVar11;
  uint *puVar12;
  char **ppcVar13;
  int *piVar14;
  longlong lVar15;
  int iVar16;
  ulonglong uVar17;
  longlong lVar18;
  longlong lVar19;
  int iVar21;
  longlong lVar20;
  undefined1 *puVar22;
  longlong lVar23;
  char *local_370;
  undefined *local_36c;
  undefined1 auStack_360 [24];
  undefined4 local_348;
  undefined4 local_330 [2];
  int local_328;
  undefined8 uStack_308;
  undefined4 local_300;
  uint uStack_2fc;
  int local_2f8;
  undefined1 auStack_2a0 [672];
  
  iVar5 = FUN_82efc8d0();
  if (*(int *)(iVar5 + 0x21c) == -1) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  local_348 = func_0x8279c6c8();
  func_0x8279d358(0x1b);
  puVar11 = &uStack_308;
  lVar23 = 0xc;
  do {
    puVar11 = puVar11 + 1;
    *puVar11 = 0;
    lVar23 = lVar23 + -1;
  } while (lVar23 != 0);
  iVar6 = func_0x8279d3b0();
  func_0x8279c6c8();
  func_0x8279c748(1);
  uVar4 = func_0x82b29548(DAT_8344a8a8,*(undefined4 *)(iVar5 + 0x21c));
  func_0x827a8198(local_330,uVar4,0);
  local_370 = "shirt";
  local_36c = &DAT_820042f4;
  uVar4 = func_0x827a7e90(local_330,0);
  iVar7 = func_0x827a4b28(uVar4,0,0,0);
  iVar16 = *(int *)(iVar7 + 4);
  iVar21 = 0;
  if (0 < iVar16) {
    lVar23 = 0;
    puVar22 = auStack_2a0;
    do {
      FUN_8279fe68(puVar22,0x20,lVar23 + (ulonglong)*(uint *)(iVar7 + 8));
      iVar21 = iVar21 + 1;
      lVar23 = lVar23 + 0x44;
      puVar22 = puVar22 + 0x20;
      iVar16 = *(int *)(iVar7 + 4);
    } while (iVar21 < iVar16);
  }
  puVar12 = &uStack_2fc;
  ppcVar13 = &local_370;
  piVar14 = (int *)(iVar5 + 0x220);
  lVar23 = 2;
  do {
    lVar15 = 0;
    pcVar1 = *ppcVar13;
    *piVar14 = 0;
    do {
      FUN_827a0878(auStack_360,0x10,0xffffffff820f2748,pcVar1,lVar15);
      uVar4 = func_0x82c67238(local_330,auStack_360);
      puVar8 = (uint *)func_0x827a4b28(uVar4,0,0,0);
      uVar2 = puVar8[1];
      uVar3 = *puVar8;
      lVar20 = (ulonglong)uVar2 * 0x44;
      *puVar12 = uVar2;
      puVar12[-1] = uVar3;
      if (0x3c3c3c3 < (ulonglong)uVar2) {
        lVar20 = -1;
      }
      iVar7 = func_0x8279d3b0();
      if (iVar7 == 0) {
        lVar20 = func_0x8279dd90((lVar20 + 0xfU & 0xffffffff) >> 4,2);
      }
      else {
        lVar20 = func_0x8279cf88(lVar20);
      }
      puVar12[1] = (uint)lVar20;
      if (0 < (int)*puVar12) {
        uVar17 = (ulonglong)*puVar12;
        lVar18 = 0;
        do {
          lVar19 = 0;
          if (0 < iVar16) {
            puVar22 = auStack_2a0;
            do {
              iVar7 = FUN_827a0230((ulonglong)puVar8[2] + lVar18,puVar22);
              if (iVar7 == 0) {
                FUN_82efcac0(lVar19 * 0x44 + lVar20,(ulonglong)puVar8[2] + lVar18,0x44);
                break;
              }
              lVar19 = lVar19 + 1;
              puVar22 = puVar22 + 0x20;
            } while ((int)lVar19 < iVar16);
          }
          uVar17 = uVar17 - 1;
          lVar18 = lVar18 + 0x44;
        } while (uVar17 != 0);
      }
      func_0x827a7c18(local_330,auStack_360);
      if (*piVar14 == 0) {
        iVar7 = func_0x827a7c18(local_330,auStack_360);
        *piVar14 = iVar7;
      }
      lVar15 = lVar15 + 1;
      puVar12 = puVar12 + 3;
    } while ((int)lVar15 < 4);
    lVar23 = lVar23 + -1;
    ppcVar13 = ppcVar13 + 1;
    piVar14 = piVar14 + 1;
    if (lVar23 == 0) {
      func_0x82b294d0(DAT_8344a8a8,*(undefined4 *)(iVar5 + 0x21c));
      *(undefined4 *)(iVar5 + 0x21c) = 0xffffffff;
      func_0x827a8250(local_330);
      func_0x8279c748(iVar6 == 0);
      func_0x8279d3b0();
      func_0x8279c6c8();
      func_0x8279c748(1);
      uVar17 = (ulonglong)uStack_2fc;
      lVar23 = uVar17 * 0x44;
      local_330[0] = local_300;
      if (0x3c3c3c3 < uVar17) {
        lVar23 = -1;
      }
      iVar5 = func_0x8279d3b0();
      if (iVar5 == 0) {
        iVar5 = func_0x8279dd90((lVar23 + 0xfU & 0xffffffff) >> 4,2);
      }
      else {
        iVar5 = func_0x8279cf88(lVar23);
      }
      local_328 = iVar5;
      FUN_82efca20(iVar5,0,uVar17 * 0x44);
      if (0 < (int)uStack_2fc) {
        puVar9 = (undefined4 *)(iVar5 + -4);
        puVar10 = (undefined4 *)(local_2f8 + -4);
        lVar23 = 8;
        do {
          puVar10 = puVar10 + 1;
          puVar9 = puVar9 + 1;
          *puVar9 = *puVar10;
          lVar23 = lVar23 + -1;
        } while (lVar23 != 0);
        *(float *)(iVar5 + 0x20) = *(float *)(local_2f8 + 0x20) + *(float *)(iVar5 + 0x20);
        *(float *)(iVar5 + 0x24) = *(float *)(local_2f8 + 0x24) + *(float *)(iVar5 + 0x24);
        *(float *)(iVar5 + 0x28) = *(float *)(local_2f8 + 0x28) + *(float *)(iVar5 + 0x28);
        *(float *)(iVar5 + 0x2c) = *(float *)(local_2f8 + 0x2c) + *(float *)(iVar5 + 0x2c);
        *(float *)(iVar5 + 0x30) = *(float *)(local_2f8 + 0x30) + *(float *)(iVar5 + 0x30);
                    /* WARNING: Bad instruction - Truncating control flow here */
        halt_baddata();
      }
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  } while( true );
}

