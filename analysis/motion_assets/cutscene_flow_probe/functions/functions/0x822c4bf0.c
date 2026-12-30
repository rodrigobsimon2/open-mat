// rea decompile_all
// name: FUN_822c4bf0
// address: 0x822c4bf0
// body: available
// range: 0x822c4bf0-0x822c4c27 inclusive
// range: 0x822c4c54-0x822c504b inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_822c4bf0(int param_1,undefined4 param_2)

{
  byte bVar1;
  undefined8 uVar2;
  int iVar4;
  longlong lVar3;
  
  switch(param_2) {
  case 0:
    lVar3 = FUN_822c43f8(param_1);
    break;
  case 1:
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      lVar3 = func_0x82ecf7c0();
      lVar3 = (-(ulonglong)(lVar3 != 0) & 3) + 0x2f;
    }
    else {
      lVar3 = func_0x82ecf7c0();
      lVar3 = ((-(ulonglong)(lVar3 != 0) & 0x1e) << 0x20 | -(ulonglong)(lVar3 != 0) & 0x12) + 5;
    }
    break;
  case 2:
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      lVar3 = 0x30;
    }
    else {
      if ((((*(int *)(param_1 + 0xd8) == 10) &&
           ((*(int *)(param_1 + 0xe4) == 8 || (*(int *)(param_1 + 0xe4) == 9)))) ||
          (iVar4 = *(int *)(param_1 + 0xf0), iVar4 == 4)) || ((0x1d < iVar4 && (iVar4 < 0x28)))) {
        bVar1 = 1;
      }
      else {
        bVar1 = 0;
      }
      lVar3 = ((-(ulonglong)bVar1 & 0x1f) << 0x20 | -(ulonglong)bVar1 & 0x13) + 6;
    }
    break;
  case 3:
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      lVar3 = 0x34;
    }
    else {
      lVar3 = 7;
    }
    break;
  case 4:
    lVar3 = 0xe;
    break;
  case 5:
    lVar3 = 0xd;
    break;
  default:
    lVar3 = 0x35;
    break;
  case 7:
    lVar3 = FUN_822c45a8(param_1);
    break;
  case 9:
    uVar2 = func_0x82322688();
    iVar4 = func_0x82b44c08();
    if (iVar4 == 0) {
      if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
        lVar3 = 0x2c;
      }
      else {
        lVar3 = 0x18;
      }
    }
    else if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      lVar3 = 0x2b;
    }
    else {
      if ((((*(int *)(param_1 + 0xd8) != 10) || (*(int *)(param_1 + 0xdc) != 0)) ||
          (*(int *)(param_1 + 0xe4) < 7)) || (9 < *(int *)(param_1 + 0xe4))) {
        iVar4 = *(int *)(param_1 + 0xf0);
        if (((-1 < iVar4) && (iVar4 < 0x13)) && ((iVar4 != -1 && (iVar4 != 4)))) {
          iVar4 = func_0x82ecf7c0();
          if (iVar4 != 0) {
            iVar4 = func_0x82961f88(uVar2);
            return (ulonglong)(iVar4 == 0) + 0x22;
          }
          return 2;
        }
        iVar4 = func_0x82ecf7c0();
        if (iVar4 != 0) {
          iVar4 = func_0x82961f88(uVar2);
          return (ulonglong)(iVar4 == 0) + 0x26;
        }
      }
      lVar3 = 0x10;
    }
    break;
  case 10:
    if (*(int *)(param_1 + 0x160) == 5) {
      if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
        lVar3 = 0x33;
      }
      else if (((*(int *)(param_1 + 0xd8) == 10) &&
               (((iVar4 = *(int *)(param_1 + 0xe4), iVar4 == 7 || (iVar4 == 8)) || (iVar4 == 9))))
              || (((iVar4 = *(int *)(param_1 + 0xf0), iVar4 < 0 || (0x13 < iVar4)) || (iVar4 == 4)))
              ) {
        lVar3 = 0x1b;
      }
      else {
        lVar3 = 0x1a;
      }
    }
    else if (*(int *)(param_1 + 0x164) == 0) {
      if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
        lVar3 = 0x2e;
      }
      else if (((((*(int *)(param_1 + 0xd8) == 10) && (*(int *)(param_1 + 0xdc) == 0)) &&
                (7 < *(int *)(param_1 + 0xe4))) && (*(int *)(param_1 + 0xe4) < 10)) ||
              (((iVar4 = *(int *)(param_1 + 0xf0), iVar4 < 0 || (0x12 < iVar4)) ||
               ((iVar4 == -1 || (iVar4 == 4)))))) {
        lVar3 = 0x14;
      }
      else {
        lVar3 = 4;
      }
    }
    else if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      lVar3 = 0x2d;
    }
    else if (((((*(int *)(param_1 + 0xd8) == 10) && (*(int *)(param_1 + 0xdc) == 0)) &&
              (7 < *(int *)(param_1 + 0xe4))) && (*(int *)(param_1 + 0xe4) < 10)) ||
            (((iVar4 = *(int *)(param_1 + 0xf0), iVar4 < 0 || (0x12 < iVar4)) ||
             ((iVar4 == -1 || (iVar4 == 4)))))) {
      lVar3 = 0x13;
    }
    else {
      lVar3 = 3;
    }
  }
  return lVar3;
}

