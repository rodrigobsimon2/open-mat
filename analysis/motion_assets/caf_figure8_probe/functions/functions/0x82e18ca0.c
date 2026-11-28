// rea decompile_all
// name: FUN_82e18ca0
// address: 0x82e18ca0
// body: available
// range: 0x82e18ca0-0x82e18daf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e030205ca8bf05b3b2165026527ca4e3b532f6658af01391f3d8a50c7f3bae43
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure8_probe/seeds.tsv (sha256 ecec94384809c0c0f12adef07d90d593157025b786fcda21cf4906b7a349bbf5: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82e18ca0(undefined8 param_1,undefined8 param_2,undefined8 param_3,ulonglong param_4)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  float *pfVar4;
  undefined4 *puVar5;
  int in_r0;
  int iVar6;
  int iVar7;
  undefined1 in_vs32 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs61 [16];
  undefined1 auVar8 [16];
  undefined4 in_register_00010390;
  undefined4 in_register_00010394;
  undefined4 in_register_00010398;
  undefined4 in_vr57;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  float in_register_000103c0;
  float in_register_000103c4;
  float in_register_000103c8;
  float in_vr60;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined8 local_40;
  undefined4 local_38;
  
  iVar6 = FUN_82efc908();
  if ((((param_4 & 0xffffffff) != 0) || (param_4 = (ulonglong)*(uint *)(iVar6 + 0x38), param_4 != 0)
      ) && (iVar2 = *(int *)((int)param_4 + 0xbc4), iVar2 != 0)) {
    iVar7 = *(int *)(iVar2 + 0x28);
    iVar3 = *(int *)(iVar2 + 0x30);
    iVar6 = func_0x82e182a0(iVar6,iVar7,iVar3,param_2,param_3,param_4);
    if ((-1 < iVar6) && (iVar6 < iVar3)) {
      uVar1 = *(undefined4 *)(*(int *)(iVar2 + 0x2c) + iVar6 * 0x40 + 0x1c);
      altv207_13(in_vs32,in_vs40);
      iVar7 = iVar6 * 0x40 + iVar7;
      auVar8 = altv207_13(in_vs41,in_vs37);
      altv207_13(in_vs41,auVar8);
      pfVar4 = (float *)((int)&local_40 + in_r0 & 0xfffffff0);
      *pfVar4 = in_register_000103f0 * in_register_000103e0;
      pfVar4[1] = in_register_000103f4 * in_register_000103e4;
      pfVar4[2] = in_register_000103f8 * in_register_000103e8;
      pfVar4[3] = in_vr63 * in_vr62;
      altv207_13(in_vs32,in_vs61);
      pfVar4 = (float *)((int)&local_40 + in_r0 & 0xfffffff0);
      *pfVar4 = in_register_000103b0 + in_register_000103c0;
      pfVar4[1] = in_register_000103b4 + in_register_000103c4;
      pfVar4[2] = in_register_000103b8 + in_register_000103c8;
      pfVar4[3] = in_vr59 + in_vr60;
      altv207_13(in_vs32,in_vs40);
      puVar5 = (undefined4 *)((int)&local_40 + in_r0 & 0xfffffff0);
      *puVar5 = in_register_00010390;
      puVar5[1] = in_register_00010394;
      puVar5[2] = in_register_00010398;
      puVar5[3] = in_vr57;
      *(undefined8 *)(iVar7 + 0x10) = local_40;
      *(ulonglong *)(iVar7 + 0x18) = CONCAT44(local_38,uVar1);
      return iVar7;
    }
  }
  return 0;
}

