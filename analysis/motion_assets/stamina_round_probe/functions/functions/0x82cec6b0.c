// rea decompile_all
// name: FUN_82cec6b0
// address: 0x82cec6b0
// body: available
// range: 0x82cec6b0-0x82cec883 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ad3632c26a04bb52bb76c1ae6ddb703e19d8f6756f186d1a090c8e14becd8deb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/stamina_round_probe/seeds.tsv (sha256 ac4e09debff2139eda9fd233e5fc4bfc0a7e3806771a30a202edaaea5b39842c: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cec6b0(undefined8 param_1,int param_2)

{
  bool bVar1;
  bool bVar2;
  int *piVar3;
  int iVar4;
  undefined4 uVar5;
  undefined8 uVar6;
  
  piVar3 = (int *)FUN_82efc908();
  func_0x82ce9a80();
  iVar4 = *piVar3;
  if (*(int *)(iVar4 + 0x348) == 0) {
    if ((*(int *)(iVar4 + 0x340) != 0) && (iVar4 = func_0x82b7b140(), iVar4 == 0)) {
      return 0;
    }
    *(undefined4 *)(*piVar3 + 0x348) = 1;
    return 0;
  }
  bVar2 = false;
  bVar1 = false;
  if (param_2 < 0x1f6) {
    if (param_2 == 0x1f5) {
      uVar5 = 0x1f6;
      bVar1 = bVar2;
    }
    else if (param_2 == 0x65) {
      uVar5 = 0x66;
      bVar1 = bVar2;
    }
    else if (param_2 == 0xc9) {
      uVar5 = 0xca;
      bVar1 = true;
    }
    else {
      if (param_2 != 0x12d) goto LAB_82cec788;
      uVar5 = 0x12e;
      bVar1 = true;
    }
LAB_82cec778:
    *(undefined4 *)(iVar4 + 0x3d14) = 0;
    *(undefined4 *)(iVar4 + 0x3d10) = uVar5;
  }
  else {
    if (param_2 == 0x2711) {
      uVar5 = 0x2712;
      bVar1 = bVar2;
      goto LAB_82cec778;
    }
    if (param_2 == 0x2775) {
      uVar5 = 0x2776;
      bVar1 = true;
      goto LAB_82cec778;
    }
  }
LAB_82cec788:
  uVar6 = 0x7fffffff;
  if (param_2 < 0x1f6) {
    if (param_2 == 0x1f5) {
      uVar6 = 1;
      goto LAB_82cec834;
    }
    if (param_2 == 0x65) goto LAB_82cec830;
    if (param_2 != 0xc9) {
      if ((param_2 == 0x12d) && (uVar6 = 10, (*(uint *)(*piVar3 + 0x3d70) & 0x4000) != 0)) {
        FUN_82b7de60();
        if (*(int **)(*piVar3 + 0x3e28) != (int *)0x0) {
          (**(code **)(**(int **)(*piVar3 + 0x3e28) + 0x70))();
        }
      }
      goto LAB_82cec834;
    }
    if (*(int *)(*piVar3 + 0x3a4c) == 0x194) {
      uVar6 = 2;
      goto LAB_82cec834;
    }
  }
  else {
    if (param_2 == 0x2711) {
LAB_82cec830:
      uVar6 = 9;
      goto LAB_82cec834;
    }
    if (param_2 != 0x2775) goto LAB_82cec834;
  }
  uVar6 = 10;
LAB_82cec834:
  iVar4 = func_0x82ed07a8();
  if ((iVar4 != 0) && (piVar3[1] != 0)) {
    *(uint *)(*piVar3 + 0x3d70) = *(uint *)(*piVar3 + 0x3d70) & 0xfdffffff;
    func_0x82ce9cc8(piVar3,uVar6);
  }
  if (bVar1) {
    func_0x82cec088(piVar3);
  }
  return 0;
}

