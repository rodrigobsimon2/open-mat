// rea decompile_all
// name: FUN_82cc0068
// address: 0x82cc0068
// body: available
// range: 0x82cc0068-0x82cc01e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cc0068(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined8 uVar5;
  longlong lVar6;
  double dVar7;
  undefined8 uVar8;
  undefined1 local_40 [8];
  undefined8 local_38;
  
  iVar3 = FUN_82efc90c();
  FUN_82cbd678(iVar3,iVar3 + 0x76f0,*(undefined4 *)(iVar3 + 0x76e0));
  uVar5 = *(undefined8 *)(iVar3 + 0x76f0);
  local_38 = *(undefined8 *)(iVar3 + 0x76f8);
  uVar8 = 0;
  FUN_82cbde20(iVar3,local_40,1);
  iVar4 = *(int *)(iVar3 + 0x7648);
  *(undefined8 *)(iVar3 + 0x7580) = uVar5;
  *(undefined8 *)(iVar3 + 0x7588) = local_38;
  iVar2 = DAT_833c80c0 << 2;
  *(int *)(iVar3 + 0x7648) = iVar4 + 1;
  if ((iVar4 == iVar2) && (*(int *)(iVar3 + 0x7644) == 0)) {
    *(undefined4 *)(iVar3 + 0x7644) = 1;
  }
  iVar4 = FUN_82cbb230(uVar8,(double)DAT_8333abbc,iVar3,local_38,uVar5,0xffffffffffffffff,0,0);
  if ((iVar4 == 0) && (*(int *)(iVar3 + 0x7644) < 1)) {
    dVar7 = (double)FUN_82cb7a50(iVar3);
    *(undefined4 *)(iVar3 + 0x7524) = *(undefined4 *)(iVar3 + 0x7520);
    *(float *)(iVar3 + 0x7520) = (float)dVar7;
  }
  else {
    iVar4 = *(int *)(iVar3 + 0x7644) + 1;
    *(int *)(iVar3 + 0x7644) = iVar4;
    if ((int)(((int)DAT_833c80c0 >> 1) + (uint)((int)DAT_833c80c0 < 0 && (DAT_833c80c0 & 1) != 0)) <
        iVar4) {
      uVar1 = *(uint *)(iVar3 + 0x7640);
      *(undefined4 *)(iVar3 + 0x7640) = 1;
      lVar6 = (ulonglong)uVar1 - 1;
      *(uint *)(iVar3 + 0x76bc) = (int)lVar6 - ((uVar1 - 2) + (uint)(lVar6 == 0));
    }
    *(undefined4 *)(iVar3 + 0x7730) = 0;
    *(undefined4 *)(iVar3 + 0x74dc) = 9;
    if (*(int *)(iVar3 + 0x76e0) == 0xf) {
      *(undefined4 *)(iVar3 + 0x770c) = 0;
    }
    *(undefined4 *)(iVar3 + 0x7524) = *(undefined4 *)(iVar3 + 0x7520);
    *(undefined4 *)(iVar3 + 0x7520) = 0xc2c80000;
    FUN_82cb9f10(iVar3,1);
  }
  return 0;
}

