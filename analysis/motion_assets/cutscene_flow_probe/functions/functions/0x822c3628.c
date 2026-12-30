// rea decompile_all
// name: FUN_822c3628
// address: 0x822c3628
// body: available
// range: 0x822c3628-0x822c36e7 inclusive
// range: 0x822c3714-0x822c38f3 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_822c3628(undefined8 param_1,ulonglong param_2)

{
  float fVar1;
  int iVar3;
  int iVar4;
  undefined8 uVar2;
  int iVar5;
  longlong lVar6;
  ulonglong uVar7;
  uint uVar8;
  bool bVar9;
  
  iVar3 = FUN_82efc90c();
  iVar5 = (int)param_2;
  if (iVar5 < 0) {
    return 0xffffffffffffffff;
  }
  if (1 < iVar5) {
    return 0xffffffffffffffff;
  }
  if (((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) ||
     (iVar4 = func_0x82b44c08(), iVar4 == 0)) {
    uVar2 = func_0x82322688();
    iVar4 = func_0x82ecf7c0();
    if (iVar4 != 0) {
      iVar4 = func_0x82961f88(uVar2);
      if (iVar4 == 0) {
        if (iVar5 == 0) {
          return 0xffffffffffffffff;
        }
      }
      else if (iVar5 == 1) {
        return 0xffffffffffffffff;
      }
    }
  }
  switch(*(undefined4 *)((int)((param_2 + 0x45 & 0xffffffff) << 2) + iVar3)) {
  case 0:
    uVar7 = 9;
    break;
  case 1:
    uVar7 = 0xc;
    break;
  case 2:
    uVar7 = 10;
    break;
  case 3:
    uVar7 = 0xd;
    break;
  case 4:
    uVar7 = 0xb;
    break;
  default:
    bVar9 = *(float *)((int)((param_2 + 0xf + (param_2 + 0xf & 0x3fffffff) * 4 & 0xffffffff) << 2) +
                      iVar3) < 0.5;
    uVar8 = (uint)bVar9;
    uVar7 = 0;
    lVar6 = param_2 + (param_2 & 0x3fffffff) * 4;
    if (*(float *)((int)((lVar6 + 0x4cU & 0xffffffff) << 2) + iVar3) < 0.5) {
      uVar7 = 2;
      uVar8 = uVar8 + 1;
    }
    if (*(float *)((int)((lVar6 + 0x4dU & 0xffffffff) << 2) + iVar3) < 0.5) {
      uVar7 = uVar7 | 4;
      uVar8 = uVar8 + 1;
    }
    if (*(float *)((int)((lVar6 + 0x4eU & 0xffffffff) << 2) + iVar3) < 0.5) {
      uVar7 = uVar7 | 8;
      uVar8 = uVar8 + 1;
    }
    if (*(float *)((int)((lVar6 + 0x4fU & 0xffffffff) << 2) + iVar3) < 0.5) {
      uVar7 = uVar7 | 0x10;
      uVar8 = uVar8 + 1;
    }
    if (uVar8 == 0) {
LAB_822c3898:
      fVar1 = *(float *)((int)((param_2 + 0x49 & 0xffffffff) << 2) + iVar3);
      if (*(float *)(iVar3 + 0xfc) < fVar1) {
        uVar8 = *(uint *)(iVar5 * 0x3c + iVar3 + 0x20);
        if (fVar1 <= *(float *)(iVar3 + 0xf8)) {
          uVar7 = (ulonglong)(uVar8 >> 10) & 1 | 2;
        }
        else {
          uVar7 = (ulonglong)(uVar8 >> 10) & 1;
        }
        break;
      }
    }
    else {
      if (((uVar7 & 2) != 0) && ((uVar7 & 4) != 0)) {
        uVar8 = uVar8 - 1;
      }
      if (((uVar7 & 8) != 0) && ((uVar7 & 0x10) != 0)) {
        uVar8 = uVar8 - 1;
      }
      if ((int)uVar8 < 2) {
        if (bVar9) {
          uVar7 = 4;
          break;
        }
        if ((uVar7 & 6) != 0) {
          uVar7 = 5;
          break;
        }
        if ((uVar7 & 0x18) != 0) {
          uVar7 = func_0x82ecf7e8(0x16,0);
          uVar7 = uVar7 & 1 | 6;
          break;
        }
        goto LAB_822c3898;
      }
    }
    uVar7 = 8;
    break;
  case 6:
    uVar7 = 0xe;
    break;
  case 9:
    uVar7 = 0xf;
    break;
  case 10:
    uVar7 = 0x10;
  }
  if (iVar5 == 1) {
    uVar7 = uVar7 + 100;
  }
  return uVar7;
}

