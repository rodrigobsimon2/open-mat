// rea decompile_all
// name: FUN_827a4c50
// address: 0x827a4c50
// body: available
// range: 0x827a4c50-0x827a4d93 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6c44eab37c2dee01acfce773da5ba586597ab25a888effc73941977a22fd4c18
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/yanm_refine_probe/seeds.tsv (sha256 9f111a933462ae1d92d8a7f59b428e9cab6ccd99a7f33b0364a199212393312a: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_827a4c50(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  ulonglong uVar1;
  int iVar6;
  ulonglong uVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  undefined8 uVar5;
  
  uVar1 = FUN_82efc8fc();
  iVar6 = func_0x827a2018();
  uVar4 = uVar1;
  uVar2 = 0;
  if (iVar6 == 0) {
LAB_827a4d5c:
    uVar3 = FUN_827a49e0(uVar4,0,param_4,0);
    if ((uVar2 & 0xffffffff) != 0) {
      func_0x8279dfd0(uVar2,0);
    }
  }
  else {
    uVar2 = func_0x827a2668(uVar1);
    if ((uVar2 & 0xffffffff) != 0) {
      if ((int)param_3 == -1) {
        param_3 = func_0x8279c638();
      }
      uVar3 = func_0x8279c6c8();
      func_0x8279d358(param_3);
      iVar6 = func_0x8279d3b0();
      func_0x8279c6c8();
      func_0x8279c748(1);
      uVar4 = func_0x8279df38(uVar2,0x10,0);
      if (iVar6 == 0) {
        if (iVar6 == 0) {
          uVar5 = 1;
          goto LAB_827a4cfc;
        }
      }
      else {
        uVar5 = 0;
LAB_827a4cfc:
        func_0x8279c748(uVar5);
      }
      func_0x8279d358(uVar3);
      uVar3 = func_0x827a21c0(uVar1,param_2,uVar4,uVar2);
      if ((int)uVar3 != -1) {
        func_0x827a2388(uVar3);
        func_0x827a2698(uVar3);
        uVar2 = uVar4;
        goto LAB_827a4d5c;
      }
      if ((uVar4 & 0xffffffff) != 0) {
        func_0x8279dfd0(uVar4,0);
      }
    }
    uVar3 = 0;
  }
  return uVar3;
}

