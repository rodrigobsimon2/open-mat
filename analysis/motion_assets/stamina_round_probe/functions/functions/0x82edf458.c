// rea decompile_all
// name: FUN_82edf458
// address: 0x82edf458
// body: available
// range: 0x82edf458-0x82edf59b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ad3632c26a04bb52bb76c1ae6ddb703e19d8f6756f186d1a090c8e14becd8deb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/stamina_round_probe/seeds.tsv (sha256 ac4e09debff2139eda9fd233e5fc4bfc0a7e3806771a30a202edaaea5b39842c: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82edf458(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                     undefined8 param_5,longlong param_6,undefined8 param_7)

{
  int iVar1;
  longlong lVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  
  FUN_82efc90c();
  if (cRam83574906 == '\x01') {
    lVar2 = 0;
  }
  else {
    dVar5 = (double)FUN_82edf3b8();
    dVar6 = (double)FUN_82edef30(param_5,param_7);
    dVar7 = (double)FUN_82edf278(param_3,param_4);
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      iVar1 = DAT_83576fd0[1];
    }
    else {
      iVar1 = *DAT_83576fd0;
    }
    iVar1 = *(int *)(iVar1 + 0x194);
    uVar3 = func_0x82ecf7e8(0x1a,0);
    uVar3 = uVar3 + ((uVar3 & 0xffffffff) / 100) * -100;
    uVar4 = param_6 - (ulonglong)
                      (uint)(int)((float)((double)(float)(dVar7 / (double)(longlong)iVar1) * dVar6 +
                                         (double)(float)(1.0 - dVar5)) * -100.0);
    lVar2 = ((uVar3 & 0xffffffff) >> 0x1f) + (longlong)((int)uVar4 >> 0x1f) +
            (ulonglong)(uVar3 <= uVar4);
  }
  return lVar2;
}

