// rea decompile_all
// name: FUN_8264a5d8
// address: 0x8264a5d8
// body: available
// range: 0x8264a5d8-0x8264a7f7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 414f5bb2cff220bad540e39d9f638deebefcf12271b43b1f0bd0e322c999faf7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/keyframe_controller_probe/seeds.tsv (sha256 efee268fa5ad8eba37fea0df6a03969a18dc3529ff56bc7a7461cba72c2610e2: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8264a5d8(undefined8 param_1,int *param_2,int *param_3,ulonglong param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  ulonglong uVar4;
  undefined4 *puVar5;
  int *piVar6;
  int *piVar7;
  int iVar8;
  uint auStack_40 [16];
  
  iVar2 = FUN_82efc900();
  if ((param_4 & 0xffffffff) != 0) {
    func_0x824b3500(param_4);
  }
  if (*(int *)(iVar2 + 0x2c) != 0) {
    func_0x824b35b0();
  }
  *(int *)(iVar2 + 0x2c) = (int)param_4;
  piVar6 = (int *)(iVar2 + 8);
  uVar1 = *(uint *)(iVar2 + 0x10);
  if ((int)(uVar1 & 0x3fffffff) < param_2[1]) {
    if ((uVar1 & 0x80000000) == 0) {
      (**(code **)(PTR_DAT_8327bccc + 0x10))
                (0xffffffff8327bccc,*piVar6,((ulonglong)uVar1 & 0x3fffffff) << 2);
    }
    auStack_40[0] = param_2[1] << 2;
    iVar3 = (**(code **)(PTR_DAT_8327bccc + 0xc))(0xffffffff8327bccc,auStack_40);
    *piVar6 = iVar3;
    *(uint *)(iVar2 + 0x10) =
         ((int)auStack_40[0] >> 2) + (uint)((int)auStack_40[0] < 0 && (auStack_40[0] & 3) != 0);
  }
  uVar1 = param_2[1];
  uVar4 = (ulonglong)uVar1;
  puVar5 = (undefined4 *)*piVar6;
  *(uint *)(iVar2 + 0xc) = uVar1;
  if (0 < (int)uVar1) {
    iVar3 = *param_2 - (int)puVar5;
    do {
      *puVar5 = *(undefined4 *)(iVar3 + (int)puVar5);
      puVar5 = puVar5 + 1;
      uVar4 = uVar4 - 1;
    } while (uVar4 != 0);
  }
  uVar1 = *(uint *)(iVar2 + 0x1c);
  piVar7 = (int *)(iVar2 + 0x14);
  if ((int)(uVar1 & 0x3fffffff) < param_3[1]) {
    if ((uVar1 & 0x80000000) == 0) {
      (**(code **)(PTR_DAT_8327bccc + 0x10))
                (0xffffffff8327bccc,*piVar7,((ulonglong)uVar1 & 0x3fffffff) << 2);
    }
    auStack_40[0] = param_3[1] << 2;
    iVar3 = (**(code **)(PTR_DAT_8327bccc + 0xc))(0xffffffff8327bccc,auStack_40);
    *piVar7 = iVar3;
    *(uint *)(iVar2 + 0x1c) =
         ((int)auStack_40[0] >> 2) + (uint)((int)auStack_40[0] < 0 && (auStack_40[0] & 3) != 0);
  }
  uVar1 = param_3[1];
  uVar4 = (ulonglong)uVar1;
  puVar5 = (undefined4 *)*piVar7;
  *(uint *)(iVar2 + 0x18) = uVar1;
  if (0 < (int)uVar1) {
    iVar3 = *param_3 - (int)puVar5;
    do {
      *puVar5 = *(undefined4 *)(iVar3 + (int)puVar5);
      puVar5 = puVar5 + 1;
      uVar4 = uVar4 - 1;
    } while (uVar4 != 0);
  }
  iVar3 = 0;
  if (0 < *(int *)(iVar2 + 0xc)) {
    iVar8 = 0;
    do {
      if (*(int *)(iVar8 + *piVar6) != 0) {
        func_0x824b3500(*(int *)(iVar8 + *piVar6));
      }
      iVar3 = iVar3 + 1;
      iVar8 = iVar8 + 4;
    } while (iVar3 < *(int *)(iVar2 + 0xc));
  }
  iVar3 = 0;
  if (0 < *(int *)(iVar2 + 0x18)) {
    iVar8 = 0;
    do {
      if (*(int *)(iVar8 + *piVar7) != 0) {
        func_0x824b3500(*(int *)(iVar8 + *piVar7));
      }
      iVar3 = iVar3 + 1;
      iVar8 = iVar8 + 4;
    } while (iVar3 < *(int *)(iVar2 + 0x18));
  }
  return;
}

