// rea decompile_all
// name: FUN_82d62a30
// address: 0x82d62a30
// body: available
// range: 0x82d62a30-0x82d62a83 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ee2722f7270572a97a7a9d3ea8d2a63d2fa3a03296b9497cec0faf7c9b4049be
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ik_point2_probe/seeds.tsv (sha256 5acc66f1e74851eb84a8a23c824384cf9ffc65a01c4ce784cd97e8ca9e753cf5: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d62a30(undefined8 param_1,undefined8 param_2)

{
  int iVar1;
  longlong lVar2;
  int iVar3;
  
  iVar1 = FUN_82efc908();
  iVar3 = 0;
  if (0 < *(int *)(iVar1 + 0x30)) {
    lVar2 = 0;
    do {
      func_0x8293b610((ulonglong)*(uint *)(iVar1 + 0x14) + lVar2,param_2);
      iVar3 = iVar3 + 1;
      lVar2 = lVar2 + 0x2c;
    } while (iVar3 < *(int *)(iVar1 + 0x30));
  }
  return;
}

