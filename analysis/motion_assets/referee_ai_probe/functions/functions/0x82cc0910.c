// rea decompile_all
// name: FUN_82cc0910
// address: 0x82cc0910
// body: available
// range: 0x82cc0910-0x82cc0d97 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82cc0d94 to 0x82efc934 FUN_82efc934 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cc0910(void)

{
  int iVar1;
  longlong lVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined8 uVar6;
  undefined4 uVar7;
  longlong lVar8;
  double dVar9;
  double dVar10;
  undefined1 local_90 [8];
  undefined8 local_88;
  
  iVar1 = FUN_82efc8e4();
  iVar3 = iVar1 + 0x6908;
  *(undefined4 *)(iVar1 + 0x2ef8) = 0;
  lVar2 = 0xb;
  dVar10 = 1.0;
  do {
    *(undefined4 *)(iVar3 + -0x2c) = 0x3f800000;
    puVar4 = (undefined4 *)(iVar3 + -0x2c);
    lVar8 = 0x10;
    do {
      puVar4 = puVar4 + 0xb;
      *puVar4 = 0x3f800000;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
    lVar2 = lVar2 + -1;
    iVar3 = iVar3 + 4;
  } while (lVar2 != 0);
  *(undefined4 *)(iVar1 + 0x3e90) = 0;
  *(undefined4 *)(iVar1 + 0x6138) = 0;
  *(undefined4 *)(iVar1 + 0x6158) = 0;
  *(undefined4 *)(iVar1 + 0x6164) = 0;
  *(undefined4 *)(iVar1 + 0x6160) = 0;
  *(undefined4 *)(iVar1 + 0x613c) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0x6130) = 500000;
  *(undefined4 *)(iVar1 + 0x6134) = 2;
  dVar9 = 0.0;
  *(undefined4 *)(iVar1 + 0x6140) = 0;
  *(undefined4 *)(iVar1 + 0x615c) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0x614c) = 0;
  *(undefined4 *)(iVar1 + 0x6168) = 0;
  *(undefined4 *)(iVar1 + 0x616c) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0x6170) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0x6174) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0x7520) = 0xbf800000;
  *(undefined4 *)(iVar1 + 0x7524) = 0xbf800000;
  *(undefined4 *)(iVar1 + 0x74d0) = 0;
  *(undefined4 *)(iVar1 + 0x7528) = 0xbf800000;
  *(undefined4 *)(iVar1 + 0x74d4) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0x752c) = 0;
  *(undefined4 *)(iVar1 + 0x74d8) = 0;
  *(undefined4 *)(iVar1 + 0x7550) = 0;
  *(undefined4 *)(iVar1 + 0x74dc) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0x74e4) = 1;
  *(undefined4 *)(iVar1 + 0x74e0) = 0;
  *(undefined4 *)(iVar1 + 0x751c) = 0;
  *(undefined4 *)(iVar1 + 0x7518) = 0;
  *(undefined4 *)(iVar1 + 30000) = 0;
  *(undefined4 *)(iVar1 + 0x7534) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0x7538) = 0;
  *(undefined4 *)(iVar1 + 0x753c) = 0;
  *(undefined4 *)(iVar1 + 0x7540) = 0;
  *(undefined4 *)(iVar1 + 0x7544) = 0;
  *(undefined4 *)(iVar1 + 0x7548) = 0;
  *(undefined4 *)(iVar1 + 0x754c) = 0;
  *(undefined4 *)(iVar1 + 0x7554) = 0;
  *(undefined4 *)(iVar1 + 0x7558) = 0;
  *(undefined4 *)(iVar1 + 0x755c) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0x7560) = 0;
  *(undefined4 *)(iVar1 + 0x7564) = 0;
  *(undefined4 *)(iVar1 + 0x7568) = 0;
  *(undefined4 *)(iVar1 + 0x756c) = 0;
  *(undefined4 *)(iVar1 + 0x7570) = 0;
  *(undefined4 *)(iVar1 + 0x2ee4) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0x7588) = 0;
  *(undefined4 *)(iVar1 + 0x7584) = 0;
  *(undefined4 *)(iVar1 + 0x7580) = 0;
  *(undefined4 *)(iVar1 + 0x758c) = 0x3f800000;
  *(undefined8 *)(iVar1 + 0x7590) = 0;
  *(undefined8 *)(iVar1 + 0x7598) = 0x3f800000;
  *(undefined8 *)(iVar1 + 0x75a0) = 0;
  *(undefined8 *)(iVar1 + 0x75a8) = 0x3f800000;
  *(undefined8 *)(iVar1 + 0x75b0) = 0;
  *(undefined8 *)(iVar1 + 0x75b8) = 0x3f800000;
  *(undefined8 *)(iVar1 + 0x75c0) = 0;
  *(undefined8 *)(iVar1 + 0x75c8) = 0x3f800000;
  *(undefined8 *)(iVar1 + 0x75d0) = 0;
  *(undefined8 *)(iVar1 + 0x75d8) = 0x3f800000;
  *(undefined8 *)(iVar1 + 0x75e0) = 0;
  *(undefined8 *)(iVar1 + 0x75e8) = 0x3f800000;
  *(undefined8 *)(iVar1 + 0x75f0) = 0;
  *(undefined8 *)(iVar1 + 0x75f8) = 0x3f800000;
  *(undefined8 *)(iVar1 + 0x7600) = 0;
  *(undefined8 *)(iVar1 + 0x7608) = 0x3f800000;
  FUN_82cb7ad0(iVar1);
  *(undefined8 *)(iVar1 + 0x7610) = 0;
  *(undefined8 *)(iVar1 + 0x7618) = 0x3f800000;
  *(undefined8 *)(iVar1 + 0x7620) = 0;
  *(undefined8 *)(iVar1 + 0x7628) = 0x3f800000;
  *(float *)(iVar1 + 0x766c) = (float)dVar9;
  *(undefined4 *)(iVar1 + 0x7648) = 0;
  *(float *)(iVar1 + 0x7670) = (float)dVar9;
  *(undefined4 *)(iVar1 + 0x764c) = 0;
  *(float *)(iVar1 + 0x7658) = (float)dVar9;
  *(float *)(iVar1 + 0x765c) = (float)dVar9;
  *(undefined4 *)(iVar1 + 0x7644) = 0;
  *(float *)(iVar1 + 0x7660) = (float)dVar9;
  *(undefined4 *)(iVar1 + 0x7650) = 0;
  *(undefined4 *)(iVar1 + 0x7664) = 0;
  *(undefined4 *)(iVar1 + 0x7668) = 0;
  *(undefined4 *)(iVar1 + 0x7640) = 0;
  *(undefined4 *)(iVar1 + 0x7730) = 0;
  *(float *)(iVar1 + 0x7748) = (float)dVar9;
  *(float *)(iVar1 + 0x7744) = (float)dVar9;
  *(float *)(iVar1 + 0x7740) = (float)dVar9;
  *(float *)(iVar1 + 0x774c) = (float)dVar10;
  *(undefined4 *)(iVar1 + 0x7674) = 0;
  *(undefined4 *)(iVar1 + 0x7678) = 0;
  *(undefined4 *)(iVar1 + 0x767c) = 0x1e;
  *(undefined4 *)(iVar1 + 0x7680) = 0;
  *(undefined4 *)(iVar1 + 0x7684) = 1;
  *(undefined4 *)(iVar1 + 0x768c) = 1;
  *(undefined4 *)(iVar1 + 0x7698) = 0;
  *(undefined4 *)(iVar1 + 0x769c) = 0;
  *(undefined4 *)(iVar1 + 0x76a0) = 0;
  *(undefined4 *)(iVar1 + 0x76a4) = 0;
  *(undefined4 *)(iVar1 + 0x76a8) = 0;
  *(undefined4 *)(iVar1 + 0x76ac) = 0;
  *(undefined4 *)(iVar1 + 0x74e8) = 0;
  *(undefined4 *)(iVar1 + 0x76b4) = 0;
  *(undefined4 *)(iVar1 + 0x76b8) = 0;
  *(undefined2 *)(iVar1 + 0x76b0) = 0;
  *(undefined4 *)(iVar1 + 0x76bc) = 0;
  *(undefined4 *)(iVar1 + 0x76c0) = 0;
  *(undefined4 *)(iVar1 + 0x76c4) = 0;
  *(undefined4 *)(iVar1 + 0x76c8) = 0;
  *(undefined4 *)(iVar1 + 0x76cc) = 0;
  *(undefined4 *)(iVar1 + 0x76d4) = 0;
  *(undefined4 *)(iVar1 + 0x7688) = 0;
  *(undefined4 *)(iVar1 + 0x7690) = 0;
  *(undefined4 *)(iVar1 + 0x7694) = 0;
  *(undefined4 *)(iVar1 + 0x76d0) = 10;
  *(undefined4 *)(iVar1 + 0x76e0) = 0;
  *(undefined4 *)(iVar1 + 0x76e4) = 0;
  *(float *)(iVar1 + 0x76f8) = (float)dVar9;
  *(float *)(iVar1 + 0x76f4) = (float)dVar9;
  *(float *)(iVar1 + 0x76f0) = (float)dVar9;
  *(float *)(iVar1 + 0x76fc) = (float)dVar10;
  *(undefined4 *)(iVar1 + 0x76e8) = 0;
  *(float *)(iVar1 + 0x7700) = (float)dVar9;
  *(undefined4 *)(iVar1 + 0x770c) = 0;
  *(float *)(iVar1 + 0x7704) = (float)dVar9;
  *(undefined4 *)(iVar1 + 0x7708) = 4;
  *(float *)(iVar1 + 0x7718) = (float)dVar10;
  *(undefined4 *)(iVar1 + 0x7724) = 0;
  *(float *)(iVar1 + 0x771c) = (float)dVar9;
  *(undefined4 *)(iVar1 + 0x7714) = 0;
  *(float *)(iVar1 + 0x7710) = (float)dVar9;
  *(undefined4 *)(iVar1 + 0x170) = 0;
  *(undefined4 *)(iVar1 + 0x7720) = 0x41f00000;
  *(float *)(iVar1 + 0x7638) = (float)dVar9;
  *(float *)(iVar1 + 0x7634) = (float)dVar9;
  *(float *)(iVar1 + 0x7630) = (float)dVar9;
  *(float *)(iVar1 + 0x763c) = (float)dVar10;
  local_88 = *(undefined8 *)(iVar1 + 0x58);
  uVar6 = *(undefined8 *)(iVar1 + 0x50);
  FUN_82cbde20(iVar1,local_90,1);
  iVar3 = 0;
  iVar5 = 0x17c;
  lVar2 = 2;
  *(undefined8 *)(iVar1 + 0x7580) = uVar6;
  *(undefined8 *)(iVar1 + 0x7588) = local_88;
  do {
    if ((iVar3 < 0) || (9 < iVar3)) {
      uVar7 = 0;
    }
    else {
      uVar7 = *(undefined4 *)(iVar5 + DAT_83574a08);
    }
    *(undefined4 *)(iVar1 + 0x739c + iVar5) = uVar7;
    iVar3 = iVar3 + 1;
    iVar5 = iVar5 + 4;
    lVar2 = lVar2 + -1;
  } while (lVar2 != 0);
  if (*(int *)(iVar1 + 0x74d4) != 3) {
    *(undefined4 *)(iVar1 + 0x74d4) = 3;
    if (*(int *)(iVar1 + 0x74d8) != 0) {
      *(undefined4 *)(iVar1 + 0x74d8) = 0;
      *(float *)(iVar1 + 0x68dc) = (float)dVar10;
      *(undefined4 *)(iVar1 + 0x7564) = 0;
      *(undefined4 *)(iVar1 + 0x7568) = 0;
      *(undefined4 *)(iVar1 + 0x756c) = 0;
      *(undefined4 *)(iVar1 + 0x7684) = 1;
      *(undefined4 *)(iVar1 + 0x7570) = 0;
    }
  }
  *(undefined4 *)(iVar1 + 0x7758) = 0;
  *(undefined4 *)(iVar1 + 0x7754) = 0;
  *(undefined4 *)(iVar1 + 0x775c) = 0;
  func_0x82e7ce78(*(undefined4 *)(iVar1 + 0x7728),7,uVar6,iVar1 + 0x7580);
  func_0x82c78700(iVar1);
  FUN_82efc934();
  return;
}

