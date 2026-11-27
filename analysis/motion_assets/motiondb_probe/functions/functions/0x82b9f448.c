// rea decompile_all
// name: FUN_82b9f448
// address: 0x82b9f448
// body: available
// range: 0x82b9f448-0x82b9f757 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c01ff6c2f3c1dd81dbd71c743edda4fb2f8b9ac5179bb0c4bc955e4e440a8ed
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motiondb_probe/seeds.tsv (sha256 161fb56e5fec87923707d187b50c28ab72b710e08fd8e14d240364e6bbed9a96: 31 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 30 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b9f448(undefined8 param_1,int param_2)

{
  uint uVar1;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined8 uVar2;
  int iVar10;
  int iVar11;
  ulonglong uVar3;
  undefined1 *puVar12;
  undefined1 *puVar13;
  undefined4 *puVar14;
  longlong lVar15;
  longlong lVar16;
  longlong lVar17;
  int local_80 [4];
  undefined4 local_70 [28];
  
  iVar4 = FUN_82efc8ec();
  iVar10 = *(int *)(param_2 + 0x14) * 0x2c0;
  puVar14 = (undefined4 *)(iVar4 + 0x7248);
  uVar5 = func_0x82ef3920(DAT_83577768,puVar14,iVar10 + -0x7cbf71a0);
  *(undefined4 *)(iVar4 + 0x7248) = uVar5;
  uVar1 = *(uint *)(&DAT_83409064 + iVar10);
  local_70[0] = 0;
  local_80[0] = (uVar1 >> 0x1c) - 1;
  local_80[1] = (uVar1 >> 0x18 & 0xf) - 1;
  local_80[2] = (uVar1 >> 0x14 & 0xf) - 1;
  iVar10 = 0;
  local_70[2] = 2;
  local_70[1] = 1;
  do {
    iVar11 = *(int *)((int)local_80 + iVar10);
    lVar15 = 0;
    do {
      if (-1 < iVar11) {
        iVar6 = func_0x827ea568(*(undefined4 *)((int)local_70 + iVar10),lVar15);
        iVar7 = func_0x827ea550(iVar11);
        if ((((iVar6 != 0) && (iVar7 != 0)) &&
            (iVar8 = FUN_82ef1738(DAT_83577768,iVar6,*puVar14), iVar8 != 0)) &&
           (iVar9 = func_0x82ef2aa8(DAT_8357776c,iVar7,1), iVar9 != 0)) {
          puVar12 = (undefined1 *)(iVar8 + 7);
          lVar16 = 8;
          do {
            puVar12 = puVar12 + 1;
            *puVar12 = 0;
            lVar16 = lVar16 + -1;
          } while (lVar16 != 0);
          puVar12 = (undefined1 *)(iVar7 + -1);
          puVar13 = (undefined1 *)(iVar8 + 7);
          lVar16 = 6;
          do {
            puVar12 = puVar12 + 1;
            puVar13 = puVar13 + 1;
            *puVar13 = *puVar12;
            lVar16 = lVar16 + -1;
          } while (lVar16 != 0);
          puVar12 = (undefined1 *)(iVar8 + -1);
          lVar16 = 6;
          do {
            puVar12 = puVar12 + 1;
            *puVar12 = 0;
            lVar16 = lVar16 + -1;
          } while (lVar16 != 0);
          puVar12 = (undefined1 *)(iVar6 + -1);
          puVar13 = (undefined1 *)(iVar8 + -1);
          lVar16 = 6;
          do {
            puVar12 = puVar12 + 1;
            puVar13 = puVar13 + 1;
            *puVar13 = *puVar12;
            lVar16 = lVar16 + -1;
          } while (lVar16 != 0);
          *(int *)(iVar8 + 0x1c) = iVar9;
        }
      }
      lVar15 = lVar15 + 1;
    } while ((int)lVar15 < 6);
    iVar10 = iVar10 + 4;
  } while (iVar10 < 0xc);
  uVar2 = func_0x827edf80(DAT_83574a28,*(uint *)(iVar4 + 0xdb0) & 0xff);
  lVar15 = 0;
  do {
    lVar16 = 0;
    do {
      iVar10 = func_0x827ea5e0(lVar15,lVar16);
      iVar11 = func_0x827ea5b8(uVar2,lVar15,5 < (int)lVar16);
      iVar6 = FUN_82ef1738(DAT_83577768,iVar10,*puVar14);
      if ((iVar6 != 0) && (iVar7 = func_0x82ef2aa8(DAT_8357776c,iVar11,1), iVar7 != 0)) {
        puVar12 = (undefined1 *)(iVar6 + 7);
        lVar17 = 8;
        do {
          puVar12 = puVar12 + 1;
          *puVar12 = 0;
          lVar17 = lVar17 + -1;
        } while (lVar17 != 0);
        puVar12 = (undefined1 *)(iVar11 + -1);
        puVar13 = (undefined1 *)(iVar6 + 7);
        lVar17 = 6;
        do {
          puVar12 = puVar12 + 1;
          puVar13 = puVar13 + 1;
          *puVar13 = *puVar12;
          lVar17 = lVar17 + -1;
        } while (lVar17 != 0);
        puVar12 = (undefined1 *)(iVar6 + -1);
        lVar17 = 6;
        do {
          puVar12 = puVar12 + 1;
          *puVar12 = 0;
          lVar17 = lVar17 + -1;
        } while (lVar17 != 0);
        puVar12 = (undefined1 *)(iVar10 + -1);
        puVar13 = (undefined1 *)(iVar6 + -1);
        lVar17 = 6;
        do {
          puVar12 = puVar12 + 1;
          puVar13 = puVar13 + 1;
          *puVar13 = *puVar12;
          lVar17 = lVar17 + -1;
        } while (lVar17 != 0);
        *(int *)(iVar6 + 0x1c) = iVar7;
      }
      lVar16 = lVar16 + 1;
    } while ((int)lVar16 < 8);
    lVar15 = lVar15 + 1;
  } while ((int)lVar15 < 4);
  iVar10 = *(int *)(iVar4 + 0x6ee8);
  if (iVar10 != 0) {
    func_0x82ef2d20(iVar10);
    func_0x8279dfd0(iVar10,1);
  }
  *(undefined4 *)(iVar4 + 0x6ee8) = 0;
  iVar10 = func_0x8279d3b0();
  if (iVar10 == 0) {
    uVar3 = func_0x8279dd90(0x101,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x1004);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    *(undefined4 *)(iVar4 + 0x6ee8) = 0;
  }
  else {
    uVar5 = func_0x82ef2c48(uVar3,*puVar14);
    *(undefined4 *)(iVar4 + 0x6ee8) = uVar5;
  }
  return;
}

