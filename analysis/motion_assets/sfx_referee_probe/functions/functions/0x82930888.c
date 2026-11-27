// rea decompile_all
// name: FUN_82930888
// address: 0x82930888
// body: available
// range: 0x82930888-0x82930bcf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82930888(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar1 = FUN_82efc90c();
  iVar3 = *(int *)(iVar1 + 0xc);
  if (5 < iVar3 - 600U) {
    return;
  }
  if (iVar3 == 0x259) {
    if (DAT_83574a00 != 0) {
      iVar3 = func_0x82ee8db0(DAT_83574a00,*(undefined4 *)(iVar1 + 0x24));
      if (iVar3 == 0) {
        return;
      }
      *(undefined4 *)(iVar1 + 0x24) = 0xffffffff;
    }
    iVar3 = func_0x82ee8de0(DAT_83574a00,0xffffffffffffffff);
    if (iVar3 != 0) {
      *(undefined4 *)(iVar1 + 0x24) = 0xffffffff;
      *(undefined4 *)(iVar1 + 8) = 0x1c;
      *(undefined4 *)(iVar1 + 0xc) = 10000;
      if (DAT_83574a00 == 0) {
        return;
      }
      func_0x82eea1d0();
      return;
    }
    *(undefined4 *)(iVar1 + 0xc) = 0x25a;
    return;
  }
  if (iVar3 == 0x25a) {
    if (*(int **)(iVar1 + 0x2c) == (int *)0x0) {
      *(undefined4 *)(iVar1 + 0x24) = 0xffffffff;
      *(undefined4 *)(iVar1 + 8) = 0x1c;
      *(undefined4 *)(iVar1 + 0xc) = 10000;
      if (DAT_83574a00 == 0) {
        return;
      }
      func_0x82eea1d0();
      return;
    }
    iVar3 = (**(code **)(**(int **)(iVar1 + 0x2c) + 4))();
    if (iVar3 != 0) {
      if (DAT_83574a00 != 0) {
        func_0x82eea270();
      }
      *(undefined4 *)(iVar1 + 0xc) = 0x25b;
      return;
    }
    *(undefined4 *)(iVar1 + 8) = 0x1c;
    *(undefined4 *)(iVar1 + 0xc) = 10000;
    *(undefined4 *)(iVar1 + 0x24) = 0xffffffff;
    if (DAT_83574a00 == 0) {
      return;
    }
    func_0x82eea1d0();
    return;
  }
  if (iVar3 == 0x25b) {
    if (*(int *)(iVar1 + 0x2c) != 0) {
      iVar3 = func_0x8281bff8();
      if (iVar3 == 0) {
        return;
      }
      if (DAT_83574a00 != 0) {
        func_0x82eea348();
      }
      if (*(int *)(*(int *)(iVar1 + 0x2c) + 0x10) == 0) {
        *(undefined4 *)(iVar1 + 0xc) = 0x25c;
        if (*(int *)(iVar1 + 0x44) == 0) {
          return;
        }
        if (DAT_83444460 != 0) {
          uVar2 = func_0x8280bb20();
          *(undefined4 *)(*(int *)(iVar1 + 0x44) + 0x58) = uVar2;
          return;
        }
        *(undefined4 *)(*(int *)(iVar1 + 0x44) + 0x58) = 0;
        return;
      }
LAB_82930b64:
      *(undefined4 *)(iVar1 + 8) = 0x1c;
      *(undefined4 *)(iVar1 + 0xc) = 10000;
      *(undefined4 *)(iVar1 + 0x24) = 0xffffffff;
      if (DAT_83574a00 == 0) {
        return;
      }
      func_0x82eea1d0();
      return;
    }
  }
  else if (iVar3 == 0x25c) {
    if ((*(int **)(iVar1 + 0x44) != (int *)0x0) &&
       (iVar3 = (**(code **)(**(int **)(iVar1 + 0x44) + 4))(), iVar3 != 0)) {
      if (DAT_83574a00 != 0) {
        func_0x82eea270();
      }
      *(undefined4 *)(iVar1 + 0xc) = 0x25d;
      return;
    }
  }
  else {
    if (iVar3 == 600) {
      if (DAT_83574a00 == 0) {
        return;
      }
      uVar2 = func_0x82ee8d30(DAT_83574a00,0x2ba5,DAT_8333a048 & 0xff,0);
      *(undefined4 *)(iVar1 + 0x24) = uVar2;
      *(undefined4 *)(iVar1 + 0xc) = 0x259;
      return;
    }
    if (*(int *)(iVar1 + 0x44) != 0) {
      iVar3 = func_0x8281bff8();
      if (iVar3 == 0) {
        return;
      }
      if (DAT_83574a00 != 0) {
        func_0x82eea348();
      }
      if (*(int *)(*(int *)(iVar1 + 0x44) + 0x20) == 0) {
        if (*(int *)(*(int *)(iVar1 + 0x44) + 0x10) == 0) {
          *(undefined4 *)(iVar1 + 8) = 8;
          *(undefined4 *)(iVar1 + 0xc) = 700;
          return;
        }
        *(undefined4 *)(iVar1 + 8) = 7;
        *(undefined4 *)(iVar1 + 0xc) = 900;
        return;
      }
      goto LAB_82930b64;
    }
  }
  *(undefined4 *)(iVar1 + 8) = 0x1c;
  *(undefined4 *)(iVar1 + 0xc) = 10000;
  *(undefined4 *)(iVar1 + 0x24) = 0xffffffff;
  if (DAT_83574a00 != 0) {
    func_0x82eea1d0();
  }
  return;
}

