// rea decompile_all
// name: FUN_82cf1340
// address: 0x82cf1340
// body: available
// range: 0x82cf1340-0x82cf141b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2b4895d64b3263dd4592e38dc557eaafa2ba2b7eeb106e303d0a6e94041c315f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest_probe/seeds.tsv (sha256 046195926b4c22ac094930d73c667c68c6adc7e696e5b35323b420adfaf24d85: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cf1340(int *param_1,int param_2)

{
  if (param_2 < 0x1fb) {
    if (param_2 == 0x1fa) {
      func_0x82cee9f0(param_1);
    }
    else {
      if (param_2 != 0x74) {
        if (param_2 == 0xdb) {
          func_0x82cee720(param_1);
          *(undefined4 *)(*param_1 + 0x3ef4) = 1;
          goto LAB_82cf13f4;
        }
        if (param_2 != 0x13f) goto LAB_82cf13f4;
        if ((*(uint *)(*param_1 + 0x3d70) & 0x4000) == 0) {
          func_0x82cee870();
          *(undefined4 *)(*param_1 + 0x3ef8) = 1;
          goto LAB_82cf13f4;
        }
      }
      func_0x82cee528(param_1);
    }
  }
  else if (param_2 == 0x2716) {
    func_0x82ceeca8(param_1);
  }
  else if (param_2 == 0x277a) {
    func_0x82ceef70(param_1);
  }
LAB_82cf13f4:
  func_0x82746b40(*(undefined4 *)(*param_1 + 0x3dbc),0);
  return 0;
}

