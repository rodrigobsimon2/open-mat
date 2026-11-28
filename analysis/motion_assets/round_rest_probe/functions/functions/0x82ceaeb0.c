// rea decompile_all
// name: FUN_82ceaeb0
// address: 0x82ceaeb0
// body: available
// range: 0x82ceaeb0-0x82ceaffb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2b4895d64b3263dd4592e38dc557eaafa2ba2b7eeb106e303d0a6e94041c315f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest_probe/seeds.tsv (sha256 046195926b4c22ac094930d73c667c68c6adc7e696e5b35323b420adfaf24d85: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_82ceaeb0(undefined8 param_1,int param_2)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  
  piVar2 = (int *)FUN_82efc908();
  if (*(int **)(*piVar2 + 0x3e28) != (int *)0x0) {
    (**(code **)(**(int **)(*piVar2 + 0x3e28) + 0x74))();
  }
  uVar4 = 0xd9;
  _DAT_83574960 = *(uint *)(*piVar2 + 0x3d70) >> 0xf & 0x4000 | _DAT_83574960 & 0xffffbfff;
  *(uint *)(*piVar2 + 0x3d70) = *(uint *)(*piVar2 + 0x3d70) & 0xdfffffff;
  FUN_82b7bb40(*piVar2);
  (**(code **)(*(int *)*piVar2 + 0x18))();
  uVar5 = 0x17c;
  do {
    if (*(int *)(uVar5 + *piVar2) != 0) {
      piVar1 = *(int **)(*(int *)(uVar5 + *piVar2) + 0xec8);
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 0x20))();
      }
    }
    uVar5 = uVar5 + 4;
  } while (uVar5 < 0x1a4);
  if (param_2 == 0xd8) {
    uVar4 = 0xd9;
  }
  else if (param_2 == 0x13c) {
    uVar4 = 0x13d;
  }
  iVar3 = func_0x82ed07a8();
  if (iVar3 != 0) {
    *(uint *)(*piVar2 + 0x3d70) = *(uint *)(*piVar2 + 0x3d70) & 0x7fffffff;
    *(uint *)(*piVar2 + 0x3d70) = *(uint *)(*piVar2 + 0x3d70) & 0xefffffff;
  }
  iVar3 = *piVar2;
  *(undefined4 *)(iVar3 + 0x3d10) = uVar4;
  *(undefined4 *)(iVar3 + 0x3d14) = 0;
  if (piVar2[1] != 0) {
    func_0x82cf1e88();
  }
  return 0;
}

