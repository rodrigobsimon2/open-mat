// rea decompile_all
// name: FUN_82e98480
// address: 0x82e98480
// body: available
// range: 0x82e98480-0x82e9862f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b9fb3608a10c48993a8d241a3def90780b5104470945d1f005eb3dc2597c15f6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/controller_bridge_probe/seeds.tsv (sha256 824074224d8643dd6a05a2c54188e6a497f47b5d8a7f9e2e0b04791076acdf84: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82e98480(undefined8 param_1,int param_2)

{
  int *piVar2;
  int iVar3;
  undefined8 uVar1;
  undefined4 uVar4;
  ulonglong uVar5;
  double dVar6;
  
  piVar2 = (int *)FUN_82efc90c();
  dVar6 = (double)func_0x82b97160(piVar2[1]);
  if (0.0 < dVar6) {
    return 0xffffffffffffffff;
  }
  *(undefined4 *)(piVar2[1] + 0x515c) = 0;
  iVar3 = func_0x82d70fe0(*(undefined4 *)(piVar2[1] + 0x5154));
  if (iVar3 == 0) goto LAB_82e98620;
  iVar3 = func_0x82c1cb68((ulonglong)(uint)piVar2[1] + 0x5220);
  if (iVar3 == -1) {
    iVar3 = piVar2[1];
    *(undefined4 *)(iVar3 + 0x5158) = 0xffffffff;
    *(undefined4 *)(iVar3 + 0x5154) = *(undefined4 *)(iVar3 + 0x429c);
LAB_82e98584:
    if (param_2 == 1) {
      iVar3 = func_0x82d72028(piVar2,*(undefined4 *)(piVar2[1] + 0x5154));
    }
    else {
      if (param_2 == 2) goto LAB_82e985b0;
      if (param_2 != 3) goto LAB_82e98620;
      iVar3 = func_0x82d720d8(piVar2,*(undefined4 *)(piVar2[1] + 0x5154));
    }
  }
  else {
    if (param_2 != 2) {
LAB_82e98520:
      uVar4 = func_0x82c1cb68((ulonglong)(uint)piVar2[1] + 0x5220);
      iVar3 = piVar2[1];
      *(undefined4 *)(iVar3 + 0x5154) = uVar4;
      *(undefined4 *)(iVar3 + 0x5158) = 0xffffffff;
      uVar4 = func_0x82c1cb98((ulonglong)(uint)piVar2[1] + 0x5220);
      *(undefined4 *)(piVar2[1] + 0x515c) = uVar4;
      uVar5 = (ulonglong)(uint)piVar2[1];
      func_0x82c1cbc0(uVar5 + 0x5220);
      func_0x82c1cbc0(uVar5 + 0x524c);
      func_0x82c1cbc0(uVar5 + 0x5278);
      goto LAB_82e98584;
    }
    uVar1 = func_0x82c1cb68((ulonglong)(uint)piVar2[1] + 0x5220);
    iVar3 = (**(code **)(*piVar2 + 0x34))(piVar2,uVar1);
    if (iVar3 == 0) goto LAB_82e98520;
LAB_82e985b0:
    iVar3 = (**(code **)(*piVar2 + 0x34))(piVar2,*(undefined4 *)(piVar2[1] + 0x5154));
  }
  if (iVar3 != 0) {
    iVar3 = piVar2[1];
    uVar4 = *(undefined4 *)(iVar3 + 0x5154);
    func_0x82c1cdf0(iVar3 + 0x5220,uVar4,1);
    func_0x82c1cdf0(iVar3 + 0x524c,uVar4,1);
    func_0x82c1cdf0(iVar3 + 0x5278,uVar4,1);
  }
LAB_82e98620:
  return (ulonglong)*(uint *)(piVar2[1] + 0x5154);
}

