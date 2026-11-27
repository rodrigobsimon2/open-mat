// rea decompile_all
// name: entry
// address: 0x82bdc8a0
// body: available
// range: 0x82bdc8a0-0x82bdc94f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 948d4fffae072beaac5e85bb59b019ec5350af8148bb8742cfc5f9c7753e3250
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/panel_index_probe/seeds.tsv (sha256 cb33017816bdc46eb65934a708c2e81620354794e3c547174a69f44f353de3de: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  int iVar6;
  ulonglong uVar5;
  undefined1 auStack_50 [80];
  
  FUN_82efc908();
  func_0x82dfc2e0();
  uVar3 = func_0x8279c638();
  uVar4 = func_0x8279c6c8();
  func_0x8279d358(uVar3);
  iVar2 = iRam835749f0;
  if (((iRam835749f0 != 0) &&
      (iVar6 = func_0x8224a5b8(iRam835749f0,0xffffffff82136768,auStack_50), iVar6 != 0)) &&
     (uVar5 = func_0x8224c598(iVar2,auStack_50,0), (uVar5 & 0xffffffff) != 0)) {
    if (DAT_835331a0 != 0) {
      uVar1 = *(undefined4 *)(DAT_835331a0 + 200);
      uVar3 = func_0x82249e18();
      func_0x829f93f0(uVar1,uVar3);
    }
    func_0x8224bc88(iRam835749f0,uVar5);
  }
  func_0x8279d358(uVar4);
  return;
}

