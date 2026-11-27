// rea decompile_all
// name: FUN_82b7ace0
// address: 0x82b7ace0
// body: available
// range: 0x82b7ace0-0x82b7ad53 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c97e1aba3cbb9bc182d7d643536dda0225bc998f9c5fb49a9de91c362b9d3cb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdms_probe/seeds.tsv (sha256 16592469dc2eb7dcaaa351b94cecc9fc36f71c912a03b37cb8824b0fd8a4ff4d: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b7ace0(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  longlong lVar4;
  int iVar5;
  
  iVar1 = FUN_82efc904();
  iVar2 = iVar1 + 0x730;
  iVar3 = iVar1 + 0x220;
  lVar4 = 2;
  iVar5 = iVar1;
  do {
    func_0x82ce21e0(iVar5);
    func_0x82ce23d0(iVar3);
    func_0x82ce2c98(iVar2);
    func_0x82ce2e00(iVar5 + 0x3940);
    lVar4 = lVar4 + -1;
    iVar3 = iVar3 + 0x288;
    iVar2 = iVar2 + 0x1908;
    iVar5 = iVar5 + 0x110;
  } while (lVar4 != 0);
  func_0x82ce2e78(iVar1 + 0x3b60);
  func_0x82ce3050(iVar1 + 0x3df0);
  *(undefined4 *)(iVar1 + 0x447c) = 0;
  return;
}

