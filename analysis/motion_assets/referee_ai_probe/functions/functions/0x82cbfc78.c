// rea decompile_all
// name: FUN_82cbfc78
// address: 0x82cbfc78
// body: available
// range: 0x82cbfc78-0x82cbfe57 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined8 FUN_82cbfc78(void)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  longlong lVar5;
  double dVar6;
  undefined8 uVar7;
  ulonglong local_40;
  undefined8 local_38;
  
  iVar2 = FUN_82efc90c();
  FUN_82cbd678(iVar2,(undefined8 *)(iVar2 + 0x76f0),*(undefined4 *)(iVar2 + 0x76e0));
  local_38 = *(undefined8 *)(iVar2 + 0x76f8);
  uVar7 = 0;
  local_40 = *(ulonglong *)(iVar2 + 0x76f0) & 0xffffffff00000000;
  FUN_82cbde20(iVar2,&local_40,1);
  *(ulonglong *)(iVar2 + 0x7580) = local_40;
  *(undefined8 *)(iVar2 + 0x7588) = local_38;
  uVar3 = FUN_82cba788(iVar2,*(undefined4 *)
                              (((*(int *)(*(int *)(iVar2 + 0x7518) + 0x6c60) == -1) + 0x1d46) * 4 +
                              iVar2));
  *(undefined4 *)(iVar2 + 0x7708) = uVar3;
  if (*(int *)(iVar2 + 0x7640) != 1) {
    *(undefined4 *)(iVar2 + 0x7730) = 1;
    *(undefined8 *)(iVar2 + 0x7740) = *(undefined8 *)(iVar2 + 0x76f0);
    *(undefined8 *)(iVar2 + 0x7748) = *(undefined8 *)(iVar2 + 0x76f8);
  }
  uVar1 = DAT_833c80c0;
  iVar4 = *(int *)(iVar2 + 0x7648);
  *(int *)(iVar2 + 0x7648) = iVar4 + 1;
  if ((iVar4 == uVar1 << 2) && (*(int *)(iVar2 + 0x7644) == 0)) {
    *(undefined4 *)(iVar2 + 0x7644) = 1;
  }
  iVar4 = FUN_82cbb230(uVar7,(double)DAT_8333abb0,iVar2);
  if ((iVar4 == 0) && (*(int *)(iVar2 + 0x7644) < 1)) {
    if (*(int *)(iVar2 + 0x7640) != 1) {
      dVar6 = (double)FUN_82cb7a50(iVar2);
      *(undefined4 *)(iVar2 + 0x7524) = *(undefined4 *)(iVar2 + 0x7520);
      *(float *)(iVar2 + 0x7520) = (float)dVar6;
    }
  }
  else {
    iVar4 = *(int *)(iVar2 + 0x7644) + 1;
    *(int *)(iVar2 + 0x7644) = iVar4;
    if ((int)(((int)DAT_833c80c0 >> 1) + (uint)((int)DAT_833c80c0 < 0 && (DAT_833c80c0 & 1) != 0)) <
        iVar4) {
      uVar1 = *(uint *)(iVar2 + 0x7640);
      *(undefined4 *)(iVar2 + 0x7640) = 1;
      lVar5 = (ulonglong)uVar1 - 1;
      *(uint *)(iVar2 + 0x76bc) = (int)lVar5 - ((uVar1 - 2) + (uint)(lVar5 == 0));
    }
    *(undefined4 *)(iVar2 + 0x7730) = 0;
    *(undefined4 *)(iVar2 + 0x74dc) = 9;
    if (*(int *)(iVar2 + 0x76e0) == 0xf) {
      *(undefined4 *)(iVar2 + 0x770c) = 0;
    }
    *(undefined4 *)(iVar2 + 0x7524) = *(undefined4 *)(iVar2 + 0x7520);
    *(undefined4 *)(iVar2 + 0x7520) = 0xc2c80000;
    FUN_82cb9f10(iVar2,1);
  }
  return 0;
}

