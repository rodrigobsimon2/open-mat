// rea decompile_all
// name: FUN_82ce9f20
// address: 0x82ce9f20
// body: available
// range: 0x82ce9f20-0x82ce9ff7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2b4895d64b3263dd4592e38dc557eaafa2ba2b7eeb106e303d0a6e94041c315f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest_probe/seeds.tsv (sha256 046195926b4c22ac094930d73c667c68c6adc7e696e5b35323b420adfaf24d85: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ce9f20(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  int iVar5;
  
  piVar2 = (int *)FUN_82efc904();
  iVar1 = DAT_8335d5b0;
  if (DAT_8335d5b0 != 0) {
    func_0x8231e350(DAT_8335d5b0,0xffffffff83541eac,0xffffffffffffffff);
    iVar3 = 0;
    iVar5 = 0x17c;
    lVar4 = -0x7cabde68;
    do {
      if (((-1 < iVar3) && (iVar3 < 10)) && (*(int *)(iVar5 + *piVar2) != 0)) {
        func_0x82b966a8(*(int *)(iVar5 + *piVar2),lVar4);
      }
      iVar5 = iVar5 + 4;
      iVar3 = iVar3 + 1;
      lVar4 = lVar4 + 0x50e8;
    } while (iVar5 < 0x1a4);
    func_0x8231cc70(iVar1);
    func_0x8231b4a8(iVar1);
    func_0x82319ea8(iVar1);
    func_0x8231d018(iVar1);
    iVar3 = func_0x82ecfb38();
    if (iVar3 != 0) {
      func_0x8231ac80(iVar1);
      func_0x82318918(iVar1);
    }
    func_0x8231a190(iVar1,DAT_83577434);
  }
  return;
}

