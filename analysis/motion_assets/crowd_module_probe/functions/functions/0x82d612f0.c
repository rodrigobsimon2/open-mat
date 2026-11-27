// rea decompile_all
// name: FUN_82d612f0
// address: 0x82d612f0
// body: available
// range: 0x82d612f0-0x82d61457 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d612f0(undefined8 param_1,undefined8 param_2)

{
  undefined4 *puVar2;
  int iVar3;
  ulonglong uVar1;
  int *piVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  longlong lVar7;
  int iVar8;
  
  puVar2 = (undefined4 *)FUN_82efc904();
  FUN_82d611c0();
  iVar3 = func_0x8279d3b0();
  if (iVar3 == 0) {
    uVar1 = func_0x8279dd90(2,1);
  }
  else {
    uVar1 = func_0x8279cf88(0x1c);
  }
  if ((uVar1 & 0xffffffff) == 0) {
    piVar4 = (int *)0x0;
  }
  else {
    piVar4 = (int *)func_0x827a8198(uVar1,param_2,0);
  }
  *puVar2 = piVar4;
  uVar1 = (**(code **)(*piVar4 + 8))();
  if ((uVar1 & 0xffffffff) < 0x15555556) {
    lVar7 = (uVar1 + (uVar1 & 0x7fffffff) * 2 & 0x3fffffff) << 2;
  }
  else {
    lVar7 = -1;
  }
  iVar3 = func_0x8279d3b0();
  if (iVar3 == 0) {
    uVar5 = func_0x8279dd90((lVar7 + 0xfU & 0xffffffff) >> 4,2);
  }
  else {
    uVar5 = func_0x8279cf88(lVar7);
  }
  lVar7 = 0;
  puVar2[1] = uVar5;
  iVar3 = (int)uVar1;
  puVar2[2] = iVar3;
  if (0 < iVar3) {
    iVar8 = 0;
    do {
      puVar6 = (undefined4 *)(puVar2[1] + iVar8);
      *puVar6 = 0;
      puVar6[1] = 0;
      puVar6[2] = 0;
      uVar1 = (**(code **)(*(int *)*puVar2 + 0x14))((int *)*puVar2,lVar7);
      if ((uVar1 & 0xffffffff) != 0) {
        FUN_82d60fa0(puVar2[1] + iVar8,uVar1);
      }
      lVar7 = lVar7 + 1;
      iVar8 = iVar8 + 0xc;
    } while ((int)lVar7 < iVar3);
  }
  if (0 < (int)puVar2[2]) {
    puVar2[3] = 0;
    puVar2[4] = 0;
    puVar2[5] = *(undefined4 *)(*(int *)puVar2[1] + 8);
    puVar2[6] = ((int *)puVar2[1])[2];
  }
  return;
}

