// rea decompile_all
// name: FUN_827e3a98
// address: 0x827e3a98
// body: available
// range: 0x827e3a98-0x827e3b57 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62d6050f46d011a795ae8d58c3e6683ad03ba80913213c4afb0910b08a26dfd8
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure4_probe/seeds.tsv (sha256 03e331685e061c1862db5c375b2a4a688326845b4a3879641a608f484be999f2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827e3a98(void)

{
  int iVar4;
  undefined8 uVar1;
  ulonglong uVar2;
  undefined4 uVar5;
  int iVar6;
  undefined8 uVar3;
  
  iVar4 = FUN_82efc90c();
  uVar5 = *(undefined4 *)(iVar4 + 0xfc);
  uVar1 = func_0x8279c6c8();
  func_0x8279d358(uVar5);
  if (*(int *)(iVar4 + 0x108) == 0) {
    uVar2 = func_0x82220188(0xc);
    if ((uVar2 & 0xffffffff) == 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = func_0x827ee5f8(uVar2,1);
    }
    *(undefined4 *)(iVar4 + 0x108) = uVar5;
  }
  iVar6 = func_0x8279d3b0();
  if (iVar6 == 0) {
    uVar2 = func_0x8279dd90(6,1);
  }
  else {
    uVar2 = func_0x8279cf88(0x5c);
  }
  if ((uVar2 & 0xffffffff) == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = func_0x8224cfc0(uVar2,0x20,0xffffffff82011d38,1,0x15);
  }
  func_0x827ee520(*(undefined4 *)(iVar4 + 0x108),0,uVar3);
  func_0x8279d358(uVar1);
  return;
}

