// rea decompile_all
// name: FUN_82d5c560
// address: 0x82d5c560
// body: available
// range: 0x82d5c560-0x82d5c6db inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d5c560(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined8 *puVar3;
  uint *puVar4;
  uint uVar5;
  undefined8 *puVar6;
  uint *puVar7;
  longlong lVar8;
  undefined8 local_60;
  undefined1 auStack_58 [8];
  undefined1 auStack_50 [80];
  
  iVar2 = FUN_82efc8f8();
  uVar1 = DAT_833c8bdc;
  func_0x827a4850(iVar2 + 0x43c,0x30);
  puVar6 = (undefined8 *)(iVar2 + 0x434);
  puVar7 = &DAT_83336c70;
  while( true ) {
    uVar5 = *puVar7;
    if (*(int *)(iVar2 + 0x398) == 2) {
      lVar8 = ((ulonglong)uVar5 + ((ulonglong)uVar5 & 0x7fffffff) * 2 & 0x3ffffff) * 0x40 +
              -0x7deb0560;
    }
    else {
      lVar8 = ((ulonglong)uVar5 + ((ulonglong)uVar5 & 0x7fffffff) * 2 & 0x3ffffff) * 0x40 +
              -0x7deb09e0;
    }
    puVar3 = (undefined8 *)func_0x8277ddb8(auStack_58,uVar1,lVar8);
    local_60._0_4_ = (uint)((ulonglong)*puVar3 >> 0x20);
    if ((((uint)(*(int *)(DAT_833c9878 + 0x10) - *(int *)(DAT_833c9878 + 8) >> 3) <=
          (local_60._0_4_ & 0xffff)) ||
        (puVar4 = (uint *)((local_60._0_4_ & 0xffff) * 8 + *(int *)(DAT_833c9878 + 8)),
        *puVar4 != local_60._0_4_)) || (puVar4[1] == 0)) {
      func_0x8277e540(uVar1,lVar8);
      puVar3 = (undefined8 *)func_0x8277ddb8(auStack_50,uVar1,lVar8);
      local_60._0_4_ = (uint)((ulonglong)*puVar3 >> 0x20);
    }
    if (((local_60._0_4_ & 0xffff) <
         (uint)(*(int *)(DAT_833c9878 + 0x10) - *(int *)(DAT_833c9878 + 8) >> 3)) &&
       (puVar4 = (uint *)((local_60._0_4_ & 0xffff) * 8 + *(int *)(DAT_833c9878 + 8)),
       *puVar4 == local_60._0_4_)) {
      uVar5 = puVar4[1];
    }
    else {
      uVar5 = 0;
    }
    local_60 = CONCAT44(local_60._0_4_,uVar5);
    if (uVar5 == 0) break;
    puVar7 = puVar7 + 1;
    puVar6 = puVar6 + 1;
    *puVar6 = local_60;
    if (-0x7ccc9379 < (int)puVar7) {
      return;
    }
  }
  return;
}

