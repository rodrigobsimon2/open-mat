// rea decompile_all
// name: FUN_82e182a0
// address: 0x82e182a0
// body: available
// range: 0x82e182a0-0x82e184bb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ff5f3bd560b016715e40a8f6a2667df7d7fab852f8574e68cb8afd41fa42f7d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grip_solver_probe/seeds.tsv (sha256 4b509958ac2146dac0f6d054f57740cabb395c53590375ee68a6fe8b679b1293: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82e182a0(undefined8 param_1,longlong param_2,int param_3,int *param_4,int param_5,
                     ulonglong param_6)

{
  int iVar1;
  undefined4 *puVar2;
  float *pfVar3;
  undefined8 in_r0;
  int iVar4;
  int iVar5;
  ulonglong uVar6;
  longlong lVar7;
  longlong lVar8;
  ulonglong uVar9;
  double dVar10;
  undefined1 in_vs32 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  undefined4 in_register_000103e0;
  undefined4 in_register_000103e4;
  undefined4 in_register_000103e8;
  undefined4 in_vr62;
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  float fStack_ac;
  undefined1 auStack_90 [16];
  undefined1 auStack_80 [16];
  undefined1 auStack_70 [16];
  undefined1 auStack_60 [96];
  
  iVar4 = FUN_82efc8f8();
  iVar5 = (int)param_6;
  if (((param_6 & 0xffffffff) == 0) && (iVar5 = *(int *)(iVar4 + 0x38), iVar5 == 0)) {
    return 0;
  }
  iVar1 = *param_4;
  lVar7 = -1;
  dVar10 = 3.4028234663852886e+38;
  iVar4 = *(int *)(*(int *)(iVar4 + 0x34) + 0xbb4);
  if (((-1 < iVar1) && (iVar1 < 0x1b)) &&
     (iVar1 = *(int *)((iVar1 + 0x45) * 4 + iVar4), iVar1 != -1)) {
    iVar4 = *(int *)(iVar4 + 0xc);
    iVar1 = *(int *)(*(int *)(iVar4 + 0x20) + iVar1 * 4);
    if (-1 < iVar1) {
      uVar6 = (ulonglong)*(uint *)(iVar1 * 4 + *(int *)(iVar4 + 8));
      goto LAB_82e18344;
    }
  }
  uVar6 = 0;
LAB_82e18344:
  lVar8 = 0;
  altv207_13(in_vs32,in_vs41);
  puVar2 = (undefined4 *)((uint)(auStack_90 + (int)in_r0) & 0xfffffff0);
  *puVar2 = in_register_000103f0;
  puVar2[1] = in_register_000103f4;
  puVar2[2] = in_register_000103f8;
  puVar2[3] = in_vr63;
  if (0 < param_3) {
    param_2 = param_2 + 0x14;
    do {
      iVar4 = *(int *)((int)param_2 + -0x14);
      iVar1 = *(int *)(iVar5 + 0xbb4);
      altv207_13(in_vs32,in_vs42);
      puVar2 = (undefined4 *)((uint)(auStack_80 + (int)in_r0) & 0xfffffff0);
      *puVar2 = in_register_000103e0;
      puVar2[1] = in_register_000103e4;
      puVar2[2] = in_register_000103e8;
      puVar2[3] = in_vr62;
      if (((iVar4 < 0) || (0x1a < iVar4)) ||
         (iVar4 = *(int *)((iVar4 + 0x45) * 4 + iVar1), iVar4 == -1)) {
LAB_82e18410:
        uVar9 = 0;
      }
      else {
        iVar1 = *(int *)(iVar1 + 0xc);
        iVar4 = *(int *)(*(int *)(iVar1 + 0x20) + iVar4 * 4);
        if (iVar4 < 0) goto LAB_82e18410;
        uVar9 = (ulonglong)*(uint *)(iVar4 * 4 + *(int *)(iVar1 + 8));
      }
      FUN_82e172c8(auStack_70,uVar6 + 0xf0,auStack_90);
      FUN_82e172c8(auStack_60,uVar9 + 0xf0,auStack_80);
      altv207_13(in_vs32,in_vs43);
      altv207_13(in_vs32,in_vs42);
      pfVar3 = (float *)((uint)(auStack_60 + (int)in_r0) & 0xfffffff0);
      *pfVar3 = in_register_000103d0 - in_register_000103c0;
      pfVar3[1] = in_register_000103d4 - in_register_000103c4;
      pfVar3[2] = in_register_000103d8 - in_register_000103c8;
      pfVar3[3] = in_vr61 - in_vr60;
      altv300_30(in_vs32,in_vs40);
      altv300_21(in_vs32,in_vs39);
      altv300_30(in_vs32,in_vs38);
      if ((((int)lVar7 < 0) || ((double)fStack_ac < dVar10)) &&
         (lVar7 = lVar8, dVar10 = (double)fStack_ac, param_5 != 0)) {
        return lVar8;
      }
      lVar8 = lVar8 + 1;
      param_2 = param_2 + 0x40;
    } while ((int)lVar8 < param_3);
  }
  return lVar7;
}

