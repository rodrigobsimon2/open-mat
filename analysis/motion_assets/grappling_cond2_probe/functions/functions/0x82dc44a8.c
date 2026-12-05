// rea decompile_all
// name: FUN_82dc44a8
// address: 0x82dc44a8
// body: available
// range: 0x82dc44a8-0x82dc4597 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cbd60f5649f6c469191a9c7a691f627da6f6edf8b02aabd95b37a8d1029af878
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_cond2_probe/seeds.tsv (sha256 cafb3306804a5b5dffa73176a84fba8dfe8f934fed8880337579cac6fc0a3131: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82dc44a8(undefined8 param_1,int param_2)

{
  char cVar3;
  int iVar2;
  undefined8 uVar1;
  undefined1 auStack_70 [88];
  
  FUN_82efcac0(auStack_70,(ulonglong)*(uint *)(param_2 + 0x6ee4) + 0x330,0x50);
  cVar3 = func_0x82904660(auStack_70);
  if (((cVar3 != '\0') && (*(int *)(*(int *)(param_2 + 0x6ee4) + 0x580) == 0)) &&
     (*(int *)(*(int *)(param_2 + 0x6ee4) + 0x57c) == 0)) {
    func_0x82b9c968(param_2,auStack_70);
    iVar2 = func_0x82efa278();
    if (iVar2 != 0) {
      return 1;
    }
  }
  uVar1 = func_0x82b98d40(param_2,10);
  cVar3 = func_0x82904660();
  if (((cVar3 != '\0') && (*(int *)(*(int *)(param_2 + 0x6f14) + 0x580) == 0)) &&
     (*(int *)(*(int *)(param_2 + 0x6f14) + 0x57c) == 0)) {
    func_0x82b9c968(param_2,uVar1);
    iVar2 = func_0x82efa278();
    if (iVar2 != 0) {
      return 1;
    }
  }
  return 0;
}

