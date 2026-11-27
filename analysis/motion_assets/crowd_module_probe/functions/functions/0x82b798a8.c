// rea decompile_all
// name: FUN_82b798a8
// address: 0x82b798a8
// body: available
// range: 0x82b798a8-0x82b79bcb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b798a8(undefined8 param_1,undefined8 param_2)

{
  int *piVar4;
  int iVar5;
  ulonglong uVar1;
  int iVar6;
  undefined8 uVar2;
  undefined8 uVar3;
  int *piVar7;
  longlong lVar8;
  undefined1 auStack_50 [80];
  
  piVar4 = (int *)FUN_82efc908();
  iVar6 = DAT_835749f0;
  if (((DAT_835749f0 != 0) &&
      (iVar5 = func_0x8224a5b8(DAT_835749f0,0xffffffff82134ffc,auStack_50), iVar5 != 0)) &&
     (uVar1 = func_0x8224c598(iVar6,auStack_50,0), (uVar1 & 0xffffffff) != 0)) {
    iVar6 = func_0x82220188(0x30);
    if (iVar6 == 0) {
      iVar6 = 0;
    }
    else {
      iVar6 = func_0x82d60088();
    }
    piVar4[0x48] = iVar6;
    uVar2 = func_0x82249e18(uVar1);
    FUN_82d60670(piVar4[0x48],uVar2);
    func_0x8224bc88(DAT_835749f0,uVar1);
  }
  FUN_82b78f68(piVar4,param_2);
  FUN_82b72f40(piVar4,param_2);
  FUN_82b73470(piVar4,param_2);
  FUN_82b728f8(piVar4);
  FUN_82b77580(piVar4);
  FUN_82b78ac8(piVar4);
  FUN_82b71d88(piVar4 + 0xda08,piVar4[0xd866],piVar4 + 0xd867,piVar4 + 0xd9f4,param_2,0);
  FUN_82b73e40(piVar4);
  if (piVar4[0x6e] != 0) {
    func_0x8279dfd0(piVar4[0x6e],1);
  }
  piVar4[0x6e] = 0;
  iVar6 = func_0x82cc62f0(*(undefined4 *)(*piVar4 + 0x18),0x26);
  if (iVar6 != 0) {
    uVar2 = func_0x82cc62f0(*(undefined4 *)(*piVar4 + 0x18),0x26);
    func_0x827a4840(piVar4 + 0x70,uVar2,0x3f0);
    uVar2 = func_0x82cc62f0(*(undefined4 *)(*piVar4 + 0x18),0x26);
    uVar3 = func_0x82d56680(piVar4 + 0xd98e);
    func_0x827a4840(uVar3,uVar2,0x3f0);
    piVar4[0xb0] = 1;
    piVar4[0xb1] = 1;
    piVar4[0xb2] = 1;
  }
  uVar2 = func_0x82ed9990();
  uVar3 = func_0x8279c6c8();
  func_0x8279d358(uVar2);
  iVar6 = func_0x8279d3b0();
  if (iVar6 == 0) {
    iVar6 = func_0x8279dd90(2,1);
  }
  else {
    iVar6 = func_0x8279cf88(0x20);
  }
  if (iVar6 == 0) {
    iVar6 = 0;
  }
  else {
    iVar6 = FUN_82d61968();
  }
  piVar4[0x595] = iVar6;
  iVar6 = func_0x8279d3b0();
  if (iVar6 == 0) {
    iVar6 = func_0x8279dd90(2,1);
  }
  else {
    iVar6 = func_0x8279cf88(0x20);
  }
  if (iVar6 == 0) {
    iVar6 = 0;
  }
  else {
    iVar6 = FUN_82d61968();
  }
  piVar4[0x597] = iVar6;
  (**(code **)(*(int *)piVar4[0x595] + 4))((int *)piVar4[0x595],0x4380000043800000);
  iVar6 = (**(code **)(*(int *)piVar4[0x595] + 0x14))();
  piVar4[0x596] = iVar6;
  (**(code **)(*(int *)piVar4[0x597] + 4))((int *)piVar4[0x597],0x4380000043800000);
  iVar6 = (**(code **)(*(int *)piVar4[0x597] + 0x14))();
  piVar4[0x598] = iVar6;
  FUN_82b71208(piVar4);
  func_0x8279d358(uVar3);
  iVar6 = func_0x82cc62f0(*(undefined4 *)(*piVar4 + 0x18),0x34);
  if (iVar6 != 0) {
    uVar2 = func_0x82cc62f0(*(undefined4 *)(*piVar4 + 0x18),0x34);
    FUN_82d612f0(piVar4 + 0x17c,uVar2);
  }
  lVar8 = 0x20;
  piVar4[0x585] = piVar4[0x58c];
  piVar7 = piVar4 + 0x11d03;
  piVar4[0x586] = piVar4[0x58e];
  do {
    iVar6 = func_0x827a87d0();
    lVar8 = lVar8 + -1;
    piVar7 = piVar7 + 1;
    *piVar7 = iVar6;
  } while (lVar8 != 0);
  piVar4[0x5f] = 1;
  return;
}

