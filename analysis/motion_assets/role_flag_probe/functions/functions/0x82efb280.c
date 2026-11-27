// rea decompile_all
// name: FUN_82efb280
// address: 0x82efb280
// body: available
// range: 0x82efb280-0x82efb31f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62fceea403996ab7176db317392efe8192c49c846b799aa09a5f9680c7d21747
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/role_flag_probe/seeds.tsv (sha256 eff2d6c91f2aa94fb55d0a5d4006f5a37227e56cace29692955f5bb6129f52ac: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82efb280(int *param_1)

{
  byte bVar1;
  ulonglong uVar2;
  undefined8 uVar3;
  int iVar4;
  int iVar5;
  
  uVar2 = func_0x82ba4bd8();
  if (((uVar2 & 0xffffffff) == 0) || (iVar4 = func_0x82b9c870(param_1,uVar2 + 0x330), iVar4 == 0)) {
    uVar3 = 0xffffffffffffffff;
  }
  else {
    bVar1 = *(byte *)(iVar4 + 0x24);
    iVar5 = (**(code **)(*param_1 + 0x180))(param_1);
    if (iVar5 == 0) {
      uVar2 = (ulonglong)*(uint *)(iVar4 + 0x18) & 0x1f;
    }
    else {
      uVar2 = func_0x82efa200(*(uint *)(iVar4 + 0x18) & 0x1f);
    }
    uVar3 = FUN_82efb228(bVar1 & 0x1f,uVar2);
  }
  return uVar3;
}

