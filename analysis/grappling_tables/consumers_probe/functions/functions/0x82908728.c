// rea decompile_all
// name: FUN_82908728
// address: 0x82908728
// body: available
// range: 0x82908728-0x82908aa3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82908728(undefined8 param_1,longlong param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  int iVar6;
  longlong lVar5;
  int iVar7;
  longlong lVar8;
  undefined1 uStack_1e1;
  undefined1 local_1e0 [4];
  undefined1 local_1dc;
  undefined1 local_1db;
  undefined1 auStack_1d0 [196];
  uint local_10c;
  
  iVar2 = FUN_82efc900();
  if ((DAT_83574928 == 8) || (iVar6 = DAT_83574a08, DAT_83574928 == 9)) {
    iVar6 = 0;
  }
  if ((iVar2 < 0) || (9 < iVar2)) {
    iVar2 = 0;
  }
  else {
    iVar2 = *(int *)((iVar2 + 0x5f) * 4 + iVar6);
  }
  iVar6 = *(int *)(iVar2 + 0x7248);
  iVar3 = func_0x82ef17a8(DAT_83577768,param_2,iVar6);
  iVar7 = iVar3 * 0x20 + iVar6;
  iVar3 = func_0x827a0308(iVar7 + 0xc,0xffffffff820fa01c,6);
  if ((iVar3 == 0) &&
     (func_0x82ed16f0(*(int *)(iVar2 + 0x66c) / 100,auStack_1d0), (local_10c & 1) == 0)) {
    return 0;
  }
  if (*(int *)(iVar7 + 0x1c) == 0) {
    iVar2 = *(int *)(iVar7 + 0x20);
  }
  else {
    iVar2 = *(int *)(*(int *)(iVar7 + 0x1c) + 0x14);
  }
  if (iVar2 == 0) {
    return 0;
  }
  if (*(int *)(iVar2 + 8) == 1) {
    uVar1 = *(uint *)(iVar2 + 0x18) >> 5 & 7;
    iVar2 = (int)param_2;
    if (uVar1 == 1) {
      if (*(char *)(iVar2 + 10) != '1') {
        return 0;
      }
    }
    else if (uVar1 == 2) {
      if (*(char *)(iVar2 + 10) != '2') {
        return 0;
      }
    }
    else if (uVar1 == 3) {
      if (*(char *)(iVar2 + 10) != '3') {
        return 0;
      }
    }
    else if ((uVar1 == 4) && (*(char *)(iVar2 + 10) != '4')) {
      return 0;
    }
  }
  iVar2 = FUN_82efe460(param_2,0xffffffff820fa018,2);
  if ((iVar2 == 0) && (iVar2 = FUN_82efe460(param_2 + 3,0xffffffff820fa014,3), iVar2 == 0)) {
    puVar4 = &uStack_1e1;
    lVar5 = param_2 + -1;
    lVar8 = 6;
    do {
      lVar5 = lVar5 + 1;
      puVar4 = puVar4 + 1;
      *puVar4 = *(undefined1 *)lVar5;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
    local_1db = 0x41;
    local_1dc = 0x53;
    iVar2 = func_0x82ef17a8(DAT_83577768,local_1e0,iVar6);
    if (*(int *)((iVar2 + 1) * 0x20 + iVar6) != 0) {
      return 0;
    }
    local_1dc = 0x53;
    local_1db = 0x42;
    iVar2 = func_0x82ef17a8(DAT_83577768,local_1e0,iVar6);
    if (*(int *)((iVar2 + 1) * 0x20 + iVar6) != 0) {
      return 0;
    }
  }
  else {
    iVar2 = FUN_82efe460(param_2,0xffffffff820fa018,2);
    if ((iVar2 == 0) && (iVar2 = FUN_82efe460(param_2 + 3,0xffffffff820fa010,3), iVar2 == 0)) {
      puVar4 = &uStack_1e1;
      lVar5 = param_2 + -1;
      lVar8 = 6;
      do {
        lVar5 = lVar5 + 1;
        puVar4 = puVar4 + 1;
        *puVar4 = *(undefined1 *)lVar5;
        lVar8 = lVar8 + -1;
      } while (lVar8 != 0);
      local_1db = 0x43;
      local_1dc = 0x53;
      iVar2 = func_0x82ef17a8(DAT_83577768,local_1e0,iVar6);
      if (*(int *)((iVar2 + 1) * 0x20 + iVar6) != 0) {
        return 0;
      }
      local_1dc = 0x53;
      local_1db = 0x44;
      iVar2 = func_0x82ef17a8(DAT_83577768,local_1e0,iVar6);
      if (*(int *)((iVar2 + 1) * 0x20 + iVar6) != 0) {
        return 0;
      }
    }
  }
  if (((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) &&
     (((iVar2 = FUN_82efe460(param_2,0xffffffff820fa018,2), iVar2 == 0 &&
       (iVar2 = FUN_82efe460(param_2 + 3,0xffffffff820fa00c,3), iVar2 == 0)) ||
      ((iVar2 = FUN_82efe460(param_2,0xffffffff820fa018,2), iVar2 == 0 &&
       (iVar2 = FUN_82efe460(param_2 + 3,0xffffffff820fa008,3), iVar2 == 0)))))) {
    return 0;
  }
  return 1;
}

