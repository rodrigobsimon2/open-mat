// rea decompile_all
// name: FUN_82cc01e8
// address: 0x82cc01e8
// body: available
// range: 0x82cc01e8-0x82cc046f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cc01e8(void)

{
  uint uVar1;
  int iVar2;
  ulonglong *puVar3;
  int iVar5;
  int iVar6;
  longlong lVar4;
  double dVar7;
  undefined8 uVar8;
  ulonglong local_60;
  ulonglong local_58;
  undefined1 auStack_50 [80];
  
  iVar2 = FUN_82efc900();
  uVar1 = *(uint *)(iVar2 + 0x76c8);
  lVar4 = -(ulonglong)uVar1;
  iVar5 = (int)lVar4 + 1;
  if ((iVar5 < 0) || (9 < iVar5)) {
    iVar5 = 0;
  }
  else {
    iVar5 = *(int *)((int)((lVar4 + 0x60U & 0xffffffff) << 2) + DAT_83574a08);
  }
  if (((int)uVar1 < 0) || (9 < (int)uVar1)) {
    iVar6 = 0;
  }
  else {
    iVar6 = *(int *)((int)(((ulonglong)uVar1 + 0x5f & 0xffffffff) << 2) + DAT_83574a08);
  }
  puVar3 = (ulonglong *)FUN_82cba9b0((double)DAT_8333abb8,auStack_50,iVar2,6);
  *(ulonglong *)(iVar2 + 0x76f0) = *puVar3;
  *(ulonglong *)(iVar2 + 0x76f8) = puVar3[1];
  uVar8 = 0;
  local_58 = puVar3[1];
  local_60 = *puVar3 & 0xffffffff00000000;
  FUN_82cbde20(iVar2,&local_60,1);
  *(undefined4 *)(iVar2 + 0x7730) = 0;
  *(ulonglong *)(iVar2 + 0x7580) = local_60;
  *(ulonglong *)(iVar2 + 0x7588) = local_58;
  if ((*(int *)(*(int *)(iVar5 + 0x6ee4) + 0x4f0) != 0) ||
     (*(int *)(*(int *)(iVar6 + 0x6ee4) + 0x4f0) != 0)) {
    *(undefined4 *)(iVar2 + 0x76c0) = 1;
  }
  if (*(int *)(iVar2 + 0x76c0) == 0) {
    *(undefined4 *)(iVar2 + 0x7524) = *(undefined4 *)(iVar2 + 0x7520);
    *(undefined4 *)(iVar2 + 0x7520) = 0xc2c80000;
  }
  else {
    *(int *)(iVar2 + 0x7650) = *(int *)(iVar2 + 0x7650) + 1;
    iVar5 = FUN_82cbb230(uVar8,(double)DAT_8333abbc,iVar2);
    if ((((iVar5 == 0) &&
         (local_60 = (ulonglong)(int)(DAT_833c80d4 * 4.0),
         *(int *)(iVar2 + 0x7650) < (int)(DAT_833c80d4 * 4.0))) && (*(int *)(iVar2 + 0x76c4) == 0))
       && (*(int *)(iVar2 + 0x7644) < 1)) {
      dVar7 = (double)FUN_82cb7a50(iVar2);
      *(undefined4 *)(iVar2 + 0x7524) = *(undefined4 *)(iVar2 + 0x7520);
      *(float *)(iVar2 + 0x7520) = (float)dVar7;
      return 0;
    }
    *(undefined4 *)(iVar2 + 0x74dc) = 9;
    if (*(int *)(iVar2 + 0x76e0) == 0xf) {
      *(undefined4 *)(iVar2 + 0x770c) = 0;
    }
    *(undefined4 *)(iVar2 + 0x7524) = *(undefined4 *)(iVar2 + 0x7520);
    iVar6 = *(int *)(iVar2 + 0x7644) + 1;
    *(int *)(iVar2 + 0x7644) = iVar6;
    *(undefined4 *)(iVar2 + 0x7520) = 0xc2c80000;
    iVar5 = (int)((float)(byte)((*(int *)(iVar2 + 0x76c4) == 0) + 1) * DAT_833c80d4);
    local_60 = (ulonglong)iVar5;
    if (iVar5 <= iVar6) {
      uVar1 = *(uint *)(iVar2 + 0x7640);
      *(undefined4 *)(iVar2 + 0x7640) = 1;
      lVar4 = (ulonglong)uVar1 - 1;
      *(uint *)(iVar2 + 0x76bc) = (int)lVar4 - ((uVar1 - 2) + (uint)(lVar4 == 0));
    }
    FUN_82cb9f10(iVar2,1);
  }
  return 0;
}

