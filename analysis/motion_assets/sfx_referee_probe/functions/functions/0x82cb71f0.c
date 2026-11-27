// rea decompile_all
// name: FUN_82cb71f0
// address: 0x82cb71f0
// body: available
// range: 0x82cb71f0-0x82cb7467 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cb71f0(void)

{
  int iVar2;
  int iVar3;
  longlong lVar1;
  undefined8 uVar4;
  
  iVar2 = FUN_82efc908();
  iVar3 = *(int *)(iVar2 + 0x74e0);
  if (iVar3 - 2U < 6) {
    if (iVar3 == 2) {
      iVar3 = *(int *)(iVar2 + 0x775c);
      if ((((iVar3 != 2) && (iVar3 != 3)) && (iVar3 != 7)) && (iVar3 != 8)) {
        func_0x82c4fd70(*(undefined4 *)(iVar2 + 0x77d0),6);
        *(undefined4 *)(iVar2 + 0x76d8) = 1;
        return;
      }
      func_0x82c4fd70(*(undefined4 *)(iVar2 + 0x77d0),7);
      *(undefined4 *)(iVar2 + 0x76d8) = 1;
      return;
    }
    if (((iVar3 == 3) || (iVar3 == 4)) || ((iVar3 == 5 || (iVar3 == 6)))) {
      if (*(int *)(iVar2 + 0x7694) == 0) {
        *(undefined4 *)(iVar2 + 0x7694) = 1;
        iVar3 = func_0x82b48070(DAT_83574a08);
        if (iVar3 != 0) {
          iVar3 = *(int *)(iVar2 + 0x775c);
          if (((iVar3 == 2) || (iVar3 == 3)) || ((iVar3 == 7 || (uVar4 = 4, iVar3 == 8)))) {
            uVar4 = 5;
          }
          func_0x82c4fd70(*(undefined4 *)(iVar2 + 0x77d0),uVar4);
        }
        lVar1 = func_0x82b33760();
        if (DAT_83541ebc == '\x02') {
          func_0x82b39c68(lVar1);
          *(undefined4 *)(iVar2 + 0x76d8) = 1;
          return;
        }
        if (DAT_83541ebc == '\x04') {
          if (DAT_83541eba != 0x194) {
            func_0x82b338a8(lVar1);
            func_0x82b39cf0(lVar1);
            if (lVar1 + 0x80 != 0) {
              func_0x82cce678(lVar1 + 0x80,DAT_83541eac);
              *(undefined4 *)(iVar2 + 0x76d8) = 1;
              return;
            }
          }
        }
        else if (DAT_83541ebc == '\x05') {
          func_0x82b338a8();
          func_0x82b39f30(lVar1);
          uVar4 = func_0x82babc18();
          func_0x82babd08(uVar4,8);
          *(undefined4 *)(iVar2 + 0x76d8) = 1;
          return;
        }
      }
    }
    else {
      FUN_827d26f8(DAT_833dfa84,0xffffffffc3fc8305,3);
      iVar3 = func_0x822c2840(*(undefined4 *)(iVar2 + 0x7518));
      if (((iVar3 == 0) || (*(short *)(iVar3 + 2) != 5)) &&
         ((iVar3 = func_0x822c2840(*(undefined4 *)(iVar2 + 0x751c)), iVar3 == 0 ||
          (*(short *)(iVar3 + 2) != 5)))) {
        iVar3 = func_0x822c2840(*(undefined4 *)(iVar2 + 0x7518));
        if (((iVar3 == 0) || ((*(short *)(iVar3 + 2) != 8 && (*(short *)(iVar3 + 2) != 9)))) &&
           ((iVar3 = func_0x822c2840(*(undefined4 *)(iVar2 + 0x751c)), iVar3 == 0 ||
            ((*(short *)(iVar3 + 2) != 8 && (*(short *)(iVar3 + 2) != 9)))))) {
          func_0x82c4fd70(*(undefined4 *)(iVar2 + 0x77d0),10);
          *(undefined4 *)(iVar2 + 0x76d8) = 1;
          return;
        }
        func_0x82c4fd70(*(undefined4 *)(iVar2 + 0x77d0),9);
        *(undefined4 *)(iVar2 + 0x76d8) = 1;
        return;
      }
      func_0x82c4fd70(*(undefined4 *)(iVar2 + 0x77d0),8);
    }
  }
  *(undefined4 *)(iVar2 + 0x76d8) = 1;
  return;
}

