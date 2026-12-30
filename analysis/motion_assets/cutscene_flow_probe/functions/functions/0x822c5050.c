// rea decompile_all
// name: FUN_822c5050
// address: 0x822c5050
// body: available
// range: 0x822c5050-0x822c508f inclusive
// range: 0x822c5194-0x822c5377 inclusive
// range: 0x822c53a4-0x822c5a1f inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_822c5050(int param_1,undefined2 param_2)

{
  ulonglong uVar1;
  ulonglong uVar2;
  longlong lVar3;
  int iVar5;
  undefined8 uVar4;
  uint uVar6;
  bool bVar7;
  
  uVar1 = 0xffffffffffffffff;
  switch(param_2) {
  case 0:
    uVar1 = 0;
    break;
  case 1:
    uVar1 = func_0x822c4af8(param_1);
    break;
  case 2:
    uVar2 = func_0x82ecf7e8(0x16,0);
    uVar1 = (ulonglong)*(uint *)(param_1 + 0x5c);
    if ((uVar2 + ((uVar2 & 0xffffffff) / 100) * -100 & 0xffffffff) <
        ((ulonglong)(*(uint *)(param_1 + 0x44) >> 0xc) & 0x7f)) {
      return (ulonglong)(*(uint *)(param_1 + 0x5c) >> 0x16);
    }
    goto LAB_822c599c;
  case 3:
    uVar2 = func_0x82ecf7e8(0x16,0);
    uVar1 = (ulonglong)*(uint *)(param_1 + 0x20);
    if ((uVar2 + ((uVar2 & 0xffffffff) / 100) * -100 & 0xffffffff) <
        ((ulonglong)(*(uint *)(param_1 + 8) >> 0xc) & 0x7f)) {
      return (ulonglong)(*(uint *)(param_1 + 0x20) >> 0x16);
    }
    goto LAB_822c599c;
  case 4:
  case 0x3f:
    uVar6 = *(uint *)(param_1 + 0xf0);
    if (((-1 < (int)uVar6) && ((int)uVar6 < 0x13)) && (uVar6 != 0xffffffff)) {
      return (ulonglong)uVar6;
    }
  default:
switchD_822c508c_caseD_3e:
    uVar1 = 0xffffffffffffffff;
    break;
  case 5:
    uVar6 = *(uint *)(param_1 + 0xa4);
    if ((499 < (int)uVar6) && ((int)uVar6 < 0x1fb)) {
      return (ulonglong)uVar6 - 500;
    }
    goto switchD_822c508c_caseD_3e;
  case 6:
    uVar1 = FUN_822c1e08(param_1);
    break;
  case 7:
    uVar1 = FUN_822c3558(param_1);
    break;
  case 8:
    uVar1 = ((ulonglong)(*(uint *)(param_1 + 0x58) >> 7) & 0xff) + 100;
    break;
  case 9:
    uVar1 = (ulonglong)(*(uint *)(param_1 + 0x1c) >> 7) & 0xff;
    break;
  case 10:
    lVar3 = func_0x82ecf7c0();
    uVar1 = -(ulonglong)(lVar3 == 0);
    break;
  case 0xb:
    uVar1 = func_0x822c2188(param_1,1);
    break;
  case 0xc:
    uVar1 = func_0x822c2188(param_1,0);
    break;
  case 0xd:
    if (((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) ||
       (iVar5 = func_0x82b44c08(0xffffffffffffffff), iVar5 == 0)) {
      uVar4 = func_0x82322688();
      iVar5 = func_0x82ecf7c0();
      if ((iVar5 != 0) && (iVar5 = func_0x82961f88(uVar4), iVar5 != 0))
      goto switchD_822c508c_caseD_3e;
    }
    switch(*(undefined4 *)(param_1 + 0x118)) {
    case 0:
      uVar1 = 0x6d;
      break;
    case 1:
      uVar1 = 0x70;
      break;
    case 2:
      uVar1 = 0x6e;
      break;
    case 3:
      uVar1 = 0x71;
      break;
    case 4:
      uVar1 = 0x6f;
      break;
    default:
      bVar7 = *(float *)(param_1 + 0x140) < 0.5;
      uVar1 = 0;
      uVar6 = (uint)bVar7;
      if (*(float *)(param_1 + 0x144) < 0.5) {
        uVar1 = 2;
        uVar6 = uVar6 + 1;
      }
      if (*(float *)(param_1 + 0x148) < 0.5) {
        uVar1 = uVar1 | 4;
        uVar6 = uVar6 + 1;
      }
      if (*(float *)(param_1 + 0x14c) < 0.5) {
        uVar1 = uVar1 | 8;
        uVar6 = uVar6 + 1;
      }
      if (*(float *)(param_1 + 0x150) < 0.5) {
        uVar1 = uVar1 | 0x10;
        uVar6 = uVar6 + 1;
      }
      if (uVar6 == 0) {
LAB_822c5518:
        if (*(float *)(param_1 + 0xfc) < *(float *)(param_1 + 0x128)) {
          if (*(float *)(param_1 + 0xf8) < *(float *)(param_1 + 0x128)) {
            return ((ulonglong)(*(uint *)(param_1 + 0x5c) >> 10) & 1) + 100;
          }
          return ((ulonglong)(*(uint *)(param_1 + 0x5c) >> 10) & 1 | 2) + 100;
        }
LAB_822c5554:
        uVar1 = 8;
      }
      else {
        if (((uVar1 & 2) != 0) && ((uVar1 & 4) != 0)) {
          uVar6 = uVar6 - 1;
        }
        if (((uVar1 & 8) != 0) && ((uVar1 & 0x10) != 0)) {
          uVar6 = uVar6 - 1;
        }
        if (1 < (int)uVar6) goto LAB_822c5554;
        if (bVar7) {
          return 0x68;
        }
        if ((uVar1 & 6) != 0) {
          return 0x69;
        }
        if ((uVar1 & 0x18) == 0) goto LAB_822c5518;
        uVar1 = func_0x82ecf7e8(0x16,0);
        uVar1 = uVar1 & 1 | 6;
      }
      uVar1 = uVar1 + 100;
      break;
    case 6:
      uVar1 = 0x72;
      break;
    case 9:
      uVar1 = 0x73;
      break;
    case 10:
      uVar1 = 0x74;
    }
    break;
  case 0xe:
    uVar1 = FUN_822c3628(param_1,0);
    break;
  case 0xf:
    uVar1 = func_0x82ecf7e8(0x16,0);
    if (*(float *)(param_1 + 0xfc) < *(float *)(param_1 + 0x128)) {
      uVar1 = ((ulonglong)(*(float *)(param_1 + 0x128) <= *(float *)(param_1 + 0xf8)) + 0x32) * 2 +
              (uVar1 & 1);
    }
    else {
      uVar1 = (uVar1 & 1) + 0x68;
    }
    break;
  case 0x10:
    uVar1 = func_0x82ecf7e8(0x16,0);
    if (*(float *)(param_1 + 0xfc) < *(float *)(param_1 + 0x124)) {
      uVar1 = (ulonglong)(*(float *)(param_1 + 0x124) <= *(float *)(param_1 + 0xf8)) * 2 +
              (uVar1 & 1);
    }
    else {
      uVar1 = (uVar1 & 1) + 4;
    }
    break;
  case 0x11:
    uVar1 = FUN_822c2230(param_1);
    break;
  case 0x12:
    if (*(int *)(param_1 + 0x1b0) == 0) {
      uVar1 = FUN_822c38f8(param_1,0,1,*(undefined4 *)(param_1 + 0x1b4));
      *(undefined4 *)(param_1 + 0x1b4) = 0;
      *(uint *)(param_1 + 0x1b0) = ((int)uVar1 >> 0x1f) + (uint)(199 < uVar1);
    }
    break;
  case 0x13:
    if (*(int *)(param_1 + 0x1b0) == 0) {
      uVar1 = FUN_822c38f8(param_1,1,0,*(undefined4 *)(param_1 + 0x1b4));
      *(undefined4 *)(param_1 + 0x1b4) = 0;
      *(uint *)(param_1 + 0x1b0) = ((int)uVar1 >> 0x1f) + (uint)(199 < uVar1);
    }
    break;
  case 0x14:
    if ((*(int *)(param_1 + 0x168) == 0) && (*(int *)(param_1 + 0x170) < *(int *)(param_1 + 0x174)))
    {
      return 0xffffffffffffffff;
    }
    if ((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) {
      if (-1 < (int)*(uint *)(param_1 + 0x1b8)) {
        return (ulonglong)*(uint *)(param_1 + 0x1b8);
      }
      uVar1 = FUN_822c3b40(param_1,1);
      return uVar1;
    }
    if (*(int *)(param_1 + 0x1b8) < 0) {
      uVar1 = FUN_822c3b40(param_1,1);
      return uVar1;
    }
    goto switchD_822c508c_caseD_3e;
  case 0x15:
    uVar1 = FUN_822c3c20(param_1);
    break;
  case 0x16:
    uVar1 = FUN_822c3e48(param_1);
    break;
  case 0x17:
    uVar1 = (ulonglong)*(uint *)(param_1 + 0x158);
    break;
  case 0x18:
    uVar1 = (ulonglong)*(uint *)(param_1 + 0x158) + 2;
    break;
  case 0x19:
    uVar1 = func_0x82ecf7e8(0,0x14);
    uVar1 = uVar1 - (((uVar1 & 0xffffffff) / 0xc) * 0xc & 0xfffffffc);
    *(int *)(param_1 + 0x1bc) = (int)uVar1;
    break;
  case 0x1a:
    uVar1 = FUN_822c2338(param_1,0);
    break;
  case 0x1b:
    uVar1 = FUN_822c3f88(param_1);
    break;
  case 0x1c:
    uVar1 = FUN_822c4128(param_1,1);
    break;
  case 0x1d:
    uVar1 = FUN_822c41d0(param_1,1);
    break;
  case 0x1e:
    uVar1 = FUN_822c4260(param_1,1);
    break;
  case 0x1f:
    uVar1 = FUN_822c4128(param_1,0);
    break;
  case 0x20:
    uVar1 = FUN_822c41d0(param_1,0);
    break;
  case 0x21:
    uVar1 = FUN_822c4260(param_1,0);
    break;
  case 0x22:
    uVar1 = (-(ulonglong)(*(int *)(param_1 + 0x90) != 0) & 100) +
            (ulonglong)*(uint *)(param_1 + 0x8c);
    break;
  case 0x23:
    uVar1 = (-(ulonglong)(*(int *)(param_1 + 0x90) != 0) & 100) +
            (ulonglong)*(uint *)(param_1 + 0x8c) + 0x32;
    break;
  case 0x24:
    uVar1 = (ulonglong)(*(int *)(param_1 + 0x15c) == 0) + 1;
    break;
  case 0x25:
    uVar1 = (ulonglong)(*(int *)(param_1 + 0x15c) == 1) + 0x65;
    break;
  case 0x26:
    uVar1 = func_0x822c3500(param_1,1);
    break;
  case 0x27:
    uVar1 = func_0x822c3500(param_1,0);
    break;
  case 0x28:
    uVar1 = (ulonglong)*(uint *)(param_1 + 0xc);
    if ((DAT_8357490c & 0x400) != 0) {
      return (ulonglong)(*(uint *)(param_1 + 0xc) >> 0xc) & 0x3ff;
    }
    goto LAB_822c58e8;
  case 0x29:
    uVar1 = (ulonglong)*(uint *)(param_1 + 0x48);
    if ((DAT_8357490c & 0x400) != 0) {
      return (ulonglong)(*(uint *)(param_1 + 0x48) >> 0xc) & 0x3ff;
    }
    goto LAB_822c58e8;
  case 0x2a:
    uVar1 = (ulonglong)(*(uint *)(param_1 + 0xc) >> 2) & 0x3ff;
    break;
  case 0x2b:
    uVar1 = (ulonglong)(*(uint *)(param_1 + 0x48) >> 2) & 0x3ff;
    break;
  case 0x2c:
    uVar1 = (ulonglong)*(uint *)(param_1 + 0x10);
LAB_822c58e8:
    uVar1 = uVar1 >> 0x16;
    break;
  case 0x2d:
    uVar1 = (ulonglong)(*(uint *)(param_1 + 0x4c) >> 0x16);
    break;
  case 0x2e:
    uVar1 = FUN_822c2408(param_1);
    break;
  case 0x2f:
    uVar1 = (ulonglong)(*(uint *)(param_1 + 0x60) >> 0x19);
    break;
  case 0x30:
    uVar1 = (ulonglong)(*(uint *)(param_1 + 0x24) >> 0x19);
    break;
  case 0x31:
    uVar1 = (ulonglong)(*(uint *)(param_1 + 0x4c) >> 8) & 0x3ff;
    break;
  case 0x32:
    uVar1 = (ulonglong)(*(uint *)(param_1 + 0x10) >> 8) & 0x3ff;
    break;
  case 0x33:
    uVar1 = (ulonglong)(*(uint *)(param_1 + 0x60) >> 1) & 0x3ff;
    break;
  case 0x34:
    uVar1 = (ulonglong)(*(uint *)(param_1 + 0x24) >> 1) & 0x3ff;
    break;
  case 0x35:
    if (*(int *)(param_1 + 0xcc) == 0) {
      uVar1 = (ulonglong)(*(uint *)(param_1 + 100) >> 0x16);
    }
    else {
      uVar1 = (ulonglong)(*(uint *)(param_1 + 0x74) >> 0x16);
    }
    break;
  case 0x36:
    if (*(int *)(param_1 + 0xcc) == 0) {
      uVar1 = (ulonglong)(*(uint *)(param_1 + 0x28) >> 0x16);
    }
    else {
      uVar1 = (ulonglong)(*(uint *)(param_1 + 0x38) >> 0x16);
    }
    break;
  case 0x37:
    uVar1 = (ulonglong)*(uint *)(param_1 + 100);
LAB_822c599c:
    uVar1 = uVar1 >> 0xc & 0x3ff;
    break;
  case 0x38:
    uVar1 = (ulonglong)(*(uint *)(param_1 + 0x28) >> 0xc) & 0x3ff;
    break;
  case 0x39:
    uVar1 = FUN_822c2450(param_1,1);
    break;
  case 0x3a:
    uVar1 = FUN_822c2450(param_1,0);
    break;
  case 0x3b:
    uVar1 = FUN_822c24f8(param_1);
    break;
  case 0x3c:
    uVar1 = func_0x822c42b0(param_1);
    break;
  case 0x3d:
    uVar1 = func_0x822c2598(param_1);
    break;
  case 0x40:
    uVar1 = func_0x82ecf7e8(0x16,0);
    uVar1 = uVar1 + ((uVar1 & 0xffffffff) / 3) * -3;
  }
  return uVar1;
}

