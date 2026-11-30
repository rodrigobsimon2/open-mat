// rea decompile_all
// name: FUN_82d7a9e8
// address: 0x82d7a9e8
// body: available
// range: 0x82d7a9e8-0x82d7ab47 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecaaa4e8694ea57a98206ed048a41dbccde00aaf02aadf105f92f0b2b1e4e7ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/announce_link_probe/seeds.tsv (sha256 ae3487d53ddb3222ecabfe65a6f3580085ae03a7d981c3a1663399067f810ab2: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x82d7aaa0) */

void FUN_82d7a9e8(undefined8 param_1,ulonglong param_2)

{
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined4 *puVar5;
  undefined8 uVar1;
  longlong lVar6;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98 [10];
  undefined1 auStack_70 [112];
  
  iVar2 = FUN_82efc90c();
  if ((param_2 & 0xffffffff) == (ulonglong)*(uint *)(iVar2 + 0x6ee4)) {
    iVar3 = func_0x822c2840();
  }
  else {
    iVar3 = func_0x82b8f880(iVar2,*(undefined4 *)((int)param_2 + 0x4c4));
  }
  if ((iVar3 != 0) &&
     (((*(short *)(iVar3 + 4) == 0x17 || (*(short *)(iVar3 + 4) == 0x22)) &&
      (iVar3 = func_0x82ee5cf0(0), (float)(longlong)iVar3 < *(float *)(iVar2 + 0x30ac))))) {
    iVar3 = *(int *)(*(int *)(iVar2 + 0x6f14) + 0x294);
    piVar4 = (int *)func_0x8223c4f8(0xffffffff82012250);
    if ((iVar3 != *piVar4) && (*(int *)(iVar2 + 0x5ddc) == 0)) {
      *(int *)(iVar2 + 0x30a8) = *(int *)(iVar2 + 0x30a8) + 1;
      *(uint *)(iVar2 + 0x30a4) = *(uint *)(iVar2 + 0x30a4) | 0x80000000;
      *(undefined4 *)(iVar2 + 0x30ac) = 0;
    }
    iVar3 = DAT_835329a0;
    if (DAT_835329a0 != 0) {
      FUN_82efcac0(auStack_70,param_2 + 0x330,0x50);
      puVar5 = local_98;
      local_98[0] = 0;
      lVar6 = 8;
      do {
        puVar5 = puVar5 + 1;
        *puVar5 = 0;
        lVar6 = lVar6 + -1;
      } while (lVar6 != 0);
      local_9c = *(undefined4 *)(iVar2 + 0x664);
      local_a0 = 0x2a;
      puVar5 = (undefined4 *)func_0x82b9c7e8(iVar2,auStack_70);
      if (puVar5 != (undefined4 *)0x0) {
        local_98[0] = *puVar5;
      }
      func_0x82d53c70(iVar3,&local_a0);
    }
    uVar1 = func_0x82babc18();
    func_0x82bacd50(uVar1,iVar2);
  }
  return;
}

