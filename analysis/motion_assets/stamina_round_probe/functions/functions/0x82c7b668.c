// rea decompile_all
// name: FUN_82c7b668
// address: 0x82c7b668
// body: available
// range: 0x82c7b668-0x82c7b747 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ad3632c26a04bb52bb76c1ae6ddb703e19d8f6756f186d1a090c8e14becd8deb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/stamina_round_probe/seeds.tsv (sha256 ac4e09debff2139eda9fd233e5fc4bfc0a7e3806771a30a202edaaea5b39842c: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c7b668(undefined8 param_1,undefined8 param_2)

{
  float fVar1;
  int iVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  
  iVar2 = FUN_82efc90c();
  dVar5 = 0.0;
  if (0.0 < *(float *)(iVar2 + 0xfe8)) {
    dVar3 = (double)FUN_82ede7a8();
    dVar4 = (double)*(float *)(iVar2 + 0xf1c);
    FUN_82c79b98(-(double)(float)(dVar3 * (double)*(float *)(iVar2 + 0xfe8)),iVar2,param_2,1);
    *(float *)(iVar2 + 0xfe8) =
         (float)(dVar4 - (double)*(float *)(iVar2 + 0xf1c)) + *(float *)(iVar2 + 0xfe8);
  }
  dVar4 = (double)*(float *)(iVar2 + 0xf14);
  dVar3 = (double)*(float *)(iVar2 + 0xf1c);
  func_0x82c6fc28(*(undefined4 *)(iVar2 + 0xeec));
  FUN_82ee7c20(dVar4,dVar3,iVar2 + 0xdb0);
  FUN_82c79b98(iVar2,param_2,1);
  fVar1 = *(float *)(iVar2 + 0xf1c);
  *(float *)(iVar2 + 0xf14) = fVar1;
  *(float *)(iVar2 + 0xf20) = fVar1;
  fVar1 = (float)(dVar3 - (double)fVar1) + *(float *)(iVar2 + 0xfe8);
  *(float *)(iVar2 + 0xfe8) = fVar1;
  if ((double)fVar1 < dVar5) {
    *(float *)(iVar2 + 0xfe8) = (float)dVar5;
  }
  return;
}

