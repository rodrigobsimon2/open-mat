// rea decompile_all
// name: FUN_822c4800
// address: 0x822c4800
// body: available
// range: 0x822c4800-0x822c49a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_822c4800(undefined8 param_1,ushort param_2)

{
  int iVar1;
  int iVar4;
  ulonglong uVar2;
  undefined8 uVar3;
  int iVar5;
  int iVar6;
  
  iVar4 = FUN_82efc90c();
  if ((1 < param_2) && (param_2 == 2)) {
    if (*(int *)(iVar4 + 0x15c) == 0) {
      iVar6 = 1;
    }
    else {
      if (*(int *)(iVar4 + 0x15c) != 1) {
        return 0xffffffffffffffff;
      }
      iVar6 = 0;
    }
    uVar2 = func_0x82ecf7e8(0,10);
    if (0x31 < (uVar2 + ((uVar2 & 0xffffffff) / 100) * -100 & 0xffffffff)) {
      if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
        if ((*(int *)(iVar4 + 0x160) == 3) && (*(int *)(iVar4 + 0x17c) == 0)) {
          *(undefined4 *)(iVar4 + 0x1b8) = 0;
          return 0;
        }
      }
      else {
        iVar5 = 0;
        if (DAT_8344ac98 != 0) {
          iVar5 = *(int *)(*(int *)(iVar4 + 0x15c) * 0x1b8 + DAT_8344ac98 + 0x4840);
        }
        iVar1 = *(int *)(iVar4 + 0x160);
        if (iVar1 == 4) {
          if ((iVar5 == 0x10) || (*(int *)(iVar4 + 0x184) != 0)) {
            return 5;
          }
          if ((0.8 < *(float *)((iVar6 + 0x49) * 4 + iVar4)) &&
             ((*(uint *)(iVar6 * 0x3c + iVar4 + 0x18) & 1) == 0)) {
            return 4;
          }
        }
        if (((iVar1 == 3) || (iVar1 == 4)) && (*(int *)(iVar4 + 0x1b8) < 0)) {
          uVar3 = FUN_822c3b40(iVar4,1);
          *(int *)(iVar4 + 0x1b8) = (int)uVar3;
          return uVar3;
        }
      }
    }
  }
  return 0xffffffffffffffff;
}

