// rea decompile_all
// name: FUN_82c5d490
// address: 0x82c5d490
// body: available
// range: 0x82c5d490-0x82c5d537 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82c5d490(int param_1)

{
  ushort uVar1;
  int iVar2;
  ulonglong uVar3;
  
  uVar1 = *(ushort *)(param_1 + 0x563c);
  uVar3 = (ulonglong)uVar1;
  if (((99 < (short)uVar1) && ((short)uVar1 < 0x8e)) ||
     ((199 < (short)uVar1 && ((short)uVar1 < 0xfe)))) goto LAB_82c5d500;
  if ((short)uVar1 < 300) {
    if (399 < (short)uVar1) goto LAB_82c5d4e8;
  }
  else {
    if ((short)uVar1 < 400) goto LAB_82c5d500;
LAB_82c5d4e8:
    if ((short)uVar1 < 500) goto LAB_82c5d500;
  }
  if ((short)uVar1 < 1000) {
    return uVar3;
  }
  if (0x3e9 < (short)uVar1) {
    return uVar3;
  }
LAB_82c5d500:
  iVar2 = FUN_82b9a478(param_1,1);
  if (iVar2 != 0) {
    uVar3 = (ulonglong)(short)(uVar1 | 1);
  }
  return uVar3;
}

