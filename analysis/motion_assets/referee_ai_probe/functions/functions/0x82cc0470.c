// rea decompile_all
// name: FUN_82cc0470
// address: 0x82cc0470
// body: available
// range: 0x82cc0470-0x82cc06f3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cc0470(void)

{
  int *piVar1;
  uint uVar2;
  undefined4 *puVar3;
  bool bVar4;
  bool bVar5;
  int in_r0;
  int iVar6;
  int iVar7;
  int iVar8;
  longlong lVar9;
  undefined4 uVar10;
  undefined8 *puVar11;
  double dVar12;
  undefined1 in_vs32 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined1 in_vs59 [16];
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined4 in_register_000103e0;
  undefined4 in_register_000103e4;
  undefined4 in_register_000103e8;
  undefined4 in_vr62;
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  undefined1 auStack_80 [16];
  undefined1 auStack_70 [16];
  undefined1 auStack_60 [16];
  undefined1 auStack_50 [80];
  
  iVar6 = FUN_82efc8fc();
  if ((*(int *)(iVar6 + 0x76e4) != 1) && (*(int *)(iVar6 + 0x764c) == 0)) {
    puVar11 = (undefined8 *)(iVar6 + 0x76f0);
    uVar2 = (uint)(*(int *)(*(int *)(iVar6 + 0x7518) + 0x6c60) == -1);
    iVar7 = FUN_82cb64d0(iVar6,uVar2,puVar11,iVar6 + 0x7708);
    if (iVar7 == 0) {
      if (*(int *)(iVar6 + 0x76e0) == 0xf) {
        uVar10 = 8;
      }
      else if (*(int *)(iVar6 + 0x76e0) == 0x10) {
        uVar10 = 7;
      }
      else {
        uVar10 = 2;
      }
      *(undefined4 *)(iVar6 + 0x76e0) = uVar10;
      *(undefined4 *)(iVar6 + 0x770c) = 0;
    }
    else {
      FUN_82cbe4d8(iVar6,*puVar11,*(undefined8 *)(iVar6 + 0x76f8));
      piVar1 = *(int **)((uVar2 + 0x1d46) * 4 + iVar6);
      *(undefined4 *)(iVar6 + 0x7730) = 1;
      iVar8 = (**(code **)(*piVar1 + 8))(piVar1,piVar1[0x16b]);
      *(undefined8 *)(iVar6 + 0x7740) = *(undefined8 *)(iVar8 + 0x30);
      iVar7 = *(int *)(iVar6 + 0x7648);
      *(undefined8 *)(iVar6 + 0x7748) = *(undefined8 *)(iVar8 + 0x38);
      iVar8 = DAT_833c80c0 << 2;
      bVar4 = false;
      *(int *)(iVar6 + 0x7648) = iVar7 + 1;
      if ((iVar7 == iVar8) && (*(int *)(iVar6 + 0x7644) == 0)) {
        bVar4 = true;
        *(undefined4 *)(iVar6 + 0x7644) = 1;
      }
      altv207_13(in_vs32,in_vs43);
      altv207_13(in_vs43,in_vs42);
      altv207_13(in_vs43,in_vs41);
      altv207_13(in_vs43,in_vs59);
      puVar3 = (undefined4 *)((uint)(auStack_80 + in_r0) & 0xfffffff0);
      *puVar3 = in_register_000103f0;
      puVar3[1] = in_register_000103f4;
      puVar3[2] = in_register_000103f8;
      puVar3[3] = in_vr63;
      puVar3 = (undefined4 *)((uint)(auStack_70 + in_r0) & 0xfffffff0);
      *puVar3 = in_register_000103e0;
      puVar3[1] = in_register_000103e4;
      puVar3[2] = in_register_000103e8;
      puVar3[3] = in_vr62;
      puVar3 = (undefined4 *)((uint)(auStack_60 + in_r0) & 0xfffffff0);
      *puVar3 = in_register_000103d0;
      puVar3[1] = in_register_000103d4;
      puVar3[2] = in_register_000103d8;
      puVar3[3] = in_vr61;
      puVar3 = (undefined4 *)((uint)(auStack_50 + in_r0) & 0xfffffff0);
      *puVar3 = in_register_000103c0;
      puVar3[1] = in_register_000103c4;
      puVar3[2] = in_register_000103c8;
      puVar3[3] = in_vr60;
      dVar12 = (double)func_0x8279e090(puVar11,auStack_50);
      if ((double)DAT_8333abc8 <= dVar12) {
        bVar5 = false;
        if (*(int *)(iVar6 + 0x7644) < 1) {
          dVar12 = (double)FUN_82cb7a50(iVar6);
          *(undefined4 *)(iVar6 + 0x7524) = *(undefined4 *)(iVar6 + 0x7520);
          *(float *)(iVar6 + 0x7520) = (float)dVar12;
          return 0;
        }
      }
      else {
        bVar5 = true;
      }
      if ((bVar4) && (!bVar5)) {
        *(undefined4 *)(iVar6 + 0x76e0) = 0x10;
        *(undefined4 *)(iVar6 + 0x770c) = 0;
      }
      iVar7 = *(int *)(iVar6 + 0x7644) + 1;
      *(int *)(iVar6 + 0x7644) = iVar7;
      if ((int)(((int)DAT_833c80c0 >> 1) + (uint)((int)DAT_833c80c0 < 0 && (DAT_833c80c0 & 1) != 0))
          < iVar7) {
        uVar2 = *(uint *)(iVar6 + 0x7640);
        *(undefined4 *)(iVar6 + 0x7640) = 1;
        lVar9 = (ulonglong)uVar2 - 1;
        *(uint *)(iVar6 + 0x76bc) = (int)lVar9 - ((uVar2 - 2) + (uint)(lVar9 == 0));
      }
      *(undefined4 *)(iVar6 + 0x7524) = *(undefined4 *)(iVar6 + 0x7520);
      *(undefined4 *)(iVar6 + 0x7730) = 0;
      *(undefined4 *)(iVar6 + 0x7520) = 0xc2c80000;
      iVar7 = FUN_82cb83a0(iVar6);
      if (iVar7 != 0) {
        if (*(int *)(iVar6 + 0x76e0) == 0xf) {
          *(undefined4 *)(iVar6 + 0x76d4) = 3;
          FUN_82cb9f10(iVar6,1);
        }
        else if (*(int *)(iVar6 + 0x76e0) == 0x10) {
          *(undefined4 *)(iVar6 + 0x74dc) = 9;
          FUN_82cb9f10(iVar6,1);
        }
      }
    }
  }
  return 0;
}

