// rea decompile_all
// name: FUN_82e39458
// address: 0x82e39458
// body: available
// range: 0x82e39458-0x82e394d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82e39458(int param_1)

{
  uint uVar1;
  int iVar2;
  undefined1 auStack_60 [8];
  int local_58;
  
  if (param_1 != 0) {
    uVar1 = *(uint *)(param_1 + 0x6ee4);
    iVar2 = FUN_822c2840();
    if ((iVar2 != 0) &&
       (((*(short *)(iVar2 + 10) == 0x25f || (*(short *)(iVar2 + 10) == 0x26b)) &&
        (FUN_82efcac0(auStack_60,(ulonglong)uVar1 + 0x330,0x50), local_58 / 10 != 1)))) {
      return 1;
    }
  }
  return 0;
}

