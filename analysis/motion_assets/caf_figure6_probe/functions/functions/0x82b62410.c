// rea decompile_all
// name: entry
// address: 0x82b62410
// body: available
// range: 0x82b62410-0x82b62577 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 201db6aba16643c94bcfba3be3db7e63d1b26e78c7ff87a06b73b1676c31e01c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure6_probe/seeds.tsv (sha256 2b68eec111438a1e559b43eaea7b1b6f168fb0f96a2d825a22a18574ba5c1339: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  bool bVar4;
  int iVar7;
  undefined8 uVar5;
  ulonglong uVar6;
  undefined4 uVar8;
  double dVar9;
  float afStack_560 [344];
  
  iVar7 = FUN_82efc900();
  iVar1 = *(int *)(iVar7 + 100);
  if (*(int *)(iVar1 + 0x684) != -1) {
    if (*(int *)(iVar1 + 0xd10) == -1) {
      func_0x82ed9998(*(undefined4 *)(iVar1 + 0x664));
    }
    func_0x8279d358();
    dVar9 = (double)(float)(*(int **)(iVar7 + 100))[0xde];
    uVar5 = (**(code **)(**(int **)(iVar7 + 100) + 0xe8))();
    iVar1 = *(int *)(iVar7 + 100);
    iVar2 = *(int *)(iVar1 + 0x68c);
    bVar4 = *(int *)(iVar1 + 0x684) == 1;
    func_0x82b60480(iVar1,afStack_560);
    afStack_560[0] = (float)dVar9;
    uVar6 = func_0x82220188(0xeaf0);
    if ((uVar6 & 0xffffffff) == 0) {
      uVar8 = 0;
    }
    else {
      uVar8 = FUN_82be9328(uVar6,*(int *)(iVar7 + 100),
                           *(undefined4 *)(*(int *)(iVar7 + 100) + 0xbc8),bVar4);
    }
    *(undefined4 *)(*(int *)(iVar7 + 100) + 3000) = uVar8;
    if (bVar4) {
      uVar8 = *(undefined4 *)(iVar2 + 0x230);
      uVar3 = *(undefined4 *)(iVar2 + 0x22c);
    }
    else {
      uVar8 = *(undefined4 *)(iVar2 + 0x224);
      uVar3 = *(undefined4 *)(iVar2 + 0x220);
    }
    func_0x82be8918(*(undefined4 *)(*(int *)(iVar7 + 100) + 3000),uVar3,uVar8,afStack_560,uVar5);
    iVar1 = *(int *)(iVar7 + 100);
    if (*(int *)(iVar1 + 0xbb4) == 0) {
      *(undefined4 *)(iVar1 + 0xbb4) = *(undefined4 *)(iVar1 + 3000);
    }
    if ((int)uVar5 != 0) {
      *(undefined4 *)(*(int *)(iVar7 + 100) + 0xbc0) = *(undefined4 *)(*(int *)(iVar7 + 100) + 3000)
      ;
    }
    func_0x8279c638();
    func_0x8279d358();
    if (param_2 != 0) {
      func_0x8324bda4(iVar7 + 8);
      *(undefined4 *)(iVar7 + 0x24) = 1;
    }
    *(undefined4 *)(iVar7 + 0x2c) = 0;
    *(undefined4 *)(iVar7 + 0x3c) = 2;
    if (param_2 != 0) {
      *(undefined4 *)(iVar7 + 0x24) = 0;
      func_0x8324bdb4(iVar7 + 8);
    }
  }
  return;
}

