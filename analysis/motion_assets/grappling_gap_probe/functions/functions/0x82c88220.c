// rea decompile_all
// name: FUN_82c88220
// address: 0x82c88220
// body: available
// range: 0x82c88220-0x82c88337 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


char FUN_82c88220(uint param_1,int *param_2,int param_3)

{
  bool bVar1;
  ushort uVar2;
  int iVar3;
  char cVar4;
  
  if ((2 < param_1) && (param_1 != 5)) {
    return '\x18';
  }
  if (param_3 == 0) {
    return '\x18';
  }
  uVar2 = *(ushort *)(param_3 + 8);
  if (uVar2 < 0x1e) {
    if (uVar2 == 0x1d) {
      return '\x03';
    }
    if (uVar2 == 3) {
      return '\0';
    }
    if (uVar2 == 4) {
LAB_82c8827c:
      cVar4 = '\x02';
      goto LAB_82c882b0;
    }
    bVar1 = uVar2 == 5;
  }
  else {
    if (uVar2 == 0x192) {
      return '\0';
    }
    if (uVar2 == 0x193) goto LAB_82c8827c;
    bVar1 = uVar2 == 0x194;
  }
  if (!bVar1) {
    return '\x18';
  }
  cVar4 = '\x01';
LAB_82c882b0:
  if (((DAT_83574a08 == 0) || (iVar3 = (**(code **)(*param_2 + 0xbc))(param_2), iVar3 < 0)) ||
     (9 < iVar3)) {
    iVar3 = 0;
  }
  else {
    iVar3 = *(int *)((iVar3 + 0x5f) * 4 + DAT_83574a08);
  }
  if (iVar3 != 0) {
    cVar4 = (*(int *)(iVar3 + 0xf70) != 1) + '\x01';
  }
  return cVar4;
}

