// rea decompile_all
// name: FUN_82dc8048
// address: 0x82dc8048
// body: available
// range: 0x82dc8048-0x82dc818b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82dc8048(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined4 uVar1;
  undefined8 uVar2;
  int iVar5;
  longlong lVar3;
  undefined8 uVar4;
  int *piVar6;
  undefined8 uVar7;
  
  uVar2 = FUN_82efc900();
  uVar7 = 0;
  iVar5 = func_0x82d72028(param_2,param_3);
  piVar6 = (int *)param_2;
  if (iVar5 == 0) {
    iVar5 = (**(code **)(*piVar6 + 0x1b0))(param_2,param_3);
    if (iVar5 == 0) goto LAB_82dc8158;
  }
  else {
    iVar5 = FUN_82ec55c0(param_2);
    if (iVar5 != 0) {
      FUN_82ec55c0(param_2);
      iVar5 = FUN_82ba4bd8();
      if (iVar5 != 0) {
        FUN_82ec55c0(param_2);
        lVar3 = FUN_82ba4bd8();
        uVar4 = FUN_82ec55c0(param_2);
        iVar5 = entry(uVar4,lVar3 + 0x330);
        if (iVar5 != 0) {
          FUN_82ec55c0(param_2);
          lVar3 = FUN_82ba4bd8();
          uVar4 = FUN_82ec55c0(param_2);
          iVar5 = entry(uVar4,lVar3 + 0x330);
          if (*(short *)(iVar5 + 8) == 0x1f6) {
            uVar4 = FUN_82ec55c0(param_2);
            iVar5 = func_0x82dc44a8(param_2,uVar4);
            if (iVar5 != 0) goto LAB_82dc8158;
          }
        }
      }
    }
  }
  iVar5 = piVar6[1];
  uVar1 = *(undefined4 *)(iVar5 + 0x7304);
  uVar7 = FUN_82ec55c0(param_2);
  uVar7 = func_0x82dc21c8(iVar5,uVar7,uVar1);
LAB_82dc8158:
  func_0x82d86ed0(uVar2,*(undefined4 *)(piVar6[1] + 0x552c),param_3,param_4,uVar7,1,0,0);
  return uVar2;
}

