// rea decompile_all
// name: FUN_8222db60
// address: 0x8222db60
// body: available
// range: 0x8222db60-0x8222de87 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_8222db60(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  bool bVar4;
  int iVar6;
  undefined8 uVar5;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  undefined4 *puVar10;
  longlong lVar11;
  int *piVar12;
  undefined4 *puVar13;
  
  iVar6 = FUN_82efc8f8();
  uVar5 = func_0x822d42a8();
  iVar9 = *(int *)(iVar6 + 0x170);
  iVar7 = func_0x822d4470(uVar5,1);
  if (iVar7 == 0) {
    if ((*(int *)(iVar6 + 0x10c) < 1) || (iVar9 != 0)) {
      if (*(int *)(iVar6 + 0x110) != -1) {
        *(undefined4 *)(iVar6 + 0x110) = 0xffffffff;
        if (*(int *)(iVar6 + 0x158) == 2) {
          func_0x8222ce88(iVar6,*(undefined4 *)(iVar6 + 0x140));
          return 0;
        }
        DAT_83574990 = 0;
        DAT_83574998 = 0;
        func_0x82b32790(DAT_8344a8b8,1);
        func_0x82b32748(DAT_8344a8b8,1);
        func_0x82b32810(DAT_8344a8b8,1);
        DAT_8333a0b0 = 1;
      }
      return 0;
    }
    if (*(int *)(iVar6 + 0x110) == -1) {
      DAT_83574998 = 1;
    }
    iVar9 = *(int *)(iVar6 + 0xc);
    puVar13 = (undefined4 *)(iVar6 + 0xc);
    if (((iVar9 == 0xc) || (iVar9 == 0xd)) && (iVar9 != *(int *)(iVar6 + 0x110))) {
      func_0x82b33760();
      func_0x82b3b290();
    }
    *(undefined4 *)(iVar6 + 0x110) = *puVar13;
    *(undefined4 *)(iVar6 + 0x114) = 0;
    *(undefined4 *)(iVar6 + 0x118) = 0;
    *(undefined4 *)(iVar6 + 0x120) = *(undefined4 *)(iVar6 + 0x14);
    *(undefined4 *)(iVar6 + 0x11c) = *(undefined4 *)(iVar6 + 0x10);
    if (*(uint *)(DAT_833c80b4 + 0x18) < 0x32) {
      uVar8 = 0;
    }
    else {
      uVar8 = *(undefined4 *)(*(int *)(DAT_833c80b4 + 0x1c) + 0xc4);
    }
    func_0x822d5770(uVar5,1,*(undefined4 *)(iVar6 + 0x110),uVar8,1,0);
    iVar9 = 0;
    lVar11 = (ulonglong)*(uint *)(iVar6 + 0x10c) - 1;
    *(int *)(iVar6 + 0x10c) = (int)lVar11;
    if (lVar11 < 1) {
      return 1;
    }
    puVar10 = (undefined4 *)(iVar6 + 0x1c);
    do {
      uVar8 = *puVar10;
      iVar9 = iVar9 + 1;
      uVar1 = puVar10[2];
      uVar2 = puVar10[3];
      uVar3 = puVar10[1];
      puVar10 = puVar10 + 4;
      *puVar13 = uVar8;
      puVar13[2] = uVar1;
      puVar13[3] = uVar2;
      puVar13[1] = uVar3;
      puVar13 = puVar13 + 4;
    } while (iVar9 < *(int *)(iVar6 + 0x10c));
    return 1;
  }
  bVar4 = false;
  iVar7 = func_0x8279f778(DAT_8333a048);
  if (((*(uint *)(iVar7 + 0xc) & DAT_83322404) == 0) && ((*(uint *)(iVar7 + 0xc) & 0x100) == 0)) {
    if (iVar9 == 0) goto LAB_8222dc60;
  }
  else {
    bVar4 = true;
    FUN_827d26f8(DAT_833dfa84,0x3e2ab9ba,3);
  }
  func_0x822d4508(uVar5,1);
  iVar9 = DAT_833dfa84;
  if (DAT_833dfa84 != 0) {
    piVar12 = (int *)(iVar6 + 0x114);
    lVar11 = 2;
    do {
      if (*piVar12 != 0) {
        FUN_827d2818(iVar9);
        *piVar12 = 0;
      }
      lVar11 = lVar11 + -1;
      piVar12 = piVar12 + 1;
    } while (lVar11 != 0);
  }
  if ((*(int *)(iVar6 + 0xc) == 0xc) || (*(int *)(iVar6 + 0xc) == 0xd)) {
    func_0x82b33760();
    func_0x82b33c68();
  }
  if (bVar4) {
    *(undefined4 *)(iVar6 + 0x10c) = 0;
    *(undefined4 *)(iVar6 + 0x124) = 1;
  }
LAB_8222dc60:
  if (((*(int *)(iVar6 + 0x124) == 0) &&
      (iVar7 = func_0x822d4470(uVar5,1), iVar9 = DAT_833dfa84, iVar7 != 0)) && (DAT_833dfa84 != 0))
  {
    piVar12 = (int *)(iVar6 + 0x114);
    lVar11 = 2;
    do {
      if ((*piVar12 == 0) && (piVar12[2] != 0)) {
        iVar6 = FUN_827d26f8(iVar9,piVar12[2],3);
        *piVar12 = iVar6;
      }
      lVar11 = lVar11 + -1;
      piVar12 = piVar12 + 1;
    } while (lVar11 != 0);
    return 1;
  }
  return 1;
}

