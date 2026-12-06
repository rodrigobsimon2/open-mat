// rea decompile_all
// name: FUN_82be2598
// address: 0x82be2598
// body: available
// range: 0x82be2598-0x82be285b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be2598(undefined8 param_1,undefined8 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  uint uVar6;
  
  iVar1 = FUN_82efc904();
  iVar2 = func_0x822c2840(param_2);
  if (iVar2 != 0) {
    iVar2 = *(int *)((int)param_2 + 0xef0);
    uVar6 = 0xffffffff;
    uVar5 = 0xffffffff;
    iVar3 = func_0x82b6dfa8();
    if (iVar3 != 0) {
      uVar4 = *(undefined4 *)((int)param_2 + 0x3040);
      iVar3 = func_0x82efa258(uVar4);
      uVar6 = 0xffffffff;
      if (iVar3 != 0) {
        iVar3 = func_0x82efa230(uVar4);
        uVar6 = (uint)(iVar3 == 0);
      }
      iVar3 = func_0x82efa278(uVar4);
      if (iVar3 != 0) {
        uVar4 = func_0x82efa230(uVar4);
        uVar5 = (uint)LZCOUNT(uVar4) >> 5;
      }
    }
    if (*(int *)(*(int *)(iVar1 + 0x16c) * 0x20 + *(int *)(iVar1 + 0x34) + 8) == 2) {
      if (uVar6 == 0) {
        *(undefined4 *)(*(int *)(iVar1 + 0x16c) * 0x20 + *(int *)(iVar1 + 0x34) + 0x10) = 0x3e32b8c2
        ;
        *(undefined4 *)(*(int *)(iVar1 + 0x16c) * 0x20 + *(int *)(iVar1 + 0x34) + 0xc) = 0xbe32b8c2;
      }
      else {
        *(undefined4 *)(*(int *)(iVar1 + 0x16c) * 0x20 + *(int *)(iVar1 + 0x34) + 0x10) = 0x3f060a92
        ;
        *(undefined4 *)(*(int *)(iVar1 + 0x16c) * 0x20 + *(int *)(iVar1 + 0x34) + 0xc) = 0xbf060a92;
      }
    }
    iVar3 = *(int *)(iVar1 + 0x16c) * 0x20 + *(int *)(iVar1 + 0x34);
    if (*(int *)(iVar3 + 8) == 7) {
      if (uVar6 == 0) {
        *(undefined4 *)(iVar3 + 0x1c) = 0x3e32b8c2;
      }
      else {
        *(undefined4 *)(iVar3 + 0x1c) = 0x3f060a92;
      }
    }
    if (*(int *)(*(int *)(iVar1 + 0x168) * 0x20 + *(int *)(iVar1 + 0x34) + 8) == 2) {
      iVar3 = *(int *)(iVar1 + 0x168) * 0x20 + *(int *)(iVar1 + 0x34);
      if (uVar6 == 1) {
        *(undefined4 *)(iVar3 + 0x10) = 0x3e32b8c2;
        *(undefined4 *)(*(int *)(iVar1 + 0x168) * 0x20 + *(int *)(iVar1 + 0x34) + 0xc) = 0xbe32b8c2;
      }
      else {
        *(undefined4 *)(iVar3 + 0x10) = 0x3f060a92;
        *(undefined4 *)(*(int *)(iVar1 + 0x168) * 0x20 + *(int *)(iVar1 + 0x34) + 0xc) = 0xbf060a92;
      }
    }
    iVar3 = *(int *)(iVar1 + 0x168) * 0x20 + *(int *)(iVar1 + 0x34);
    if (*(int *)(iVar3 + 8) == 7) {
      if (uVar6 == 1) {
        *(undefined4 *)(iVar3 + 0x1c) = 0x3e32b8c2;
      }
      else {
        *(undefined4 *)(iVar3 + 0x1c) = 0x3f060a92;
      }
    }
    if ((uVar5 == 0) || (iVar2 != 0)) {
      *(undefined4 *)(*(int *)(iVar1 + 0x130) * 0x20 + *(int *)(iVar1 + 0x34) + 0x10) = 0x3db2b8c2;
      *(undefined4 *)(*(int *)(iVar1 + 0x130) * 0x20 + *(int *)(iVar1 + 0x34) + 0xc) = 0xbdb2b8c2;
    }
    else {
      *(undefined4 *)(*(int *)(iVar1 + 0x130) * 0x20 + *(int *)(iVar1 + 0x34) + 0x10) = 0x3f060a92;
      *(undefined4 *)(*(int *)(iVar1 + 0x130) * 0x20 + *(int *)(iVar1 + 0x34) + 0xc) = 0xbf060a92;
    }
    if ((uVar5 == 1) || (iVar2 != 0)) {
      *(undefined4 *)(*(int *)(iVar1 + 300) * 0x20 + *(int *)(iVar1 + 0x34) + 0x10) = 0x3db2b8c2;
      *(undefined4 *)(*(int *)(iVar1 + 300) * 0x20 + *(int *)(iVar1 + 0x34) + 0xc) = 0xbdb2b8c2;
    }
    else {
      *(undefined4 *)(*(int *)(iVar1 + 300) * 0x20 + *(int *)(iVar1 + 0x34) + 0x10) = 0x3f060a92;
      *(undefined4 *)(*(int *)(iVar1 + 300) * 0x20 + *(int *)(iVar1 + 0x34) + 0xc) = 0xbf060a92;
    }
  }
  return;
}

