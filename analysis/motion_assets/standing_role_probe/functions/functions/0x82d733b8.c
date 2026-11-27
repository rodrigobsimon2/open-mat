// rea decompile_all
// name: FUN_82d733b8
// address: 0x82d733b8
// body: available
// range: 0x82d733b8-0x82d73437 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: af72e3baa40aa3153619e598a2eff0e2fcb7ef3b7936a29ce2fdb5c0b5161a59
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_role_probe/seeds.tsv (sha256 af85dcb7cb629f2d22cd25d565646c41e237cb97fae54e7a6c47eaf3230629ac: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d733b8(undefined8 param_1,undefined8 param_2)

{
  int iVar3;
  undefined8 uVar1;
  int iVar4;
  ulonglong uVar2;
  
  iVar3 = FUN_82efc90c();
  uVar1 = func_0x8279c6c8();
  func_0x8279d358(param_2);
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    iVar4 = func_0x8279dd90(7,1);
  }
  else {
    iVar4 = func_0x8279cf88(0x70);
  }
  if (iVar4 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = func_0x82e8d890();
  }
  *(int *)(iVar3 + 4) = (int)uVar2;
  if ((uVar2 & 0xffffffff) != 0) {
    func_0x82e8eba0(uVar2,param_2);
  }
  func_0x8279d358(uVar1);
  return;
}

