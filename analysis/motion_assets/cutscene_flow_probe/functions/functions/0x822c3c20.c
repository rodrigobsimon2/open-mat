// rea decompile_all
// name: FUN_822c3c20
// address: 0x822c3c20
// body: available
// range: 0x822c3c20-0x822c3e43 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_822c3c20(void)

{
  float fVar1;
  int iVar3;
  ulonglong uVar2;
  int iVar4;
  longlong lVar5;
  ulonglong uVar6;
  bool bVar7;
  uint local_30 [12];
  
  iVar3 = FUN_82efc90c();
  uVar6 = 0;
  if (*(int *)(iVar3 + 0xf0) != 4) {
    uVar6 = -(ulonglong)(*(int *)(iVar3 + 0xcc) != 0) & 100;
  }
  if (*(int *)(iVar3 + 0x164) == 0) {
    fVar1 = *(float *)(iVar3 + 0x11c) - *(float *)(iVar3 + 0x120);
    bVar7 = fVar1 < 0.0;
    if (bVar7) {
      fVar1 = -fVar1;
    }
    if (fVar1 < (float)(longlong)*(int *)(iVar3 + 0x100)) {
      uVar2 = 3;
      if (fVar1 < (float)(longlong)*(int *)(iVar3 + 0x108)) {
        uVar2 = 2;
      }
    }
    else {
      uVar2 = (ulonglong)!bVar7;
    }
    if (*(int *)(iVar3 + 0x15c) == 2) {
      return (-(ulonglong)(*(int *)(iVar3 + 0xd0) == 0) & uVar6) + uVar2 + 400;
    }
    lVar5 = uVar2 + 200;
  }
  else {
    iVar4 = 0;
    bVar7 = false;
    if (DAT_8344ac98 != 0) {
      iVar4 = *(int *)(*(int *)(iVar3 + 0x15c) * 0x1b8 + DAT_8344ac98 + 0x4840);
    }
    if ((*(int *)(iVar3 + 0x160) == 4) && ((iVar4 == 0x10 || (*(int *)(iVar3 + 0x184) != 0)))) {
      bVar7 = true;
    }
    if (((*(int *)(iVar3 + 0x168) == 0) && (*(int *)(iVar3 + 0x170) < *(int *)(iVar3 + 0x174))) &&
       (!bVar7)) {
      uVar2 = func_0x82ecf7e8(0x16,0);
      uVar2 = uVar2 + ((uVar2 & 0xffffffff) / 3) * -3;
      if (*(int *)(iVar3 + 0x15c) == 0) {
        local_30[0] = 2;
        local_30[1] = 3;
        local_30[2] = 4;
        return uVar6 + *(uint *)((int)local_30 + (int)((uVar2 & 0xffffffff) << 2));
      }
      if (*(int *)(iVar3 + 0x15c) == 1) {
        local_30[2] = 4;
        local_30[0] = 0;
        local_30[1] = 1;
        return uVar6 + *(uint *)((int)local_30 + (int)((uVar2 & 0xffffffff) << 2));
      }
      return uVar6 - 1;
    }
    lVar5 = 5;
  }
  return uVar6 + lVar5;
}

