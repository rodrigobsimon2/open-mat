// rea decompile_all
// name: FUN_82a2fba8
// address: 0x82a2fba8
// body: available
// range: 0x82a2fba8-0x82a2fca3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82a2fba8(int *param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined4 uVar6;
  
  if (DAT_833e0418 == 0) {
    return;
  }
  iVar2 = func_0x82a9b198();
  iVar3 = func_0x828fa750();
  if ((iVar3 == 0) || (*(int *)(iVar3 + 0x10) != 0x4c)) {
    iVar3 = func_0x828fa750();
    if (iVar3 == 0) {
      return;
    }
    if (*(int *)(iVar3 + 0x14) < 0x4e) {
      return;
    }
    if (0x50 < *(int *)(iVar3 + 0x14)) {
      return;
    }
    uVar1 = param_1[0x18da];
    if (uVar1 == 0) {
      uVar6 = 1;
    }
    else {
      if (uVar1 == 1) {
        uVar6 = 2;
        uVar5 = 0xffffffff820ea824;
        uVar4 = 0xffffffff820ea794;
        goto LAB_82a2fc74;
      }
      if (2 < uVar1) {
        return;
      }
      uVar6 = 3;
    }
    uVar4 = 0xffffffff820ea784;
    uVar5 = 0xffffffff820ea758;
  }
  else {
    uVar6 = 0;
    uVar5 = 0xffffffff820ea854;
    uVar4 = 0xffffffff820ea7a4;
  }
LAB_82a2fc74:
  *(undefined4 *)(iVar2 + 0x2df0) = uVar6;
  (**(code **)(*param_1 + 0x140))(param_1,uVar4,uVar5);
  return;
}

