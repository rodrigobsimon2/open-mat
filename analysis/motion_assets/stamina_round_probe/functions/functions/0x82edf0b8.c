// rea decompile_all
// name: FUN_82edf0b8
// address: 0x82edf0b8
// body: available
// range: 0x82edf0b8-0x82edf1bb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ad3632c26a04bb52bb76c1ae6ddb703e19d8f6756f186d1a090c8e14becd8deb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/stamina_round_probe/seeds.tsv (sha256 ac4e09debff2139eda9fd233e5fc4bfc0a7e3806771a30a202edaaea5b39842c: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82edf0b8(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  uint uVar1;
  int iVar2;
  longlong lVar3;
  ulonglong uVar4;
  undefined *puVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  
  puVar5 = &DAT_83541fe0;
  if (cRam83574906 == '\x01') {
    lVar3 = 0;
  }
  else {
    dVar6 = (double)FUN_82edec50();
    dVar7 = (double)FUN_82ede860(param_3);
    if ((puVar5[0x32922] == '\x01') || (puVar5[0x32922] == '\x02')) {
      iVar2 = DAT_83576fd0[1];
    }
    else {
      iVar2 = *DAT_83576fd0;
    }
    dVar8 = (double)*(float *)(iVar2 + 0x170);
    uVar4 = func_0x82ecf7e8(0x18,0);
    uVar4 = uVar4 + ((uVar4 & 0xffffffff) / 100) * -100;
    uVar1 = (uint)((float)((double)(float)(1.0 - dVar6) * dVar7 + dVar8) * 100.0);
    lVar3 = ((uVar4 & 0xffffffff) >> 0x1f) + (longlong)((int)uVar1 >> 0x1f) +
            (ulonglong)(uVar4 <= uVar1);
  }
  return lVar3;
}

