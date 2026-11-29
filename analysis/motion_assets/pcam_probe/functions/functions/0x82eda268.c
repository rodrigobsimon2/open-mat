// rea decompile_all
// name: FUN_82eda268
// address: 0x82eda268
// body: available
// range: 0x82eda268-0x82eda2f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 283567742f3f60e68101428489e19e7d65593069def2d8e7ab5e36ad62bb1224
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam/seeds.tsv (sha256 73bdbc7232a78f85b542b9e6a1d1e3acaef98166f805f7e3d045705221d05f53: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_82eda268(undefined8 param_1,longlong param_2,undefined4 param_3)

{
  ulonglong uVar1;
  undefined4 *puVar2;
  int iVar3;
  longlong lVar4;
  
  puVar2 = (undefined4 *)FUN_82efc908();
  uVar1 = (param_2 + 0x1fU & 0xffffffff) >> 5;
  lVar4 = uVar1 << 2;
  if (0x3fffffff < uVar1) {
    lVar4 = -1;
  }
  iVar3 = func_0x8279d3b0();
  if (iVar3 == 0) {
    iVar3 = func_0x8279dd90((lVar4 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar3 = func_0x8279cf88(lVar4);
  }
  puVar2[1] = iVar3;
  if (iVar3 != 0) {
    *puVar2 = (int)param_2;
    puVar2[2] = param_3;
  }
  return iVar3 != 0;
}

