// rea decompile_all
// name: FUN_82a3eb50
// address: 0x82a3eb50
// body: available
// range: 0x82a3eb50-0x82a3ee2b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8
FUN_82a3eb50(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
            undefined8 param_5)

{
  undefined4 uVar1;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined8 uVar2;
  double dVar6;
  double dVar7;
  double dVar8;
  
  piVar3 = (int *)FUN_82efc900();
  iVar4 = func_0x828fa750();
  iVar5 = func_0x827a0230(param_5,0xffffffff82119c68);
  if (iVar5 == 0) {
    func_0x82748dc8();
  }
  else {
    iVar5 = func_0x827a0230(param_5,0xffffffff82119c10);
    if (iVar5 == 0) {
      func_0x82748d38();
    }
  }
  uVar2 = (**(code **)(*piVar3 + 0xc4))(piVar3,param_2,param_3,param_4,param_5);
  if ((int)uVar2 == -100) {
    iVar5 = func_0x827a0230(param_5,0xffffffff8210d428);
    if (iVar5 == 0) {
      if (iVar4 != 0) {
        uVar2 = func_0x82921780(piVar3,0);
        func_0x82921030(uVar2,1);
        uVar2 = func_0x829741b0();
        func_0x828fbad0(iVar4,uVar2,0xffffffffffffffff,0);
        *(undefined4 *)(iVar4 + 0x110) = 1;
        return 0xffffffffffffffff;
      }
    }
    else {
      iVar5 = func_0x827a0230(param_5,0xffffffff8210de8c);
      if (((iVar5 == 0) || (iVar5 = func_0x827a0230(param_5,0xffffffff8210de74), iVar5 == 0)) ||
         (iVar5 = func_0x827a0230(param_5,0xffffffff8210d44c), iVar5 == 0)) {
        if ((iVar4 != 0) && (*(int *)(iVar4 + 0x114) < 0)) {
          return 1;
        }
        return 0;
      }
      iVar4 = func_0x827a0230(param_5,0xffffffff8210de64);
      uVar1 = DAT_833e0418;
      if (iVar4 == 0) {
        func_0x82a3dee0(piVar3);
        func_0x82a3e448(piVar3);
        func_0x827dd978((double)*(byte *)(piVar3 + 0x79),(double)*(byte *)((int)piVar3 + 0x1e5),
                        uVar1);
        func_0x827dedf8(uVar1,1);
        return 0xffffffffffffffff;
      }
      iVar4 = func_0x827a0230(param_5,0xffffffff8211d1b4);
      if (iVar4 == 0) {
        uVar2 = func_0x82921780(piVar3,0);
        func_0x82921030(uVar2,1);
        iVar4 = func_0x82920820();
        uVar2 = func_0x82921780(piVar3,0);
        func_0x82921030(uVar2,1);
        iVar5 = func_0x82920850();
        uVar1 = DAT_833e0418;
        dVar8 = 0.0;
        dVar6 = (double)((float)(longlong)iVar4 * 2.5);
        dVar7 = dVar8;
        if ((0.0 <= dVar6) && (dVar7 = dVar6, 100.0 < dVar6)) {
          dVar7 = 100.0;
        }
        dVar6 = (double)((float)(longlong)(0x28 - iVar5) * 2.5);
        if ((0.0 <= dVar6) && (dVar8 = dVar6, 100.0 < dVar6)) {
          dVar8 = 100.0;
        }
        func_0x827dd978(dVar7,dVar8,DAT_833e0418);
        func_0x827dedf8(uVar1,1);
        func_0x82a3e560(piVar3);
      }
    }
    return 0xffffffffffffffff;
  }
  return uVar2;
}

