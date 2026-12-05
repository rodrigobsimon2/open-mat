// rea decompile_all
// name: FUN_82dcf808
// address: 0x82dcf808
// body: available
// range: 0x82dcf808-0x82dcf9e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


char FUN_82dcf808(undefined8 param_1,undefined8 param_2)

{
  int *piVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  double dVar7;
  double dVar8;
  
  iVar3 = FUN_82efc8fc();
  iVar4 = func_0x82c8be48();
  if (((*(int *)(iVar3 + 0x39f4) != 0) &&
      (iVar5 = func_0x82df8420(*(int *)(iVar3 + 0x39f4),0,0,1), iVar5 != 0)) &&
     (*(int *)(iVar4 + 0x80) == 0)) {
    func_0x82e61ad8(iVar4 + 0x74);
  }
  iVar5 = *(int *)(iVar4 + 200);
  if ((*(int *)(iVar4 + 0x88) != 0) || (bVar2 = true, *(int *)(iVar4 + 0x84) != 0)) {
    bVar2 = false;
  }
  iVar6 = FUN_82b9eba8(iVar3,0);
  if (((*(int *)(iVar4 + 0x164) != 0) || (*(int *)(iVar4 + 0x8c) != 0)) ||
     ((iVar6 == 0 && ((iVar5 == iVar5 + -1 + (uint)(iVar5 == 0) && (!bVar2)))))) {
    return '\x04';
  }
  piVar1 = *(int **)(iVar3 + 0x6f14);
  dVar8 = (double)(float)piVar1[0xc];
  dVar7 = (double)(longlong)(*(int *)(*(int *)(piVar1[0x130] + 0x14) + 0x60) >> 0x19);
  if (dVar7 < 0.0) {
    dVar7 = (double)(**(code **)(*piVar1 + 0x30))(piVar1,0);
  }
  iVar3 = func_0x82c63240(param_2);
  if ((iVar3 == 0) && (dVar7 <= dVar8)) {
    if (*(int *)(iVar4 + 200) == 3) {
      return '\x03';
    }
    if ((iVar6 != 0) || (*(int *)(iVar4 + 0x80) != 0)) {
      return '\x01';
    }
    if (*(int *)(iVar4 + 200) == 2) {
      iVar3 = FUN_82e62378(iVar4 + 0xc0);
      iVar4 = FUN_82e61e20(iVar4 + 0xc0);
      return (iVar4 != iVar3) + '\x01';
    }
  }
  return '\0';
}

