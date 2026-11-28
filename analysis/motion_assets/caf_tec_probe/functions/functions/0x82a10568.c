// rea decompile_all
// name: FUN_82a10568
// address: 0x82a10568
// body: available
// range: 0x82a10568-0x82a105ef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a96dd742fea14ec12719f593355c3e8ce0c53eb8f6604db7b57c2c046421a4ee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_tec_probe/seeds.tsv (sha256 6349034c551bbdfa6bde9ee37bdb753d7fa07d6ffd2be5948f93ab41582b718a: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82a10568(int param_1)

{
  undefined4 local_20;
  int local_1c;
  
  local_1c = 0;
  local_20 = 0;
  func_0x82a99a48(param_1,0xffffffff821033d4,0,&local_1c,&local_20);
  if ((undefined4 *)**(int **)(param_1 + 0x40c) == (undefined4 *)0x0) {
    local_20 = 0;
  }
  else {
    local_20 = *(undefined4 *)**(int **)(param_1 + 0x40c);
  }
  local_1c = local_1c + 1;
  func_0x82a999a0(param_1);
  return;
}

