// rea decompile_all
// name: FUN_82b63a28
// address: 0x82b63a28
// body: available
// range: 0x82b63a28-0x82b63beb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 201db6aba16643c94bcfba3be3db7e63d1b26e78c7ff87a06b73b1676c31e01c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure6_probe/seeds.tsv (sha256 2b68eec111438a1e559b43eaea7b1b6f168fb0f96a2d825a22a18574ba5c1339: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b63a28(undefined8 param_1,undefined8 param_2,undefined8 param_3,ulonglong param_4,
                 int param_5)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  bool bVar4;
  int iVar7;
  ulonglong uVar5;
  undefined8 uVar6;
  double extraout_f1;
  double dVar8;
  float local_570 [348];
  
  iVar7 = FUN_82efc8fc();
  if (*(int *)(iVar7 + 0x684) != -1) {
    dVar8 = extraout_f1;
    if (param_5 != 0) {
      if (*(int *)(iVar7 + 0xd10) == -1) {
        func_0x82ed9998(*(undefined4 *)(iVar7 + 0x664));
      }
      func_0x8279d358();
    }
    iVar1 = *(int *)(iVar7 + 0x68c);
    bVar4 = *(int *)(iVar7 + 0x684) == 1;
    if ((param_4 & 1) != 0) {
      func_0x82b60480(iVar7,local_570);
      local_570[0] = (float)dVar8;
      uVar5 = func_0x82220188(0xeaf0);
      if ((uVar5 & 0xffffffff) == 0) {
        uVar6 = 0;
      }
      else {
        uVar6 = FUN_82be9328(uVar5,iVar7,*(undefined4 *)(iVar7 + 0xbc8),bVar4);
      }
      *(int *)(iVar7 + 3000) = (int)uVar6;
      if (bVar4) {
        uVar2 = *(undefined4 *)(iVar1 + 0x230);
        uVar3 = *(undefined4 *)(iVar1 + 0x22c);
      }
      else {
        uVar2 = *(undefined4 *)(iVar1 + 0x224);
        uVar3 = *(undefined4 *)(iVar1 + 0x220);
      }
      FUN_82bf02e8(uVar6,uVar3,uVar2,local_570,param_3);
      if (*(int *)(iVar7 + 0xbb4) == 0) {
        *(undefined4 *)(iVar7 + 0xbb4) = *(undefined4 *)(iVar7 + 3000);
      }
      if ((int)param_3 != 0) {
        param_3 = 0;
        *(undefined4 *)(iVar7 + 0xbc0) = *(undefined4 *)(iVar7 + 3000);
      }
    }
    if ((param_4 & 2) != 0) {
      func_0x82b60480(iVar7,local_570);
      local_570[0] = 1.0;
      uVar5 = func_0x82220188(0xeaf0);
      if ((uVar5 & 0xffffffff) == 0) {
        uVar6 = 0;
      }
      else {
        uVar6 = FUN_82be9328(uVar5,iVar7,*(undefined4 *)(iVar7 + 0xbc8),bVar4);
      }
      *(int *)(iVar7 + 0xbbc) = (int)uVar6;
      if (bVar4) {
        uVar2 = *(undefined4 *)(iVar1 + 0x230);
        uVar3 = *(undefined4 *)(iVar1 + 0x22c);
      }
      else {
        uVar2 = *(undefined4 *)(iVar1 + 0x224);
        uVar3 = *(undefined4 *)(iVar1 + 0x220);
      }
      FUN_82bf02e8(uVar6,uVar3,uVar2,local_570,param_3);
      if (*(int *)(iVar7 + 0xbb4) == 0) {
        *(undefined4 *)(iVar7 + 0xbb4) = *(undefined4 *)(iVar7 + 0xbbc);
      }
      if ((int)param_3 != 0) {
        *(undefined4 *)(iVar7 + 0xbc0) = *(undefined4 *)(iVar7 + 0xbbc);
      }
    }
    if (param_5 != 0) {
      func_0x8279c638();
      func_0x8279d358();
    }
  }
  return;
}

