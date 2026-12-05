// rea decompile_all
// name: FUN_82dd0cc8
// address: 0x82dd0cc8
// body: available
// range: 0x82dd0cc8-0x82dd0dc7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82dd0cc8(void)

{
  undefined4 *puVar2;
  int iVar3;
  ulonglong uVar1;
  int iVar4;
  
  puVar2 = (undefined4 *)FUN_82efc90c();
  puVar2[0x5b] = 0;
  if ((float)puVar2[0x5a] <= 0.0) {
    iVar3 = (**(code **)(*(int *)*puVar2 + 0xbc))();
    if (((-1 < iVar3) && (iVar3 < 10)) &&
       (iVar3 = *(int *)((iVar3 + 0x5f) * 4 + DAT_83574a08), iVar3 != 0)) {
      uVar1 = FUN_82ba4bd8(iVar3);
      if ((((uVar1 & 0xffffffff) != 0) && (iVar4 = FUN_82b9c870(iVar3,uVar1 + 0x330), iVar4 != 0))
         && ((*(uint *)(iVar4 + 0x48) & 0xf000) == 0x1000)) {
        puVar2[0x5b] = 1;
      }
      iVar4 = FUN_82b9eba8(iVar3,0);
      if (((iVar4 != 0) && (iVar3 = FUN_82ba4e48(iVar3), iVar3 != 0)) &&
         ((*(int *)(iVar3 + 0x580) == 0 && (*(int *)(iVar3 + 0x57c) == 0)))) {
        puVar2[0x5b] = 1;
      }
    }
  }
  else {
    puVar2[0x5b] = 1;
  }
  return;
}

