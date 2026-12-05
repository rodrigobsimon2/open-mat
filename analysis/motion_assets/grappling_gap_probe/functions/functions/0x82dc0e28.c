// rea decompile_all
// name: FUN_82dc0e28
// address: 0x82dc0e28
// body: available
// range: 0x82dc0e28-0x82dc0ef7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82dc0e28(undefined8 param_1,undefined8 param_2,int param_3)

{
  short sVar1;
  int iVar2;
  undefined8 uVar3;
  int iVar4;
  undefined1 auStack_70 [4];
  int local_6c;
  
  FUN_82efc90c();
  iVar2 = *(int *)((int)param_2 + 0x6f14);
  FUN_82efcac0(auStack_70,iVar2 + 0x330,0x50);
  if (local_6c == 3) {
    uVar3 = FUN_82b9c7e8(param_2,auStack_70);
    iVar4 = func_0x82b97330(param_2,uVar3);
  }
  else {
    uVar3 = func_0x82b994e8();
    iVar4 = FUN_82b99578(param_2,uVar3);
  }
  if ((((iVar4 == 0) ||
       (((sVar1 = *(short *)(iVar4 + 8), sVar1 != 0x1f6 && (sVar1 != 0x202)) && (sVar1 != 0x20d))))
      || ((param_3 != 0 && ((*(int *)(iVar2 + 0x580) != 0 || (*(int *)(iVar2 + 0x57c) != 0)))))) ||
     ((*(int *)(iVar2 + 0x88) != 0 || (uVar3 = 1, *(int *)((int)param_2 + 0x5ddc) != 0)))) {
    uVar3 = 0;
  }
  return uVar3;
}

