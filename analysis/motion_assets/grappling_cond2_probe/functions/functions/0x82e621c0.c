// rea decompile_all
// name: FUN_82e621c0
// address: 0x82e621c0
// body: available
// range: 0x82e621c0-0x82e622e7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cbd60f5649f6c469191a9c7a691f627da6f6edf8b02aabd95b37a8d1029af878
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_cond2_probe/seeds.tsv (sha256 cafb3306804a5b5dffa73176a84fba8dfe8f934fed8880337579cac6fc0a3131: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82e621c0(undefined8 param_1,undefined8 param_2,int *param_3)

{
  float fVar1;
  float *pfVar2;
  undefined4 *puVar3;
  int in_r0;
  undefined8 uVar4;
  int iVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs44 [16];
  undefined1 in_vs45 [16];
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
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
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float afStack_40 [2];
  float fStack_38;
  
  FUN_82efc90c();
  auVar10 = altv207_13(in_vs32,in_vs36);
  auVar9 = altv207_13(in_vs32,in_vs35);
  fVar1 = in_register_000103e0 * in_register_000103f0 + in_register_000103e4 * in_register_000103f4
          + in_register_000103e8 * in_register_000103f8;
  pfVar2 = (float *)((int)afStack_40 + in_r0 & 0xfffffff0);
  *pfVar2 = fVar1;
  pfVar2[1] = fVar1;
  pfVar2[2] = fVar1;
  pfVar2[3] = fVar1;
  dVar7 = (double)afStack_40[0];
  if (1.0 <= (double)afStack_40[0]) {
    dVar7 = 1.0;
  }
  dVar8 = 0.0;
  if (ABS(dVar7) < 1.0) {
    dVar7 = (double)FUN_82efd428(dVar7);
    dVar6 = (double)(float)dVar7;
  }
  else {
    dVar6 = dVar8;
    if (dVar7 <= 0.0) {
      dVar6 = 3.1415927410125732;
    }
  }
  iVar5 = (int)(dVar6 * 57.2957763671875);
  if ((iVar5 < 1) || (0xb3 < iVar5)) {
    uVar4 = 0;
  }
  else {
    altv207_13(in_vs32,auVar9);
    altv207_13(in_vs32,auVar10);
    vectorNegativeMultiplySubtractFloatingPoint(in_vs32,in_vs45,in_vs44);
    pfVar2 = (float *)((int)afStack_40 + in_r0 & 0xfffffff0);
    *pfVar2 = in_vr59 * in_register_000103c0;
    pfVar2[1] = in_register_000103b8 * in_vr60;
    pfVar2[2] = in_vr59 * in_register_000103c4;
    pfVar2[3] = in_register_000103b4 * in_register_000103c8;
    altv207_13(in_vs32,in_vs41);
    puVar3 = (undefined4 *)((int)afStack_40 + in_r0 & 0xfffffff0);
    *puVar3 = in_register_00010380;
    puVar3[1] = in_register_00010384;
    puVar3[2] = in_register_00010388;
    puVar3[3] = in_vr56;
    if (dVar8 <= (double)fStack_38) {
      iVar5 = -iVar5;
    }
    *param_3 = iVar5;
    uVar4 = 1;
  }
  return uVar4;
}

