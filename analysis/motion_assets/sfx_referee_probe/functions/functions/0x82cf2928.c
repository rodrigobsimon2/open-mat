// rea decompile_all
// name: FUN_82cf2928
// address: 0x82cf2928
// body: available
// range: 0x82cf2928-0x82cf2c3f inclusive
// range: 0x82cf2c68-0x82cf2cef inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf2928(void)

{
  bool bVar1;
  uint uVar2;
  ulonglong uVar3;
  int iVar4;
  ulonglong in_r6;
  undefined8 uVar5;
  ulonglong uVar6;
  undefined8 uVar7;
  uint uStack00000030;
  undefined8 local_50;
  undefined4 local_40;
  undefined4 uStack_3c;
  undefined4 local_38;
  undefined4 uStack_34;
  
  FUN_82efc908();
  if (in_r6 == 0) {
    return;
  }
  uStack00000030 = (uint)(in_r6 >> 0x20);
  uVar5 = 0xf;
  uVar7 = 0;
  local_38 = 0;
  uStack_3c = 0;
  local_40 = 0;
  uStack_34 = 0;
  if ((uStack00000030 & 0x10) == 0x10) {
    uVar5 = 0x10;
  }
  uVar6 = (ulonglong)*(uint *)(DAT_833dfa84 + 0x48);
  local_50 = in_r6;
  func_0x827d6440(uVar6);
  if (DAT_83574964 == 1) {
LAB_82cf29fc:
    uVar7 = 0x4000000000000000;
  }
  else if ((((local_50 & 0x80) == 0) && (uVar2 = local_50._4_4_ >> 0xb & 3, uVar2 < 4)) &&
          (uVar2 != 0)) {
    if ((uVar2 != 1) && (uVar2 != 2)) goto LAB_82cf29fc;
    uVar7 = 0x3ff0000000000000;
  }
  func_0x827d5c88(uVar7,uVar6,0xfffffffff6eb1b19);
  func_0x827d7d50(uVar7,uVar6 + 0x81c,0xfffffffff6eb1b19);
  uVar7 = 0;
  if ((local_50._0_4_ & 0x18000) == 0x18000) {
    uVar2 = local_50._4_4_ >> 0x1a & 3;
    if (uVar2 == 1) {
LAB_82cf2ab8:
      uVar7 = 0x2081b4e5;
    }
    else if (uVar2 == 2) {
LAB_82cf2ac4:
      uVar7 = 0xffffffffa9d28bb0;
    }
    else if (uVar2 == 3) {
LAB_82cf2a70:
      uVar7 = 0xffffffffd3a50981;
    }
  }
  else if ((local_50 & 0x20) == 0) {
    uVar2 = local_50._0_4_ >> 0xc & 7;
    if (uVar2 < 4) {
      if (uVar2 == 1) goto LAB_82cf2ac4;
      if (uVar2 == 2) goto LAB_82cf2a70;
      if (uVar2 == 0) goto LAB_82cf2ab8;
      uVar7 = 0x119ade48;
    }
  }
  else {
    uVar7 = 0xffffffff9717126a;
  }
  func_0x827d5d38(uVar6,0xa83a979,uVar7);
  uVar7 = 0;
  uVar3 = func_0x82ccf2a0((int)&local_50 + 4);
  if ((uVar3 & 0xffffffff) < 5) {
    bVar1 = (int)uVar3 != 0;
    if (uVar3 == 1 && bVar1) {
      uVar7 = 0x4029f18e;
    }
    else if (uVar3 == 2 && bVar1) {
      uVar7 = 0xffffffff820c394f;
    }
    else if (uVar3 == 3 && bVar1) {
      uVar7 = 0xffffffff9004000c;
    }
    else if (bVar1) {
      uVar7 = 0xfffffffffff72b60;
    }
    else {
      uVar7 = 0x267a8d5b;
    }
  }
  func_0x827d5d38(uVar6,0xffffffff9ac8f93a,uVar7);
  if ((local_50._0_4_ & 0x18000) == 0x10000) {
    uVar3 = local_50 & 0xffffffff;
    if (((local_50 & 0x80) != 0) || (uVar2 = local_50._0_4_ >> 8 & 0xf, 6 < uVar2))
    goto LAB_82cf2c18;
    if ((uVar2 != 1) && (uVar2 != 2)) {
      if ((uVar2 == 3) || (uVar2 == 4)) goto LAB_82cf2c18;
      if ((uVar2 == 5) || (uVar2 != 0)) goto switchD_82cf2c3c_caseD_8;
      goto switchD_82cf2c3c_caseD_0;
    }
    iVar4 = func_0x82ccf388((int)&local_50 + 4);
    if (iVar4 != 0) goto LAB_82cf2c14;
  }
  else {
LAB_82cf2c14:
    uVar3 = local_50 & 0xffffffff;
LAB_82cf2c18:
    switch(((uint)(uVar3 >> 0x13) & 0x1f) - 1) {
    case 0:
    case 1:
    case 4:
    case 5:
switchD_82cf2c3c_caseD_0:
      uVar7 = 0xffffffffcd887e07;
      goto LAB_82cf2bd4;
    case 8:
    case 9:
switchD_82cf2c3c_caseD_8:
      if ((uVar3 & 0x40) == 0) {
        uVar7 = 0x2681be63;
      }
      else {
        uVar7 = 0x7f3d7284;
      }
      goto LAB_82cf2bd4;
    }
  }
  uVar7 = 0x6dfe676d;
LAB_82cf2bd4:
  func_0x827d5cd8(uVar6,0x6d4f373a,uVar7,uVar5);
  if (DAT_83574964 == 1) {
    uVar7 = 0x26a76357;
  }
  else {
    uVar2 = local_50._4_4_ >> 0xd & 0x3f;
    if (uVar2 != 0xe) {
      if (uVar2 != 0x1c) {
        FUN_827d68e0(uVar6,0xffffffffab883b24,uVar5);
        return;
      }
      FUN_827d68e0(uVar6,0x6d072e94,uVar5);
      return;
    }
    uVar7 = 0xb324057;
  }
  FUN_827d68e0(uVar6,uVar7,uVar5);
  return;
}

