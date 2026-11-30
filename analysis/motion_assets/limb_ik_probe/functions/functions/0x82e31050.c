// rea decompile_all
// name: FUN_82e31050
// address: 0x82e31050
// body: available
// range: 0x82e31050-0x82e31137 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0530d65d02b0d1ffc0597cffc97e7f1064e07c598c3304b2d4040188dd9c509e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/limb_ik_probe/seeds.tsv (sha256 46890a32751cea1e9eb32d2e9be911c7f14806accd341b62bb550085465a20d2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e31050(ulonglong param_1)

{
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  
  if ((param_1 & 0xffffffff) != 0) {
    uStack_58 = 0;
    uStack_60 = 0xffffffff;
    uStack_50 = 0;
    uStack_5c = 2;
    uStack_44 = 0;
    uStack_54 = 0xffffffff;
    uStack_4c = 0;
    uStack_48 = 0;
    uStack_40 = 8;
    uStack_3c = 1;
    uStack_38 = 0;
    uStack_34 = 0xffffffff;
    uStack_30 = 0;
    uStack_2c = 0;
    uStack_28 = 0;
    uStack_24 = 0xffffffff;
    uStack_20 = 0xffffffff;
    uStack_1c = 0xffffffff;
    uStack_18 = 0;
    uStack_14 = 0;
    FUN_82efcac0(param_1 + 0x65a0,&uStack_60,0x50);
    func_0x82d77198(param_1,8);
    func_0x82d77198(param_1,10);
    func_0x82d77198(param_1,0xc);
    func_0x82d77198(param_1,0xd);
    func_0x82d77198(param_1,0xe);
  }
  return;
}

