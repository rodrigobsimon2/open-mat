// rea decompile_all
// name: FUN_82d2dcd8
// address: 0x82d2dcd8
// body: available
// range: 0x82d2dcd8-0x82d2df5f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d2dcd8(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  int iVar9;
  int iVar10;
  undefined8 uVar11;
  bool bVar12;
  int *piVar13;
  
  iVar9 = FUN_82efc900();
  iVar10 = func_0x8279f778(DAT_8333a048);
  uVar1 = *(uint *)(iVar10 + 0xdc);
  bVar5 = false;
  if (((uVar1 & 4) != 0) || (bVar8 = false, (uVar1 & 0x40000) != 0)) {
    bVar8 = true;
  }
  if (((uVar1 & 1) != 0) || (bVar7 = false, (uVar1 & 0x10000) != 0)) {
    bVar7 = true;
  }
  if (((uVar1 & 8) != 0) || (bVar6 = false, (uVar1 & 0x80000) != 0)) {
    bVar6 = true;
  }
  if (((uVar1 & 2) != 0) || (bVar12 = false, (uVar1 & 0x20000) != 0)) {
    bVar12 = true;
  }
  iVar2 = *(int *)(iVar9 + 0x23c);
  iVar3 = *(int *)(iVar9 + 0x240);
  if (iVar3 == 0) {
    return;
  }
  if ((int *)(iVar3 + 0x24) == (int *)0x0) {
    return;
  }
  if (bVar6) {
    if (*(int *)(iVar3 + 0x58) != -1) {
      *(undefined4 *)(iVar9 + 0x23c) = 1;
    }
  }
  else if (bVar12) {
    if (*(int *)(iVar3 + 0xc0) != -1) {
      *(undefined4 *)(iVar9 + 0x23c) = 3;
    }
  }
  else if (bVar7) {
    if (*(int *)(iVar3 + 0x24) != -1) {
      *(undefined4 *)(iVar9 + 0x23c) = 0;
    }
  }
  else if (bVar8) {
    if (*(int *)(iVar3 + 0x8c) != -1) {
      *(undefined4 *)(iVar9 + 0x23c) = 2;
    }
  }
  else if ((*(uint *)(iVar10 + 0xc) & DAT_83322404) == 0) {
    if ((*(uint *)(iVar10 + 0xc) & DAT_83322408) != 0) {
      iVar10 = 0;
      piVar13 = (int *)(iVar3 + 0x2c);
      do {
        iVar4 = *piVar13;
        if (((iVar4 == 1) || (iVar4 == 2)) || (iVar4 == 3)) {
          uVar11 = 0xadf721a;
          *(undefined4 *)(iVar3 + 0x14) = *(undefined4 *)(iVar3 + 0x18);
          *(undefined4 *)(*(int *)(iVar9 + 0x240) + 4) = 2;
          goto LAB_82d2dee0;
        }
        iVar10 = iVar10 + 1;
        piVar13 = piVar13 + 0xd;
      } while (iVar10 < 4);
    }
  }
  else if (iVar2 == -1) {
    uVar11 = 0xffffffffa1c180e0;
LAB_82d2dee0:
    FUN_827d26f8(DAT_833dfa84,uVar11,3);
  }
  else {
    FUN_827d26f8(DAT_833dfa84,0x3e2ab9ba,3);
    bVar5 = true;
  }
  iVar10 = *(int *)(iVar9 + 0x23c);
  if (iVar2 == iVar10) goto LAB_82d2df38;
  if ((iVar10 == 1) || (iVar10 == 3)) {
    uVar11 = 0x73da6a2a;
LAB_82d2df24:
    FUN_827d26f8(DAT_833dfa84,uVar11,3);
  }
  else if ((iVar10 == 0) || (iVar10 == 2)) {
    uVar11 = 0x7c504b7d;
    goto LAB_82d2df24;
  }
  func_0x82d2d8e8(iVar9);
LAB_82d2df38:
  if ((bVar5) && (*(int *)(iVar9 + 0x23c) != -1)) {
    func_0x82d2d810(iVar9);
    *(undefined4 *)(iVar9 + 0x238) = 3;
  }
  return;
}

