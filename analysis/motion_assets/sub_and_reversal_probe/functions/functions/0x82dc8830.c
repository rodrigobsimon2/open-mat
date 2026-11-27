// rea decompile_all
// name: FUN_82dc8830
// address: 0x82dc8830
// body: available
// range: 0x82dc8830-0x82dc8bc3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: bedc63f0e7944ecf028eda00b15ab1d409dfacf888932f09c099f2f1aea83d2d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_and_reversal_probe/seeds.tsv (sha256 0e8eddfc4b120f0b18d5296a24432d09765d84431f6c041ecc50f0397a9f20ee: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82dc8830(void)

{
  short sVar1;
  int iVar2;
  int iVar5;
  undefined8 uVar3;
  int iVar6;
  int iVar7;
  longlong lVar4;
  ulonglong uVar8;
  
  iVar5 = FUN_82efc908();
  iVar6 = *(int *)(iVar5 + 4);
  uVar8 = 0;
  if (*(int *)(*(int *)(iVar6 + 0x6ee4) + 0x334) == 3) {
    uVar3 = func_0x82b9c7e8(iVar6,*(int *)(iVar6 + 0x6ee4) + 0x330);
    iVar6 = func_0x82b97330(iVar6,uVar3);
  }
  else {
    uVar3 = func_0x82b994e8();
    iVar6 = func_0x82b99578(iVar6,uVar3);
  }
  iVar7 = *(int *)(iVar5 + 4);
  iVar2 = *(int *)(iVar7 + 0x6ee4);
  if ((((iVar6 != 0) && (*(short *)(iVar6 + 8) == 0x20e)) && (*(int *)(iVar2 + 0x580) == 0)) &&
     ((*(int *)(iVar2 + 0x57c) == 0 && (*(int *)(iVar2 + 0x88) == 0)))) {
    return 0;
  }
  if (*(int *)(iVar7 + 0xef0) != 0) {
    return 0;
  }
  if (*(int *)(iVar7 + 0xef8) != 0) {
    return 0;
  }
  if (*(int *)(iVar7 + 0xf00) != 0) {
    return 0;
  }
  if (*(int *)(iVar7 + 0xf04) != 0) {
    return 0;
  }
  if (*(int *)(iVar7 + 0xf08) != 0) {
    return 0;
  }
  iVar7 = func_0x82ec55c0(iVar5);
  if (((*(int *)(iVar7 + 0xef0) != 0) || (*(int *)(iVar7 + 0xef8) != 0)) ||
     ((*(int *)(iVar7 + 0xf00) != 0 ||
      ((*(int *)(iVar7 + 0xf04) != 0 || (*(int *)(iVar7 + 0xf08) != 0)))))) {
    return 4;
  }
  iVar7 = *(int *)(iVar5 + 4);
  if (*(int *)(iVar7 + 0x39ec) != 0) {
    return 0;
  }
  if (*(float *)(iVar7 + 0x39f0) <= 0.0) {
    uVar8 = 0x45;
    if (*(int *)(iVar7 + 0x3084) == -1) {
      uVar8 = 0x47;
    }
    iVar7 = func_0x82dc0c88(iVar5);
    if (iVar7 == 0) {
      uVar3 = func_0x82ec55c0(iVar5);
      iVar7 = func_0x82dc0c88(iVar5,uVar3);
      if (iVar7 == 0) goto LAB_82dc8b10;
    }
    iVar7 = func_0x82dc43b0(iVar5,*(undefined4 *)(iVar5 + 4));
    if (iVar7 != 0) {
      uVar3 = func_0x82ec55c0(iVar5);
      iVar7 = func_0x82dc43b0(iVar5,uVar3);
      if (iVar7 != 0) {
        uVar8 = uVar8 | 8;
      }
    }
LAB_82dc8b10:
    iVar7 = func_0x822c2840(*(undefined4 *)(iVar5 + 4));
    if ((iVar7 != 0) &&
       (((sVar1 = *(short *)(iVar7 + 8), sVar1 == 0x201 || (sVar1 == 0x209)) || (sVar1 == 0x202))))
    {
      uVar8 = uVar8 << 0x20 | uVar8 & 0xfffffffffffffff7;
    }
    iVar7 = func_0x82b9a478(*(undefined4 *)(iVar5 + 4),0);
    if (((iVar7 == 0) && (iVar6 != 0)) &&
       ((*(short *)(iVar6 + 2) == 7 &&
        ((iVar7 = func_0x82dc0d90(iVar5,*(undefined4 *)(iVar5 + 4),1), iVar7 == 0 &&
         (*(short *)(iVar6 + 8) == 500)))))) {
      uVar8 = uVar8 | 0x10;
    }
    lVar4 = func_0x82dc0d90(iVar5,*(undefined4 *)(iVar5 + 4),1);
    return -(ulonglong)(lVar4 == 0) & uVar8;
  }
  iVar7 = func_0x82dc0c88(iVar5);
  if (iVar7 == 0) {
    uVar3 = func_0x82ec55c0(iVar5);
    iVar7 = func_0x82dc0c88(iVar5,uVar3);
    if (iVar7 == 0) goto LAB_82dc89d8;
  }
  iVar7 = func_0x82dc43b0(iVar5,*(undefined4 *)(iVar5 + 4));
  if (iVar7 != 0) {
    uVar3 = func_0x82ec55c0(iVar5);
    iVar7 = func_0x82dc43b0(iVar5,uVar3);
    if (iVar7 != 0) {
      uVar8 = 8;
    }
  }
LAB_82dc89d8:
  if ((*(int *)(*(int *)(iVar5 + 4) + 0x6c38) != 0) && (*(int *)(*(int *)(iVar5 + 4) + 0x6cc0) != 0)
     ) {
    uVar8 = uVar8 ^ 8;
  }
  iVar7 = func_0x822c2840();
  if ((iVar7 != 0) &&
     (((sVar1 = *(short *)(iVar7 + 8), sVar1 == 0x201 || (sVar1 == 0x209)) || (sVar1 == 0x202)))) {
    uVar8 = uVar8 << 0x20;
  }
  iVar7 = func_0x82b9a478(*(undefined4 *)(iVar5 + 4),0);
  if (((iVar7 == 0) && (iVar6 != 0)) &&
     ((*(short *)(iVar6 + 2) == 7 &&
      ((iVar7 = func_0x82dc0d90(iVar5,*(undefined4 *)(iVar5 + 4),1), iVar7 == 0 &&
       (*(short *)(iVar6 + 8) == 500)))))) {
    uVar8 = uVar8 | 0x10;
  }
  iVar6 = func_0x82dc0d90(iVar5,*(undefined4 *)(iVar5 + 4),1);
  if (iVar6 != 0) {
    return 0;
  }
  return uVar8;
}

