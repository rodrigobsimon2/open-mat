// rea decompile_all
// name: FUN_82c20ab8
// address: 0x82c20ab8
// body: available
// range: 0x82c20ab8-0x82c20b67 inclusive
// range: 0x82c20ba8-0x82c20d2b inclusive
// range: 0x82c20e04-0x82c20e4f inclusive
// range: 0x82c20ec0-0x82c20ecf inclusive
// range: 0x82c20f40-0x82c20f4f inclusive
// range: 0x82c20ff4-0x82c21003 inclusive
// range: 0x82c210a8-0x82c211cf inclusive
// range: 0x82c212ec-0x82c213db inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d96417d041fed310064b541ca8c9c697e997a374d8ebd56aaa0fce1d6257860
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony4_probe/seeds.tsv (sha256 8d423f1eca6cef5afd0bb88bebdeff6dcf02e5aaa9c457ad2ab8ec8b87718fb9: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x82c20e2c) */
/* WARNING: Type propagation algorithm not settling */

void FUN_82c20ab8(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int *piVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  undefined8 uVar11;
  int local_218 [6];
  int local_200;
  undefined4 auStack_1fc [127];
  
  uVar11 = FUN_82efc8d0();
  iVar1 = (int)((ulonglong)uVar11 >> 0x20);
  local_218[0] = (int)uVar11;
  iVar10 = 0;
  local_200 = 0;
  local_218[1] = param_3;
  FUN_82efca20(auStack_1fc,0,0x158);
  iVar7 = 0;
  while( true ) {
    iVar7 = *(int *)((int)local_218 + iVar7);
    iVar9 = 0;
    uVar2 = 0;
    if (iVar7 < 0x65) {
      if (iVar7 == 100) {
        uVar2 = 0x67b;
      }
      else {
        switch(iVar7) {
        case 0:
          uVar2 = 0x10;
          break;
        case 1:
          uVar2 = 8;
          break;
        case 2:
          uVar2 = 0x40;
          break;
        case 3:
          uVar2 = 0x20;
          break;
        case 4:
          uVar2 = 2;
          break;
        case 5:
          uVar2 = 1;
          break;
        case 6:
          uVar2 = 0x400;
          break;
        case 7:
          uVar2 = 0x200;
          break;
        case 8:
          iVar9 = 1;
          local_200 = 0x34;
          break;
        case 9:
          iVar9 = 1;
          local_200 = 0x2a;
          break;
        case 10:
          iVar9 = 1;
          local_200 = 0x45;
          break;
        case 0xb:
          iVar9 = 1;
          local_200 = 0x3e;
          break;
        case 0xc:
          iVar9 = 1;
          local_200 = 0x33;
          break;
        case 0xd:
          iVar9 = 1;
          local_200 = 0x29;
          break;
        case 0xe:
          iVar9 = 1;
          local_200 = 0x49;
          break;
        case 0xf:
          iVar9 = 1;
          local_200 = 0x42;
        }
      }
    }
    else if (iVar7 == 0x65) {
      uVar2 = 0x61b;
    }
    else if (iVar7 == 0x66) {
      uVar2 = 0x60;
    }
    uVar8 = 0;
    uVar6 = 0;
    uVar3 = 1;
    uVar4 = 0xfffffffd;
    iVar7 = 0x14;
    do {
      if (((uVar3 & uVar2) != 0) && (uVar4 < 8)) {
        if (uVar4 == 1) {
          uVar8 = uVar8 | 0x10;
          uVar6 = uVar6 | 8;
        }
        else if (uVar4 == 2) {
          uVar8 = uVar8 | 0x20;
          uVar6 = uVar6 | 0x40;
        }
        else if (uVar4 == 3) {
          uVar8 = uVar8 | 0x40;
          uVar6 = uVar6 | 0x20;
        }
        else if ((uVar4 != 4) && (uVar4 != 5)) {
          if (uVar4 == 6) {
            uVar8 = uVar8 | 0x200;
            uVar6 = uVar6 | 0x400;
          }
          else if (uVar4 == 0) {
            uVar8 = uVar8 | 8;
            uVar6 = uVar6 | 0x10;
          }
          else {
            uVar8 = uVar8 | 0x400;
            uVar6 = uVar6 | 0x200;
          }
        }
      }
      iVar7 = iVar7 + -1;
      uVar4 = uVar4 + 1;
      uVar3 = uVar3 << 1 | uVar3 >> 0x1f;
    } while (iVar7 != 0);
    uVar2 = uVar2 & ~uVar8;
    uVar6 = uVar2 | uVar6;
    if ((uVar2 & 1) != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    iVar7 = iVar9;
    if ((uVar2 & 2) != 0) {
      iVar7 = iVar9 + 1;
      auStack_1fc[iVar9 + -1] = 1;
    }
    if ((uVar6 & 8) != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    if ((uVar6 & 0x10) != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    if ((uVar6 & 0x20) != 0) break;
    if ((uVar6 & 0x40) != 0) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    iVar9 = iVar7;
    if ((uVar6 & 0x200) != 0) {
      auStack_1fc[iVar7 + -1] = 9;
      auStack_1fc[iVar7] = 0x2c;
      auStack_1fc[iVar7 + 1] = 0x2d;
      auStack_1fc[iVar7 + 2] = 0x2e;
      auStack_1fc[iVar7 + 3] = 0x2f;
      auStack_1fc[iVar7 + 4] = 0x30;
      iVar9 = iVar7 + 7;
      auStack_1fc[iVar7 + 5] = 0x31;
    }
    iVar7 = iVar9;
    if ((uVar6 & 0x400) != 0) {
      auStack_1fc[iVar9 + -1] = 10;
      auStack_1fc[iVar9] = 0x36;
      auStack_1fc[iVar9 + 1] = 0x37;
      auStack_1fc[iVar9 + 2] = 0x38;
      auStack_1fc[iVar9 + 3] = 0x39;
      auStack_1fc[iVar9 + 4] = 0x3a;
      iVar7 = iVar9 + 7;
      auStack_1fc[iVar9 + 5] = 0x3b;
    }
    if (iVar7 != 0) {
      piVar5 = &local_200;
      do {
        iVar9 = *piVar5;
        if ((-1 < iVar9) && (iVar9 < 0x14)) {
          if (*(int *)(iVar1 + 0x4c) != 0) {
            switch(iVar9) {
            case 3:
              iVar9 = 4;
              break;
            case 4:
              iVar9 = 3;
              break;
            case 5:
              iVar9 = 6;
              break;
            case 6:
              iVar9 = 5;
              break;
            case 7:
              iVar9 = 8;
              break;
            case 8:
              iVar9 = 7;
              break;
            case 9:
              iVar9 = 10;
              break;
            case 10:
              iVar9 = 9;
              break;
            case 0xb:
              iVar9 = 0xc;
              break;
            case 0xc:
              iVar9 = 0xb;
              break;
            case 0xd:
              iVar9 = 0xe;
              break;
            case 0xe:
              iVar9 = 0xd;
              break;
            case 0x29:
              iVar9 = 0x33;
              break;
            case 0x2a:
              iVar9 = 0x34;
              break;
            case 0x33:
              iVar9 = 0x29;
              break;
            case 0x34:
              iVar9 = 0x2a;
              break;
            case 0x3e:
              iVar9 = 0x45;
              break;
            case 0x42:
              iVar9 = 0x49;
              break;
            case 0x45:
              iVar9 = 0x3e;
              break;
            case 0x49:
              iVar9 = 0x42;
            }
          }
          if (iVar10 == 0) {
            *(undefined4 *)((iVar9 + 0x215) * 4 + iVar1) = 0x100000;
          }
          else {
            *(undefined4 *)((iVar9 + 0x26c) * 4 + iVar1) = 0x200000;
          }
        }
        iVar7 = iVar7 + -1;
        piVar5 = piVar5 + 1;
      } while (iVar7 != 0);
    }
    iVar10 = iVar10 + 1;
    iVar7 = iVar10 * 4;
    if (1 < iVar10) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

