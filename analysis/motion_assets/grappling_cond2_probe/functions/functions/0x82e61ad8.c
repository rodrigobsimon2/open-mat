// rea decompile_all
// name: FUN_82e61ad8
// address: 0x82e61ad8
// body: available
// range: 0x82e61ad8-0x82e61c3f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cbd60f5649f6c469191a9c7a691f627da6f6edf8b02aabd95b37a8d1029af878
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_cond2_probe/seeds.tsv (sha256 cafb3306804a5b5dffa73176a84fba8dfe8f934fed8880337579cac6fc0a3131: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e61ad8(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  if (*(int *)(param_1 + 0xc) != 0) {
    return;
  }
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined4 *)(param_1 + 0x18) = 0;
  *(undefined4 *)(param_1 + 0x1c) = 0;
  *(undefined4 *)(param_1 + 0xc) = 1;
  if (DAT_8333b254 == 0) {
    iVar4 = 0;
    while (*(char *)(param_1 + 0x20 + iVar4) != -1) {
      if (*(char *)(iVar4 + param_1 + 0x21) == -1) {
        *(int *)(param_1 + 0x2c) = iVar4 + 1;
        return;
      }
      if (*(char *)(iVar4 + param_1 + 0x22) == -1) {
        *(int *)(param_1 + 0x2c) = iVar4 + 2;
        return;
      }
      if (*(char *)(iVar4 + param_1 + 0x23) == -1) {
        *(int *)(param_1 + 0x2c) = iVar4 + 3;
        return;
      }
      if (*(char *)(iVar4 + param_1 + 0x24) == -1) {
        *(int *)(param_1 + 0x2c) = iVar4 + 4;
        return;
      }
      if (*(char *)(iVar4 + param_1 + 0x25) == -1) {
        *(int *)(param_1 + 0x2c) = iVar4 + 5;
        return;
      }
      iVar4 = iVar4 + 6;
      if (0xb < iVar4) {
        *(int *)(param_1 + 0x2c) = iVar4;
        return;
      }
    }
  }
  else {
    if (DAT_8333b254 == 1) {
      *(undefined4 *)(param_1 + 0x3c) = 1;
      *(undefined4 *)(param_1 + 0x2c) = 1;
      return;
    }
    if (DAT_8333b254 != 2) {
      return;
    }
    uVar2 = 0;
    while (uVar1 = 1 << (uVar2 & 0x3f), (uVar1 & *(uint *)(param_1 + 0x34)) == 0) {
      uVar2 = uVar2 + 1;
      if (7 < (int)uVar2) {
        return;
      }
    }
    uVar3 = 0;
    do {
      if (*(int *)(&DAT_82158470 + (uVar2 * 5 + uVar3) * 4) == -1) break;
      uVar3 = uVar3 + 1;
    } while (uVar3 < 5);
    iVar4 = uVar3 - 2;
    *(uint *)(param_1 + 0x30) = uVar1;
  }
  *(int *)(param_1 + 0x2c) = iVar4;
  return;
}

