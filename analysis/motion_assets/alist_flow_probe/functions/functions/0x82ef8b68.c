// rea decompile_all
// name: FUN_82ef8b68
// address: 0x82ef8b68
// body: available
// range: 0x82ef8b68-0x82ef8bff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 348a6032771226ab2a14750f881bd65a2957158612cf2cb72544f52cc26b3b5e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/alist_flow_probe/seeds.tsv (sha256 14a7f77e8be22b4f3d89b4314e8f36ef29364f87b4cccd11c545abf96329da17: 15 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 14 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82ef8b68(undefined8 param_1,undefined8 param_2)

{
  uint *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  longlong lVar5;
  longlong lVar6;
  
  puVar1 = (uint *)FUN_82efc904();
  piVar2 = (int *)(**(code **)(*(int *)puVar1[1] + 0x14))((int *)puVar1[1],0);
  *puVar1 = (uint)piVar2;
  iVar4 = 0;
  if (0 < *piVar2) {
    lVar5 = 0;
    do {
      lVar6 = lVar5 + (ulonglong)*puVar1 + 4;
      if ((lVar6 != 0) && (iVar3 = func_0x82ef0df8(param_2,lVar6), iVar3 == 0)) {
        return lVar6;
      }
      iVar4 = iVar4 + 1;
      lVar5 = lVar5 + 0x10;
    } while (iVar4 < *(int *)*puVar1);
  }
  return 0;
}

