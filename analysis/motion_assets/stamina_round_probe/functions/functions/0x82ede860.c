// rea decompile_all
// name: FUN_82ede860
// address: 0x82ede860
// body: available
// range: 0x82ede860-0x82ede977 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ad3632c26a04bb52bb76c1ae6ddb703e19d8f6756f186d1a090c8e14becd8deb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/stamina_round_probe/seeds.tsv (sha256 ac4e09debff2139eda9fd233e5fc4bfc0a7e3806771a30a202edaaea5b39842c: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82ede860(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  float fVar5;
  float *pfVar6;
  float afStack_20 [3];
  int iStack_14;
  float fStack_10;
  int iStack_c;
  
  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
    iVar1 = DAT_83576fd0[1];
  }
  else {
    iVar1 = *DAT_83576fd0;
  }
  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
    iVar2 = DAT_83576fd0[1];
  }
  else {
    iVar2 = *DAT_83576fd0;
  }
  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
    iVar3 = DAT_83576fd0[1];
  }
  else {
    iVar3 = *DAT_83576fd0;
  }
  afStack_20[0] = *(float *)(iVar3 + 0xe0);
  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
    iVar4 = DAT_83576fd0[1];
  }
  else {
    iVar4 = *DAT_83576fd0;
  }
  _fStack_10 = CONCAT44(*(float *)(iVar4 + 0xe4),*(int *)(iVar1 + 0xd8));
  pfVar6 = afStack_20;
  fVar5 = ((float)(longlong)param_1 - (float)(longlong)*(int *)(iVar1 + 0xd8)) *
          *(float *)(iVar2 + 0xdc) + 1.0;
  stack0xffffffe8 = CONCAT44(fVar5,param_1);
  if (fVar5 <= *(float *)(iVar3 + 0xe0)) {
    pfVar6 = afStack_20 + 2;
  }
  if (*pfVar6 < *(float *)(iVar4 + 0xe4)) {
    pfVar6 = &fStack_10;
  }
  return (double)*pfVar6;
}

