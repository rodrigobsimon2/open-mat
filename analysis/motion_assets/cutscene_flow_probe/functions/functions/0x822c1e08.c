// rea decompile_all
// name: FUN_822c1e08
// address: 0x822c1e08
// body: available
// range: 0x822c1e08-0x822c2183 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_822c1e08(void)

{
  uint uVar1;
  int iVar4;
  ulonglong uVar2;
  ulonglong uVar3;
  uint uVar5;
  int iVar6;
  int iVar7;
  longlong lVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  uint local_70 [2];
  longlong local_68;
  
  iVar4 = FUN_82efc8f8();
  iVar7 = -1;
  iVar6 = -1;
  uVar2 = func_0x82ecf7e8(0x16,0);
  if ((uVar2 + ((uVar2 & 0xffffffff) / 100) * -100 & 0xffffffff) <
      ((ulonglong)*(uint *)(iVar4 + 0x1c) & 0x7f)) {
    uVar2 = CONCAT44(*(undefined4 *)(iVar4 + 0x14),*(undefined4 *)(iVar4 + 0x14));
  }
  else {
    uVar2 = (ulonglong)(*(uint *)(iVar4 + 0x10) >> 0x12);
  }
  local_70[0] = (uint)(uVar2 & 0xf);
  if (local_70[0] < 5) {
    uVar3 = func_0x82ecf7e8(0x16,0);
    if ((uVar3 + ((uVar3 & 0xffffffff) / 100) * -100 & 0xffffffff) <
        ((ulonglong)*(uint *)(iVar4 + 0x58) & 0x7f)) {
      uVar3 = CONCAT44(*(undefined4 *)(iVar4 + 0x50),*(undefined4 *)(iVar4 + 0x50));
    }
    else {
      uVar3 = (ulonglong)(*(uint *)(iVar4 + 0x4c) >> 0x12);
    }
    uVar3 = uVar3 & 0xf;
    local_70[1] = (uint)uVar3;
    if (4 < (uint)uVar3) {
      iVar7 = 1;
      iVar6 = 0;
    }
    goto LAB_822c1f60;
  }
  iVar7 = 0;
  iVar6 = 1;
  uVar3 = (ulonglong)*(uint *)(iVar4 + 0x50) & 0xf;
  if (uVar3 < 5) {
    if ((*(uint *)(iVar4 + 0x4c) & 0x3c0000) < 0x140000) {
      uVar3 = func_0x82ecf7e8(0x16,0);
      if ((uVar3 + ((uVar3 & 0xffffffff) / 100) * -100 & 0xffffffff) <
          ((ulonglong)*(uint *)(iVar4 + 0x58) & 0x7f)) {
        uVar3 = (ulonglong)*(uint *)(iVar4 + 0x50) & 0xf;
        local_70[1] = (uint)uVar3;
        goto LAB_822c1f60;
      }
    }
    else if (uVar3 < 5) {
      local_70[1] = (uint)uVar3;
      goto LAB_822c1f60;
    }
  }
  uVar3 = (ulonglong)(*(uint *)(iVar4 + 0x4c) >> 0x12) & 0xf;
  local_70[1] = (uint)uVar3;
LAB_822c1f60:
  uVar5 = *(uint *)(iVar4 + 0x9c);
  dVar11 = 180.0;
  dVar10 = 185.0;
  lVar8 = (uVar2 & 0xf) * 5 + uVar3;
  if (((int)uVar5 < 0x4b0) || (0x4d7 < (int)uVar5)) {
    dVar9 = (double)func_0x82bcc880(DAT_83574a7c);
  }
  else {
    uVar2 = (ulonglong)uVar5 - 0x4b0;
    dVar9 = dVar11;
    if (((-1 < (longlong)uVar2) && ((uVar2 & 0xffffffff) < 0x28)) &&
       (*(char *)(DAT_83577444 + (int)uVar2 + 0x40) == '\0')) {
      dVar9 = (double)(*(float *)((int)uVar2 * 0x22a0 + DAT_83577444 + 0x1f8) * 185.0);
    }
  }
  uVar5 = *(uint *)(iVar4 + 0xa0);
  if (((int)uVar5 < 0x4b0) || (0x4d7 < (int)uVar5)) {
    dVar11 = (double)func_0x82bcc880(DAT_83574a7c);
  }
  else {
    uVar2 = (ulonglong)uVar5 - 0x4b0;
    if (((-1 < (longlong)uVar2) && ((uVar2 & 0xffffffff) < 0x28)) &&
       (*(char *)(DAT_83577444 + (int)uVar2 + 0x40) == '\0')) {
      dVar11 = (double)(float)((double)*(float *)((int)uVar2 * 0x22a0 + DAT_83577444 + 0x1f8) *
                              dVar10);
    }
  }
  iVar4 = (int)((float)(dVar9 - dVar11) * 0.2);
  local_68 = (longlong)iVar4;
  if (iVar7 < 0) {
    uVar5 = 1 << ((uint)lVar8 & 0x3f);
    uVar1 = *(uint *)(&DAT_8200f56c + iVar4 * 4) & uVar5;
    if ((*(uint *)(&DAT_8200f538 + iVar4 * 4) & uVar5) == 0) {
      if (uVar1 == 0) {
        uVar5 = func_0x82ecf7e8(0x16,0);
        if (uVar5 % 100 < 0x46) {
          return lVar8 + 0x32;
        }
      }
      return lVar8;
    }
    if (uVar1 == 0) {
      return lVar8 + 0xd;
    }
  }
  else {
    lVar8 = (((~(ulonglong)local_70[iVar6] & 0xffffffff) >> 0x1f) +
             (ulonglong)((ulonglong)local_70[iVar6] < 3) & 1) + (-(ulonglong)(iVar7 != 0) & 2) +
            ((ulonglong)local_70[iVar7] & 0x3fffffff) * 4 + 5;
    if ((1 << ((int)lVar8 - 0x19U & 0x3f) & *(uint *)(&DAT_8200f5a0 + iVar4 * 4)) == 0) {
      return lVar8;
    }
  }
  return 0x13;
}

