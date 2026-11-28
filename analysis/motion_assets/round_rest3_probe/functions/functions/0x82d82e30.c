// rea decompile_all
// name: FUN_82d82e30
// address: 0x82d82e30
// body: available
// range: 0x82d82e30-0x82d82e73 inclusive
// range: 0x82d82f74-0x82d82f9b inclusive
// range: 0x82d83078-0x82d8321f inclusive
// range: 0x82d8329c-0x82d83353 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82d82e30(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  uint uVar8;
  longlong lVar7;
  uint uVar9;
  ulonglong uVar10;
  
  iVar2 = FUN_82efc90c();
  bVar1 = *(byte *)(iVar2 + 2);
  uVar10 = 0xffffffffffffffff;
  uVar9 = 0x2a;
  uVar4 = 0x2a;
  switch(bVar1) {
  case 0x31:
  case 0x4a:
    uVar9 = 6;
    break;
  case 0x32:
  case 0x4b:
    uVar9 = 7;
    break;
  case 0x33:
  case 0x4c:
    uVar9 = 0;
    break;
  case 0x34:
  case 0x4d:
    uVar9 = 1;
    break;
  case 0x35:
  case 0x4e:
    uVar9 = 2;
    break;
  case 0x36:
  case 0x4f:
    uVar9 = 3;
    break;
  case 0x37:
  case 0x50:
    uVar9 = 4;
    break;
  case 0x38:
  case 0x51:
    uVar9 = 5;
    break;
  case 0x41:
    uVar9 = 0xe;
    break;
  case 0x42:
    uVar9 = 0xf;
    break;
  case 0x43:
    uVar9 = 8;
    break;
  case 0x44:
    uVar9 = 9;
    break;
  case 0x45:
    uVar9 = 10;
    break;
  case 0x46:
    uVar9 = 0xb;
    break;
  case 0x47:
    uVar9 = 0xc;
    break;
  case 0x48:
    uVar9 = 0xd;
  }
  switch(*(char *)(iVar2 + 3)) {
  case '1':
    uVar4 = 0x16;
    break;
  case '2':
    uVar4 = 0x17;
    break;
  case '3':
    uVar4 = 0x10;
    break;
  case '4':
    uVar4 = 0x11;
    break;
  case '5':
    uVar4 = 0x12;
    break;
  case '6':
    uVar4 = 0x13;
    break;
  case '7':
    uVar4 = 0x14;
    break;
  case '8':
    uVar4 = 0x15;
    break;
  case 'A':
    uVar4 = 0x1e;
    break;
  case 'B':
    uVar4 = 0x1f;
    break;
  case 'C':
    uVar4 = 0x18;
    break;
  case 'D':
    uVar4 = 0x19;
    break;
  case 'E':
    uVar4 = 0x1a;
    break;
  case 'F':
    uVar4 = 0x1b;
    break;
  case 'G':
    uVar4 = 0x1c;
    break;
  case 'H':
    uVar4 = 0x1d;
  }
  uVar8 = (uint)*(byte *)(iVar2 + 1);
  uVar5 = 0;
  if (uVar8 - 0x31 < 5) {
    if (uVar8 == 0x32) {
      uVar5 = 0x400000;
    }
    else if (uVar8 == 0x33) {
      uVar5 = 0x100000;
    }
    else if (uVar8 == 0x34) {
      uVar5 = 0x80000;
    }
    else if (uVar8 == 0x31) {
      uVar5 = 0x800000;
    }
    else {
      uVar5 = 0xc00000;
    }
  }
  if ((bVar1 == 0x39) || ((0x49 < bVar1 && (bVar1 < 0x52)))) {
    uVar5 = uVar5 | 0x200000;
  }
  if (*(char *)(iVar2 + 3) == '9') {
    uVar5 = uVar5 | 0x40000;
  }
  uVar8 = (uint)*(byte *)(iVar2 + 4);
  if (uVar8 - 0x31 < 8) {
    if (uVar8 == 0x32) {
      uVar5 = uVar5 | 0x1000000;
    }
    else if (uVar8 == 0x33) {
      uVar5 = uVar5 | 0x8000000;
    }
    else if (uVar8 == 0x34) {
      uVar5 = uVar5 | 0x4000000;
    }
    else if (uVar8 == 0x35) {
      uVar5 = uVar5 | 0x10000000;
    }
    else if (uVar8 == 0x36) {
      uVar5 = uVar5 | 0x40000000;
    }
    else if (uVar8 == 0x37) {
      uVar5 = uVar5 | 0x20000000;
    }
    else if (uVar8 == 0x31) {
      uVar5 = uVar5 | 0x2000000;
    }
    else {
      uVar5 = uVar5 | 0x80000000;
    }
  }
  puVar6 = (uint *)&UNK_821504e8;
  do {
    if ((int)uVar10 != -1) break;
    uVar8 = puVar6[1];
    if ((((uVar8 == 0) || ((uVar8 & ~uVar5) != 0)) && (uVar8 != 0xd80000)) &&
       ((uVar8 != 0 || ((uVar5 & 0xd80000) != 0)))) goto LAB_82d832a0;
    uVar8 = puVar6[2];
    if (((int)uVar8 < 0) || (0xf < (int)uVar8)) {
      if (((int)uVar8 < 0x10) || (0x1f < (int)uVar8)) {
        if ((0x1f < (int)uVar8) && ((int)uVar8 < 0x2a)) {
          switch(uVar8) {
          case 0x20:
            uVar8 = uVar5 & 0x8000000;
            break;
          case 0x21:
            uVar8 = uVar5 & 0x4000000;
            break;
          case 0x22:
            uVar8 = uVar5 & 0x2000000;
            break;
          case 0x23:
            uVar8 = uVar5 & 0x1000000;
            break;
          case 0x24:
            uVar8 = uVar5 & 0x10000000;
            break;
          case 0x25:
            uVar8 = uVar5 & 0x40000000;
            break;
          case 0x26:
            uVar8 = uVar5 & 0x20000000;
            break;
          case 0x27:
            uVar8 = uVar5 & 0x80000000;
            break;
          case 0x28:
            uVar8 = uVar5 & 0x200000;
            break;
          case 0x29:
            uVar8 = uVar5 & 0x40000;
            break;
          default:
            goto LAB_82d832a0;
          }
          if (uVar8 != 0) goto LAB_82d8329c;
        }
      }
      else if (uVar8 == uVar4) goto LAB_82d8329c;
    }
    else {
      if (uVar8 != uVar9) goto LAB_82d832a0;
LAB_82d8329c:
      uVar10 = (ulonglong)*puVar6;
    }
LAB_82d832a0:
    puVar6 = puVar6 + 3;
  } while ((int)puVar6 < -0x7deaf434);
  iVar3 = func_0x82d71a10(uVar10,0xd80000);
  if (((iVar3 != 0) && (uVar9 < 7)) && (uVar9 != 1)) {
    if (uVar9 == 2) {
      lVar7 = 0xf0;
    }
    else {
      if (uVar9 == 3) goto LAB_82d8330c;
      if (uVar9 == 4) {
        lVar7 = 0x78;
      }
      else {
        if (uVar9 == 5) goto LAB_82d8330c;
        if (uVar9 == 0) {
          lVar7 = 0x3c;
        }
        else {
          lVar7 = 0xb4;
        }
      }
    }
    uVar10 = lVar7 + uVar10;
  }
LAB_82d8330c:
  if (((*(char *)(iVar2 + 2) == 'I') && (iVar2 = func_0x82d726f8(uVar10,0xd80000), iVar2 != 0)) &&
     (iVar2 = func_0x82d71c78(uVar10,0xd80000), iVar2 == 0)) {
    lVar7 = func_0x82d70fb0(uVar10);
    uVar10 = lVar7 + 0x460;
  }
  return uVar10;
}

