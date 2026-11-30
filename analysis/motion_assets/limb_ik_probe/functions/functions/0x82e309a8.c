// rea decompile_all
// name: FUN_82e309a8
// address: 0x82e309a8
// body: available
// range: 0x82e309a8-0x82e30a47 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0530d65d02b0d1ffc0597cffc97e7f1064e07c598c3304b2d4040188dd9c509e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/limb_ik_probe/seeds.tsv (sha256 46890a32751cea1e9eb32d2e9be911c7f14806accd341b62bb550085465a20d2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e309a8(int param_1,int param_2,undefined8 param_3,undefined8 param_4)

{
  uint uVar1;
  undefined1 auStack_50 [56];
  
  uVar1 = *(uint *)(param_2 + 8) & 0xf;
  if (uVar1 < 2) {
    if ((*(uint *)(param_2 + 0xc) & 0x1e000000) < 0x4000000) {
      if ((int)param_4 != 0) {
        uVar1 = (*(uint *)(param_2 + 8) - 1 & 1) + (*(uint *)(param_2 + 8) & 0xe);
      }
      FUN_82e30850(param_1,auStack_50,param_2,param_3,param_4);
      func_0x82ec3a90(*(undefined4 *)((uVar1 + 3) * 4 + param_1),auStack_50,1);
    }
  }
  return;
}

