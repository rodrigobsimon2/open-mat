// rea decompile_all
// name: FUN_82d72c00
// address: 0x82d72c00
// body: available
// range: 0x82d72c00-0x82d72cd3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: af72e3baa40aa3153619e598a2eff0e2fcb7ef3b7936a29ce2fdb5c0b5161a59
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_role_probe/seeds.tsv (sha256 af85dcb7cb629f2d22cd25d565646c41e237cb97fae54e7a6c47eaf3230629ac: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d72c00(undefined8 param_1,int param_2)

{
  bool bVar1;
  
  if (param_2 < 0) goto LAB_82d72cc0;
  if ((999 < param_2) && (param_2 < 0x3f2)) {
    return 1;
  }
  if ((param_2 < 0x456) || (0x45f < param_2)) {
    if (param_2 < 0x42e) {
      if (0x437 < param_2) goto LAB_82d72c50;
      if (0x441 < param_2) goto LAB_82d72c68;
      if (1099 < param_2) goto LAB_82d72c80;
LAB_82d72c90:
      if ((param_2 < 0x424) || (bVar1 = true, 0x42d < param_2)) {
        bVar1 = false;
      }
    }
    else if (param_2 < 0x438) {
      bVar1 = true;
    }
    else {
LAB_82d72c50:
      if (param_2 < 0x442) {
        bVar1 = true;
      }
      else {
LAB_82d72c68:
        if (param_2 < 0x44c) {
          bVar1 = true;
        }
        else {
LAB_82d72c80:
          if (0x455 < param_2) goto LAB_82d72c90;
          bVar1 = true;
        }
      }
    }
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    return 1;
  }
  if ((0x45f < param_2) && (param_2 < 0x46a)) {
    return 1;
  }
LAB_82d72cc0:
  if (param_2 == 2000) {
    return 1;
  }
  return 0;
}

