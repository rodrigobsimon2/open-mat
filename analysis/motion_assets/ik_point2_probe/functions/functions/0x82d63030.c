// rea decompile_all
// name: FUN_82d63030
// address: 0x82d63030
// body: available
// range: 0x82d63030-0x82d63147 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ee2722f7270572a97a7a9d3ea8d2a63d2fa3a03296b9497cec0faf7c9b4049be
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ik_point2_probe/seeds.tsv (sha256 5acc66f1e74851eb84a8a23c824384cf9ffc65a01c4ce784cd97e8ca9e753cf5: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d63030(undefined8 param_1,undefined8 param_2)

{
  int iVar2;
  undefined8 uVar1;
  
  iVar2 = func_0x82cf9e98(param_2);
  if ((iVar2 == 0) && (iVar2 = func_0x82cfa410(param_2), iVar2 == 0)) {
    iVar2 = func_0x82cf9f60(param_2);
    if ((iVar2 == 0) && (iVar2 = func_0x82cf9fb0(param_2), iVar2 == 0)) {
      iVar2 = func_0x82cfa0a0(param_2);
      if ((iVar2 == 0) && (iVar2 = func_0x82cfa118(param_2), iVar2 == 0)) {
        iVar2 = func_0x82cfa000(param_2);
        if ((((iVar2 == 0) && (iVar2 = func_0x82cfa190(param_2), iVar2 == 0)) &&
            (iVar2 = func_0x82cfa230(param_2), iVar2 == 0)) &&
           (((iVar2 = func_0x82cfa050(param_2), iVar2 == 0 &&
             (iVar2 = func_0x82cfa1e0(param_2), iVar2 == 0)) &&
            (iVar2 = func_0x82cfa280(param_2), iVar2 == 0)))) {
          uVar1 = 0;
        }
        else {
          uVar1 = 0x46;
        }
      }
      else {
        uVar1 = 0x50;
      }
    }
    else {
      uVar1 = 0x5a;
    }
  }
  else {
    uVar1 = 100;
  }
  return uVar1;
}

