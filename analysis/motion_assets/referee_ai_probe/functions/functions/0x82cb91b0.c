// rea decompile_all
// name: FUN_82cb91b0
// address: 0x82cb91b0
// body: available
// range: 0x82cb91b0-0x82cb92af inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cb91b0(undefined8 param_1,undefined8 param_2)

{
  int iVar2;
  undefined8 uVar1;
  int iVar3;
  undefined8 local_280;
  undefined8 local_278;
  undefined1 auStack_270 [624];
  
  iVar2 = FUN_82efc90c();
  if (0.0 < *(float *)(iVar2 + 0x7718)) {
    if (*(float *)(iVar2 + 0x7718) < 1.0) {
      iVar3 = func_0x8273aed0(DAT_833b98b8,0);
      if (iVar3 == 0) {
        uVar1 = func_0x8273aed0(DAT_833b98b8,0);
        func_0x8274c648(auStack_270,uVar1);
        func_0x8228df78(&local_280,iVar2,1);
        func_0x827463c0(0xbf9eb851e0000000,auStack_270,local_280,local_278);
        func_0x8273ea90(DAT_833c7ce0,param_2,auStack_270);
        func_0x8276e6f8(iVar2,param_2,1);
        func_0x82746580(auStack_270);
        func_0x8273ea90(DAT_833c7ce0,param_2,auStack_270);
        func_0x82745220(auStack_270);
      }
      func_0x82c30a88(iVar2,param_2);
    }
    uVar1 = func_0x82c31b50(iVar2,param_2);
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

