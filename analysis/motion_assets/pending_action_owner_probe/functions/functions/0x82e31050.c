// rea decompile_all
// name: FUN_82e31050
// address: 0x82e31050
// body: available
// range: 0x82e31050-0x82e31137 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62109bd6809abf6b59ac4a535f3bf349d0a28f4992ec69a528b65b70299375fe
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/pending_action_owner_probe/seeds.tsv (sha256 efeb2dc18eec61b843d3c97ba071e6065cceeb97edfd62d844b5c7cd32334283: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e31050(ulonglong param_1)

{
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  if ((param_1 & 0xffffffff) != 0) {
    local_58 = 0;
    local_60 = 0xffffffff;
    local_50 = 0;
    local_5c = 2;
    local_44 = 0;
    local_54 = 0xffffffff;
    local_4c = 0;
    local_48 = 0;
    local_40 = 8;
    local_3c = 1;
    local_38 = 0;
    local_34 = 0xffffffff;
    local_30 = 0;
    local_2c = 0;
    local_28 = 0;
    local_24 = 0xffffffff;
    local_20 = 0xffffffff;
    local_1c = 0xffffffff;
    local_18 = 0;
    local_14 = 0;
    FUN_82efcac0(param_1 + 0x65a0,&local_60,0x50);
    func_0x82d77198(param_1,8);
    func_0x82d77198(param_1,10);
    func_0x82d77198(param_1,0xc);
    func_0x82d77198(param_1,0xd);
    func_0x82d77198(param_1,0xe);
  }
  return;
}

