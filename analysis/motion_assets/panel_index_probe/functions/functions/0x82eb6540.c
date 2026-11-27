// rea decompile_all
// name: FUN_82eb6540
// address: 0x82eb6540
// body: available
// range: 0x82eb6540-0x82eb661f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 948d4fffae072beaac5e85bb59b019ec5350af8148bb8742cfc5f9c7753e3250
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/panel_index_probe/seeds.tsv (sha256 cb33017816bdc46eb65934a708c2e81620354794e3c547174a69f44f353de3de: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82eb6540(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined4 uVar1;
  int *piVar5;
  undefined8 uVar2;
  int iVar6;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined1 auStack_80 [128];
  
  piVar5 = (int *)FUN_82efc904();
  FUN_82eb63a0();
  uVar2 = func_0x82e749e8(piVar5,param_2,param_3,param_4);
  if (piVar5[0x199] == 0) {
    FUN_82efcac0(auStack_80,(ulonglong)(uint)piVar5[0x1bb9] + 0x330,0x50);
    iVar6 = func_0x822c1278(piVar5,auStack_80);
    uVar1 = DAT_835331a0;
    if ((iVar6 == 0) || ((*(short *)(iVar6 + 10) != 0x25e && (*(short *)(iVar6 + 10) != 0x26e)))) {
      uVar3 = func_0x82c5d3e8(piVar5);
      uVar4 = (**(code **)(*piVar5 + 0x17c))(piVar5);
      iVar6 = func_0x82e08dd0(uVar1,iVar6,uVar3,uVar4);
      if (iVar6 != 0) {
        func_0x82e0ab40(uVar1);
      }
    }
  }
  return uVar2;
}

