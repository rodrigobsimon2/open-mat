// rea decompile_all
// name: FUN_82ceeca8
// address: 0x82ceeca8
// body: available
// range: 0x82ceeca8-0x82ceef6f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ceeca8(void)

{
  int *piVar1;
  int iVar2;
  int *piVar4;
  int iVar5;
  longlong lVar3;
  int iVar6;
  int iVar7;
  
  piVar4 = (int *)FUN_82efc908();
  iVar6 = *piVar4;
  if (iVar6 != 0) {
    *(undefined4 *)(iVar6 + 0x3d34) = 0;
    *(undefined4 *)(iVar6 + 0x3d10) = 0xffffffff;
    *(undefined4 *)(iVar6 + 0x3d30) = 0;
    *(undefined4 *)(iVar6 + 0x3d3c) = 0x43340000;
    *(undefined4 *)(iVar6 + 0x3d2c) = 0;
    *(undefined4 *)(iVar6 + 0x3d28) = 0;
    *(undefined4 *)(iVar6 + 0x3d1c) = 0;
    *(undefined4 *)(iVar6 + 0x3d44) = 0xffffffff;
    *(undefined4 *)(iVar6 + 0x3d18) = 0;
    *(undefined4 *)(iVar6 + 0x3d40) = 0xffffffff;
    *(undefined4 *)(iVar6 + 0x3d14) = 0;
    *(undefined4 *)(iVar6 + 0x3d20) = 0;
    *(undefined4 *)(iVar6 + 0x3d24) = 0;
    *(undefined4 *)(iVar6 + 0x3d38) = 0;
    *(undefined4 *)(iVar6 + 0x3d58) = 0;
    *(undefined4 *)(iVar6 + 0x3d54) = 0;
    *(undefined4 *)(iVar6 + 0x3d50) = 0;
    *(undefined4 *)(iVar6 + 0x3d5c) = 0x3f800000;
    *(undefined4 *)(iVar6 + 0x3d68) = 0;
    *(undefined4 *)(iVar6 + 0x3d64) = 0;
    *(undefined4 *)(iVar6 + 0x3d60) = 0;
    *(undefined4 *)(iVar6 + 0x3d6c) = 0x3f800000;
    *(uint *)(iVar6 + 0x3d70) = *(uint *)(iVar6 + 0x3d70) & 0x7ff;
    iVar6 = *piVar4;
    *(undefined4 *)(iVar6 + 0x3d14) = 0;
    *(undefined4 *)(iVar6 + 0x3d10) = 0xffffffff;
    *(undefined4 *)(*piVar4 + 0x3d80) = 0;
    *(undefined4 *)(*piVar4 + 0x3d84) = 0;
    if (*(int **)(*piVar4 + 0x3e28) != (int *)0x0) {
      (**(code **)(**(int **)(*piVar4 + 0x3e28) + 0x24))();
    }
    FUN_82b46bb0(*piVar4,10);
    iVar6 = *piVar4;
    if ((*(uint *)(iVar6 + 0x3bfc) & 1) != 0) {
      *(uint *)(iVar6 + 0x3ae8) = *(uint *)(iVar6 + 0x3ae8) | 8;
      (**(code **)(*(int *)*piVar4 + 0x60))
                ((int *)*piVar4,0xe,0xffffffffffffffff,0xffffffffffffffff,0);
    }
    iVar6 = *piVar4;
    if ((*(uint *)(iVar6 + 0x3c24) & 1) != 0) {
      *(uint *)(iVar6 + 0x3b10) = *(uint *)(iVar6 + 0x3b10) | 8;
      (**(code **)(*(int *)*piVar4 + 0x60))
                ((int *)*piVar4,0x18,0xffffffffffffffff,0xffffffffffffffff,0);
    }
    piVar1 = (int *)*piVar4;
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0x60))(piVar1,0x43,0xffffffffffffffff,0xffffffffffffffff,0);
    }
    if (*(int *)(*piVar4 + 700) == 0) {
      *(undefined4 *)(*piVar4 + 0x2b8) = 1;
    }
    *(undefined4 *)(*piVar4 + 0x3a80) = 1;
    *(undefined4 *)(*piVar4 + 0x2f8) = 1;
    *(undefined4 *)(*piVar4 + 0x3a50) = 0xffffffff;
    *(undefined4 *)(*piVar4 + 0x3a48) = 0;
    *(undefined4 *)(*piVar4 + 0x3a64) = 0;
    *(uint *)(*piVar4 + 0x3ae8) = *(uint *)(*piVar4 + 0x3ae8) & 0xfffffff7;
    func_0x82b7dc78(0x40c3880000000000,*piVar4);
    func_0x82b7b7e8(*piVar4);
    func_0x82bc2a88(*piVar4);
    iVar6 = 0;
    iVar7 = 0x17c;
    do {
      if ((-1 < iVar6) && (iVar6 < 10)) {
        iVar2 = *(int *)(iVar7 + *piVar4);
        if (iVar2 != 0) {
          func_0x82c75e98(iVar2 + 0xef0,iVar2,1);
          (**(code **)(**(int **)(iVar2 + 0x426c) + 0xc))();
          func_0x82c1cbc0(iVar2 + 0x5220);
          func_0x82c1cbc0(iVar2 + 0x524c);
          func_0x82c1cbc0(iVar2 + 0x5278);
          iVar5 = func_0x82c8be48(iVar2);
          if (iVar5 != 0) {
            lVar3 = func_0x82c8be48(iVar2);
            func_0x82e62060(lVar3 + 0x120);
          }
        }
      }
      iVar7 = iVar7 + 4;
      iVar6 = iVar6 + 1;
    } while (iVar7 < 0x184);
    if (DAT_8344add0 != 0) {
      func_0x82bdec70(DAT_8344add0,1);
    }
  }
  return;
}

