// rea decompile_all
// name: FUN_82d60fa0
// address: 0x82d60fa0
// body: available
// range: 0x82d60fa0-0x82d61077 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d60fa0(int *param_1,undefined8 param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  longlong lVar6;
  
  iVar2 = FUN_827a4b28(param_2,0,0,0);
  *param_1 = iVar2;
  uVar1 = *(uint *)(iVar2 + 0xc);
  param_1[2] = uVar1;
  lVar6 = ((ulonglong)uVar1 & 0x3fffffff) << 2;
  if (0x3fffffff < uVar1) {
    lVar6 = -1;
  }
  iVar2 = func_0x8279d3b0();
  if (iVar2 == 0) {
    iVar2 = func_0x8279dd90((lVar6 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar2 = func_0x8279cf88(lVar6);
  }
  iVar4 = 0;
  param_1[1] = iVar2;
  if (0 < param_1[2]) {
    iVar2 = 0;
    iVar5 = 0;
    do {
      iVar4 = iVar4 + 1;
      iVar3 = *(int *)(*param_1 + 0x10) + iVar5;
      iVar5 = iVar5 + 0xa0;
      *(int *)(param_1[1] + iVar2) = iVar3;
      iVar2 = iVar2 + 4;
    } while (iVar4 < param_1[2]);
  }
  return;
}

