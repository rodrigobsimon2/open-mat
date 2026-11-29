// rea decompile_all
// name: FUN_82cd2d10
// address: 0x82cd2d10
// body: available
// range: 0x82cd2d10-0x82cd2dc7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f17ed084479d905892c20e2ccf421ca34ca8184ad59b4ac513f7d3b7085740f0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam4_probe/seeds.tsv (sha256 e6d2337e54b889657ccf4f53c3cd48b4f1cc0a7614952a5ac33df61b30c3fbd3: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cd2d10(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  *(undefined4 *)(param_1 + 0x128) = 0;
  *(undefined4 *)(param_1 + 0x120) = 0;
  *(undefined4 *)(param_1 + 300) = 0x3f800000;
  *(undefined4 *)(param_1 + 0x124) = 0;
  *(undefined4 *)(param_1 + 0x130) = 0x3f800000;
  *(undefined4 *)(param_1 + 0x134) = 0x42480000;
  *(undefined4 *)(param_1 + 0x148) = 0;
  *(undefined4 *)(param_1 + 0x144) = 0;
  *(undefined4 *)(param_1 + 0x140) = 0;
  *(undefined4 *)(param_1 + 0x14c) = 0x3f800000;
  uVar1 = func_0x82ee5be8(0);
  *(undefined4 *)(param_1 + 0x150) = uVar1;
  iVar2 = func_0x82ee5be8(1);
  *(float *)(param_1 + 0x154) = (float)(longlong)iVar2;
  iVar2 = func_0x82ee5be8(2);
  *(float *)(param_1 + 0x158) = (float)(longlong)iVar2;
  return;
}

