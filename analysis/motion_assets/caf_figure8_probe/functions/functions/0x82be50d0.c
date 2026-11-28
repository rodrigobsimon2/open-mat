// rea decompile_all
// name: entry
// address: 0x82be50d0
// body: available
// range: 0x82be50d0-0x82be5353 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e030205ca8bf05b3b2165026527ca4e3b532f6658af01391f3d8a50c7f3bae43
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82be5350 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure8_probe/seeds.tsv (sha256 ecec94384809c0c0f12adef07d90d593157025b786fcda21cf4906b7a349bbf5: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void entry(undefined8 param_1,int param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  float *pfVar5;
  undefined8 in_r0;
  int iVar6;
  int iVar7;
  longlong lVar8;
  int *piVar9;
  undefined8 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  int iVar13;
  undefined1 in_vs32 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs50 [16];
  undefined1 in_vs56 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs58 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs60 [16];
  undefined1 in_vs61 [16];
  undefined1 in_vs63 [16];
  undefined1 auVar14 [16];
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  float in_register_00010370;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103b0;
  float in_register_000103b4;
  float in_register_000103b8;
  float in_vr59;
  float in_register_000103d0;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined8 uStack_2b8;
  undefined8 uStack_2a0;
  undefined4 uStack_298;
  undefined4 uStack_294;
  undefined1 auStack_290 [12];
  undefined4 uStack_284;
  undefined1 auStack_280 [12];
  undefined4 uStack_274;
  undefined1 auStack_270 [12];
  undefined4 uStack_264;
  undefined8 uStack_258;
  undefined1 auStack_250 [12];
  undefined4 uStack_244;
  undefined1 auStack_240 [4];
  undefined4 uStack_23c;
  undefined1 auStack_170 [4];
  undefined4 uStack_16c;
  
  iVar6 = FUN_82efc8d0();
  piVar9 = (int *)(iVar6 + 0x114);
  iVar13 = iVar6 + 0xbf80;
  lVar8 = 0x1b;
  do {
    iVar4 = *piVar9;
    if ((iVar4 != -1) &&
       ((param_2 != 0 || (iVar7 = func_0x82be1328(iVar13 + 0x520,iVar13 + 0xa40), iVar7 == 0)))) {
      iVar4 = iVar4 * 4;
      iVar7 = *(int *)(*(int *)(*(int *)(iVar6 + 0xc) + 0x20) + iVar4);
      if (iVar7 < 0) {
        uVar11 = 0;
      }
      else {
        uVar11 = *(undefined4 *)(iVar7 * 4 + *(int *)(*(int *)(iVar6 + 0xc) + 8));
      }
      iVar4 = *(int *)(*(int *)(*(int *)(iVar6 + 0x40) + 0x20) + iVar4);
      if (iVar4 < 0) {
        uVar12 = 0;
      }
      else {
        uVar12 = *(undefined4 *)(iVar4 * 4 + *(int *)(*(int *)(iVar6 + 0x40) + 8));
      }
      func_0x825a3750(auStack_170);
      func_0x825a3750(auStack_240);
      func_0x825a32c8(uVar11,auStack_170);
      func_0x825a32c8(uVar12,auStack_240);
      auVar14 = altv207_13(in_vs63,in_vs56);
      altv207_13(auVar14,in_vs57);
      in_vs61 = altv300_21(in_vs61,in_vs59);
      fVar1 = *(float *)(iVar13 + 0x538);
      fVar2 = *(float *)(iVar13 + 0x53c);
      fVar3 = *(float *)(iVar6 + 0xbf70);
      uVar11 = *(undefined4 *)(iVar13 + 0x540);
      uStack_258 = *(undefined8 *)(iVar13 + 8);
      uVar10 = *(undefined8 *)(iVar13 + 0x10);
      in_vs59 = altv207_13(in_vs32,in_vs42);
      uStack_2b8._0_4_ = (float)((ulonglong)*(undefined8 *)(iVar13 + 0x18) >> 0x20);
      uStack_2b8._4_4_ = (float)*(undefined8 *)(iVar13 + 0x18);
      iVar4 = (int)in_r0;
      pfVar5 = (float *)((uint)(auStack_290 + iVar4) & 0xfffffff0);
      *pfVar5 = in_register_000103b0 * in_register_000103f0;
      pfVar5[1] = in_register_000103b4 * in_register_000103f4;
      pfVar5[2] = in_register_000103b8 * in_register_000103f8;
      pfVar5[3] = in_vr59 * in_vr63;
      uStack_284 = uStack_258._4_4_;
      in_vs57 = altv207_13(in_vs32,in_vs40);
      pfVar5 = (float *)((uint)(auStack_270 + iVar4) & 0xfffffff0);
      *pfVar5 = in_register_00010390 + in_register_000103e0;
      pfVar5[1] = in_register_00010394 + in_register_000103e4;
      pfVar5[2] = in_register_00010398 + in_register_000103e8;
      pfVar5[3] = in_vr57 + in_vr62;
      uStack_264 = uStack_258._4_4_;
      in_vs63 = altv207_13(in_vs32,in_vs60);
      altv300_21(in_vs32,in_vs58);
      uStack_2b8 = CONCAT44(fVar3 * fVar1 * uStack_2b8._0_4_,fVar3 * fVar2 * uStack_2b8._4_4_);
      pfVar5 = (float *)((uint)(auStack_250 + iVar4) & 0xfffffff0);
      *pfVar5 = in_register_000103f0;
      pfVar5[1] = in_register_000103f4;
      pfVar5[2] = in_register_000103f8;
      pfVar5[3] = in_vr63;
      pfVar5 = (float *)((uint)(auStack_280 + iVar4) & 0xfffffff0);
      *pfVar5 = in_register_000103f0 * in_register_000103d0;
      pfVar5[1] = in_register_000103f4 * in_register_000103d0;
      pfVar5[2] = in_register_000103f8 * in_register_000103d0;
      pfVar5[3] = in_vr63 * in_register_000103d0;
      uStack_274 = uStack_244;
      altv207_13(in_vs32,in_vs50);
      pfVar5 = (float *)((int)&uStack_2a0 + iVar4 & 0xfffffff0);
      *pfVar5 = in_register_00010340 * in_register_00010370;
      pfVar5[1] = in_register_00010344 * in_register_00010370;
      pfVar5[2] = in_register_00010348 * in_register_00010370;
      pfVar5[3] = in_vr52 * in_register_00010370;
      *(undefined8 *)(iVar13 + 0xf70) = uVar10;
      uStack_294 = uStack_244;
      *(undefined8 *)(iVar13 + 0xf78) = uStack_2b8;
      *(undefined8 *)(iVar13 + 0xf60) = uStack_2a0;
      *(ulonglong *)(iVar13 + 0xf68) = CONCAT44(uStack_298,uStack_244);
      func_0x82255838(uStack_16c,uStack_23c,uVar11);
    }
    lVar8 = lVar8 + -1;
    piVar9 = piVar9 + 1;
    iVar13 = iVar13 + 0x30;
  } while (lVar8 != 0);
  FUN_82efcac0(iVar6 + 0xc9b0,(undefined4 *)(iVar6 + 0xc490),0x520);
  *(undefined4 *)(iVar6 + 0xced0) = *(undefined4 *)(iVar6 + 0xc490);
  FUN_82efc920();
  return;
}

