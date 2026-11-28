// rea decompile_all
// name: FUN_82edf0b8
// address: 0x82edf0b8
// body: available
// range: 0x82edf0b8-0x82edf1bb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0b0ea4fc863b563e7c00e0b3e8326c5413e643027c43bb5e75121ddafb96da9f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/stamina_factor_probe/seeds.tsv (sha256 e3a2521c791ba0c477cede1bdb5ce45917ce3b184b7b8a1f516940f03da979bf: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82edf0b8(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  uint uVar1;
  longlong lVar2;
  ulonglong uVar3;
  int iVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  
  iVar4 = -0x7cabe020;
  if (DAT_83574906 == '\x01') {
    lVar2 = 0;
  }
  else {
    dVar5 = (double)FUN_82edec50();
    dVar6 = (double)FUN_82ede860(param_3);
    if ((*(char *)(iVar4 + 0x32922) == '\x01') || (*(char *)(iVar4 + 0x32922) == '\x02')) {
      iVar4 = DAT_83576fd0[1];
    }
    else {
      iVar4 = *DAT_83576fd0;
    }
    dVar7 = (double)*(float *)(iVar4 + 0x170);
    uVar3 = func_0x82ecf7e8(0x18,0);
    uVar3 = uVar3 + ((uVar3 & 0xffffffff) / 100) * -100;
    uVar1 = (uint)((float)((double)(float)(1.0 - dVar5) * dVar6 + dVar7) * 100.0);
    lVar2 = ((uVar3 & 0xffffffff) >> 0x1f) + (longlong)((int)uVar1 >> 0x1f) +
            (ulonglong)(uVar3 <= uVar1);
  }
  return lVar2;
}

