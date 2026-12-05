// rea decompile_all
// name: FUN_82dcfb20
// address: 0x82dcfb20
// body: available
// range: 0x82dcfb20-0x82dcfd07 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82dcfb20(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  float fVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  undefined8 in_stack_00000020;
  undefined8 in_stack_00000028;
  undefined8 in_stack_00000030;
  undefined8 in_stack_00000038;
  undefined8 in_stack_00000040;
  undefined8 in_stack_00000048;
  undefined8 in_stack_00000050;
  uint in_stack_00000074;
  int in_stack_0000007c;
  
  FUN_82efc908();
  piVar2 = (int *)FUN_82efd1b8();
  in_stack_00000020 = param_2;
  in_stack_00000028 = param_3;
  in_stack_00000030 = param_4;
  in_stack_00000038 = param_5;
  in_stack_00000040 = param_6;
  in_stack_00000048 = param_7;
  in_stack_00000050 = param_8;
  iVar3 = (**(code **)(*piVar2 + 0xbc))();
  if ((iVar3 < 0) || (9 < iVar3)) {
    uVar4 = 0;
  }
  else {
    uVar4 = *(undefined4 *)((iVar3 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar3 = FUN_82b9c8a8(uVar4,&stack0x00000020);
  if (iVar3 != 0) {
    dVar5 = (double)func_0x82ef2560();
    dVar5 = -dVar5;
    dVar8 = (double)((float)(*(uint *)(iVar3 + 0x28) >> 9 & 0x7f) * 0.01);
    if (in_stack_00000074 < 4) {
      if (in_stack_00000074 == 1) {
        iVar3 = 0x22e;
      }
      else if (in_stack_00000074 == 2) {
        iVar3 = 0x230;
      }
      else if (in_stack_00000074 == 0) {
        iVar3 = (-(uint)(in_stack_0000007c != 0) & 2) + 0x22a;
        if (iVar3 == 0x477) goto LAB_82dcfcf0;
      }
      else {
        iVar3 = 0x232;
      }
      dVar6 = (double)func_0x82edbfd8(DAT_83576fd0,iVar3);
      fVar1 = 0.0;
      if ((iVar3 == 0x22a) || (iVar3 == 0x230)) {
        dVar7 = (double)func_0x82edbfd8(DAT_83576fd0,0x233);
        iVar3 = (**(code **)(*piVar2 + 0xbc))(piVar2);
        if ((iVar3 < 0) || (9 < iVar3)) {
          uVar4 = 0;
        }
        else {
          uVar4 = *(undefined4 *)((iVar3 + 0x5f) * 4 + DAT_83574a08);
        }
        iVar3 = func_0x82c8be48(uVar4);
        fVar1 = (float)((double)(longlong)-*(int *)(iVar3 + 0x4c) * dVar7);
      }
      dVar5 = (double)(float)(dVar6 * dVar5 + (double)fVar1);
      FUN_82c79db8(dVar5,dVar8,piVar2);
      FUN_82efd204(dVar5);
      return;
    }
  }
LAB_82dcfcf0:
  FUN_82efd204(0);
  return;
}

