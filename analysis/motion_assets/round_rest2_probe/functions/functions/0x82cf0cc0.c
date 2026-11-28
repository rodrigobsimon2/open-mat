// rea decompile_all
// name: FUN_82cf0cc0
// address: 0x82cf0cc0
// body: available
// range: 0x82cf0cc0-0x82cf0f3b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ae709ebe9c01bf0ff8f88a72ea0e8c5e55a069182883c6ab4ef1eac21e8cbce2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest2_probe/seeds.tsv (sha256 d651292fa608b4b023def989d8b487721be27210695659f09bdb22484ce53ca5: 25 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 24 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_82cf0cc0(undefined8 param_1,int param_2)

{
  int *piVar1;
  bool bVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  
  piVar4 = (int *)FUN_82efc904();
  iVar5 = func_0x82ed07a8();
  if (((iVar5 != 0) && (piVar4[1] != 0)) && (iVar5 = func_0x82cf1e50(piVar4[1],0), iVar5 == 0)) {
    return 0;
  }
  uVar6 = *(undefined4 *)(*piVar4 + 0x2dc);
  if ((param_2 == 0xd6) || (param_2 == 0x13a)) {
    iVar5 = func_0x827d5718(*(undefined4 *)(DAT_833dfa84 + 0x38));
    if (iVar5 == 0) {
      return 0;
    }
    if (((*(uint *)(DAT_83577434 + 0x80) & 0x1000) == 0) ||
       (iVar5 = func_0x82cef230(piVar4,uVar6), iVar5 == 0)) goto LAB_82cf0d58;
  }
  else {
LAB_82cf0d58:
    func_0x82cef2f0(piVar4,1);
  }
  if (*(int **)(*piVar4 + 0x3e28) != (int *)0x0) {
    (**(code **)(**(int **)(*piVar4 + 0x3e28) + 0x74))();
  }
  uVar6 = 0x69;
  _DAT_83574960 = *(uint *)(*piVar4 + 0x3d70) >> 0xf & 0x4000 | _DAT_83574960 & 0xffffbfff;
  *(uint *)(*piVar4 + 0x3d70) = *(uint *)(*piVar4 + 0x3d70) & 0xdfffffff;
  func_0x82b7bb40(*piVar4);
  (**(code **)(*(int *)*piVar4 + 0x18))();
  uVar7 = 0x17c;
  do {
    if ((*(int *)(uVar7 + *piVar4) != 0) &&
       (piVar1 = *(int **)(*(int *)(uVar7 + *piVar4) + 0xec8), piVar1 != (int *)0x0)) {
      (**(code **)(*piVar1 + 0x20))();
    }
    uVar7 = uVar7 + 4;
  } while (uVar7 < 0x1a4);
  bVar2 = false;
  if (param_2 == 0x72) {
    FUN_82b7b028(*piVar4,0,0xffffffffffffffff);
    uVar6 = 0x73;
    goto LAB_82cf0eac;
  }
  if (param_2 == 0xd6) {
    uVar6 = 0xd7;
    uVar3 = 0xd7;
    if ((piVar4[0x14] != 0) && (iVar5 = FUN_82b7e158(*piVar4), iVar5 != 0)) {
      bVar2 = true;
      goto LAB_82cf0eac;
    }
  }
  else {
    if (param_2 != 0x13a) goto LAB_82cf0eac;
    uVar6 = 0x13b;
    uVar3 = 0x13b;
    if ((piVar4[0x14] != 0) && (iVar5 = FUN_82b7e158(*piVar4), iVar5 != 0)) {
      bVar2 = true;
      goto LAB_82cf0eac;
    }
  }
  uVar6 = uVar3;
  bVar2 = false;
LAB_82cf0eac:
  iVar5 = func_0x82ed07a8();
  if (iVar5 != 0) {
    *(uint *)(*piVar4 + 0x3d70) = *(uint *)(*piVar4 + 0x3d70) & 0x7fffffff;
    *(uint *)(*piVar4 + 0x3d70) = *(uint *)(*piVar4 + 0x3d70) & 0xefffffff;
  }
  iVar5 = *piVar4;
  *(undefined4 *)(iVar5 + 0x3d10) = uVar6;
  *(undefined4 *)(iVar5 + 0x3d14) = 0;
  if ((piVar4[1] != 0) && (func_0x82cf1e88(), bVar2)) {
    if ((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) {
      func_0x82cf1ef0(piVar4[1]);
    }
    func_0x82cf1f08(piVar4[1]);
  }
  return 0;
}

