// rea decompile_all
// name: FUN_82cbfe58
// address: 0x82cbfe58
// body: available
// range: 0x82cbfe58-0x82cc005f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cbfe58(void)

{
  float fVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined8 *puVar5;
  int iVar6;
  longlong lVar7;
  double dVar8;
  undefined8 uVar9;
  undefined8 local_50;
  undefined8 local_48;
  undefined1 auStack_40 [64];
  
  iVar4 = FUN_82efc908();
  puVar5 = (undefined8 *)FUN_82cba9b0((double)DAT_8333abac,auStack_40,iVar4,5);
  *(undefined8 *)(iVar4 + 0x76f0) = *puVar5;
  *(undefined8 *)(iVar4 + 0x76f8) = puVar5[1];
  uVar9 = 0;
  local_48 = puVar5[1];
  FUN_82cbde20(iVar4,&local_50,1);
  *(undefined8 *)(iVar4 + 0x7580) = local_50;
  *(undefined8 *)(iVar4 + 0x7588) = local_48;
  if (*(int *)(iVar4 + 0x7640) != 1) {
    *(undefined4 *)(iVar4 + 0x7730) = 1;
    *(undefined8 *)(iVar4 + 0x7740) = *(undefined8 *)(iVar4 + 0x76f0);
    *(undefined8 *)(iVar4 + 0x7748) = *(undefined8 *)(iVar4 + 0x76f8);
  }
  iVar3 = DAT_833c80c0;
  iVar6 = *(int *)(iVar4 + 0x7648);
  *(int *)(iVar4 + 0x7648) = iVar6 + 1;
  if ((iVar6 == iVar3 << 2) && (*(int *)(iVar4 + 0x7644) == 0)) {
    *(undefined4 *)(iVar4 + 0x7644) = 1;
  }
  fVar1 = DAT_8333abb0;
  if ((*(int *)(iVar4 + 0x7518) != 0) && (*(int *)(*(int *)(iVar4 + 0x7518) + 0x6c38) != 0)) {
    fVar1 = 200.0;
  }
  iVar6 = FUN_82cbb230(uVar9,(double)fVar1,iVar4);
  if (((iVar6 == 0) && (*(int *)(iVar4 + 0x76c4) == 0)) && (*(int *)(iVar4 + 0x7644) < 1)) {
    if (*(int *)(iVar4 + 0x7640) != 1) {
      dVar8 = (double)FUN_82cb7a50(iVar4);
      *(undefined4 *)(iVar4 + 0x7524) = *(undefined4 *)(iVar4 + 0x7520);
      *(float *)(iVar4 + 0x7520) = (float)dVar8;
    }
  }
  else {
    iVar6 = *(int *)(iVar4 + 0x7644) + 1;
    *(int *)(iVar4 + 0x7644) = iVar6;
    if (DAT_833c80c0 < iVar6) {
      uVar2 = *(uint *)(iVar4 + 0x7640);
      *(undefined4 *)(iVar4 + 0x7640) = 1;
      lVar7 = (ulonglong)uVar2 - 1;
      *(uint *)(iVar4 + 0x76bc) = (int)lVar7 - ((uVar2 - 2) + (uint)(lVar7 == 0));
    }
    *(undefined4 *)(iVar4 + 0x7730) = 0;
    *(undefined4 *)(iVar4 + 0x74dc) = 9;
    if (*(int *)(iVar4 + 0x76e0) == 0xf) {
      *(undefined4 *)(iVar4 + 0x770c) = 0;
    }
    *(undefined4 *)(iVar4 + 0x7524) = *(undefined4 *)(iVar4 + 0x7520);
    *(undefined4 *)(iVar4 + 0x7520) = 0xc2c80000;
    iVar6 = FUN_82cb83a0(iVar4);
    if (iVar6 != 0) {
      FUN_82cb9f10(iVar4,1);
    }
  }
  return 0;
}

