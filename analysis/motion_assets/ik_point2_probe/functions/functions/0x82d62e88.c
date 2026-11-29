// rea decompile_all
// name: FUN_82d62e88
// address: 0x82d62e88
// body: available
// range: 0x82d62e88-0x82d62f07 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ee2722f7270572a97a7a9d3ea8d2a63d2fa3a03296b9497cec0faf7c9b4049be
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ik_point2_probe/seeds.tsv (sha256 5acc66f1e74851eb84a8a23c824384cf9ffc65a01c4ce784cd97e8ca9e753cf5: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d62e88(int param_1,uint param_2,ulonglong param_3,undefined2 param_4)

{
  int iVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  
  if (param_2 < 4) {
    iVar1 = *(int *)(param_1 + 0xf0) + param_2 * 0x14;
    uVar3 = (ulonglong)*(uint *)(iVar1 + 0x10);
    if ((uVar3 != 0) && ((param_3 & 0xffff) < (ulonglong)*(ushort *)(iVar1 + 0xc))) {
      uVar2 = func_0x82ed9f60(((param_3 & 0xffff) + (param_3 & 0xffff) * 2) * 4 + uVar3,param_4);
      return uVar2;
    }
  }
  return 0;
}

