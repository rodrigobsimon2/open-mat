// rea decompile_all
// name: FUN_82bff070
// address: 0x82bff070
// body: available
// range: 0x82bff070-0x82bff1af inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4814cb857058185a22eb49be90e629e7ddcb11db2fcdb8d94d8ae4915f48d955
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_slots_probe/seeds.tsv (sha256 95bcb7ac0b9f251526f20d963c14b96ab1ff868ca5c948c6925287ee7e2eca90: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bff070(undefined8 param_1,undefined8 param_2,ulonglong param_3,longlong param_4)

{
  uint uVar1;
  int iVar2;
  int *piVar4;
  int iVar5;
  undefined8 uVar3;
  int iVar6;
  int iVar7;
  int iVar8;
  longlong lVar9;
  double dVar10;
  
  piVar4 = (int *)FUN_82efc900();
  uVar1 = *(uint *)((int)param_2 + 0xbc);
  *piVar4 = (int)param_2;
  lVar9 = ((ulonglong)uVar1 & 0x3fffffff) << 2;
  if (0x3fffffff < uVar1) {
    lVar9 = -1;
  }
  iVar5 = func_0x8279d3b0();
  if (iVar5 == 0) {
    iVar5 = func_0x8279dd90((lVar9 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    iVar5 = func_0x8279cf88(lVar9);
  }
  piVar4[1] = iVar5;
  iVar8 = 0;
  if (3 < (int)uVar1) {
    iVar7 = 0;
    do {
      iVar6 = iVar7 + 0xc;
      *(undefined4 *)(iVar7 + iVar5) = 0;
      iVar2 = iVar7 + iVar5;
      iVar8 = iVar8 + 4;
      iVar7 = iVar7 + 0x10;
      *(undefined4 *)(iVar2 + 4) = 0;
      *(undefined4 *)(iVar6 + iVar5 + -4) = 0;
      *(undefined4 *)(iVar6 + iVar5) = 0;
    } while (iVar8 < (int)(uVar1 - 3));
  }
  if (iVar8 < (int)uVar1) {
    iVar7 = uVar1 - iVar8;
    iVar5 = piVar4[1];
    iVar8 = iVar8 << 2;
    do {
      *(undefined4 *)(iVar8 + iVar5) = 0;
      iVar8 = iVar8 + 4;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
  if (((param_3 & 0xffffffff) != 0) && (0 < (int)param_4)) {
    dVar10 = 1.0;
    do {
      if (*(int *)param_3 != 0) {
        uVar3 = func_0x82754e18();
        iVar5 = func_0x82754e90(param_2,uVar3);
        if (iVar5 != -1) {
          *(float *)(iVar5 * 4 + piVar4[1]) = (float)dVar10;
        }
      }
      param_4 = param_4 + -1;
      param_3 = param_3 + 4;
    } while (param_4 != 0);
  }
  return;
}

