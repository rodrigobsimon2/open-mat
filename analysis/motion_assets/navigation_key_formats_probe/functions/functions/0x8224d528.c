// rea decompile_all
// name: FUN_8224d528
// address: 0x8224d528
// body: available
// range: 0x8224d528-0x8224da57 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa7320c08b53265b7bce10a60dd17e23c6111c6e1d98b42663a6acc10dd901e0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_key_formats_probe/seeds.tsv (sha256 948c67639dd94e69231a35eb1fdde53769dfffc7ae29fa4951ea71f03bdaf496: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8224d528(undefined8 param_1,double param_2,undefined8 param_3,longlong param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float *pfVar9;
  char cVar10;
  char cVar11;
  int in_r0;
  char *pcVar12;
  float *pfVar13;
  int iVar14;
  longlong lVar15;
  double dVar16;
  double extraout_f1;
  double dVar17;
  double dVar18;
  double dVar19;
  undefined1 in_vs32 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs42 [16];
  undefined1 auVar20 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs62 [16];
  undefined1 auVar21 [16];
  float in_register_00010310;
  float in_register_00010320;
  float in_register_00010324;
  float in_register_00010328;
  float in_vr50;
  float in_register_00010340;
  float in_register_00010344;
  float in_register_00010348;
  float in_vr52;
  float in_register_00010370;
  float in_register_00010374;
  float in_register_00010378;
  float in_vr55;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined1 auStack_a0 [7];
  char cStack_99;
  undefined1 auStack_90 [7];
  char cStack_89;
  undefined1 auStack_80 [16];
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  
  pcVar12 = (char *)FUN_82efc8f0();
  pfVar13 = (float *)param_4;
  altv207_13(in_vs32,in_vs39);
  altv207_13(in_vs32,in_vs62);
  altv207_13(in_vs32,in_vs42);
  if (in_register_000103d0 < in_register_000103e0) {
    in_register_000103d0 = in_register_000103e0;
  }
  if (in_register_000103d4 < in_register_000103e4) {
    in_register_000103d4 = in_register_000103e4;
  }
  if (in_register_000103d8 < in_register_000103e8) {
    in_register_000103d8 = in_register_000103e8;
  }
  if (in_vr61 < in_vr62) {
    in_vr61 = in_vr62;
  }
  pfVar9 = (float *)((int)&fStack_70 + in_r0 & 0xfffffff0);
  *pfVar9 = in_register_000103d0;
  pfVar9[1] = in_register_000103d4;
  pfVar9[2] = in_register_000103d8;
  pfVar9[3] = in_vr61;
  fVar3 = in_register_000103f0;
  if (in_register_000103e0 < in_register_000103f0) {
    fVar3 = in_register_000103e0;
  }
  fVar4 = in_register_000103f4;
  if (in_register_000103e4 < in_register_000103f4) {
    fVar4 = in_register_000103e4;
  }
  fVar6 = in_register_000103f8;
  if (in_register_000103e8 < in_register_000103f8) {
    fVar6 = in_register_000103e8;
  }
  fVar8 = in_vr63;
  if (in_vr62 < in_vr63) {
    fVar8 = in_vr62;
  }
  altv207_13(in_vs42,in_vs39);
  pfVar9 = (float *)((uint)(auStack_80 + in_r0) & 0xfffffff0);
  *pfVar9 = fVar3;
  pfVar9[1] = fVar4;
  pfVar9[2] = fVar6;
  pfVar9[3] = fVar8;
  altv207_13(in_vs32,in_vs38);
  fVar3 = in_register_000103f0;
  if (in_register_000103a0 < in_register_000103f0) {
    fVar3 = in_register_000103a0;
  }
  fVar4 = in_register_000103f4;
  if (in_register_000103a4 < in_register_000103f4) {
    fVar4 = in_register_000103a4;
  }
  fVar6 = in_register_000103f8;
  if (in_register_000103a8 < in_register_000103f8) {
    fVar6 = in_register_000103a8;
  }
  fVar8 = in_vr63;
  if (in_vr58 < in_vr63) {
    fVar8 = in_vr58;
  }
  pfVar9 = (float *)((uint)(auStack_a0 + in_r0) & 0xfffffff0);
  *pfVar9 = in_register_000103f0;
  pfVar9[1] = in_register_000103f4;
  pfVar9[2] = in_register_000103f8;
  pfVar9[3] = in_vr63;
  altv207_13(in_vs32,in_vs37);
  fVar1 = in_register_000103f0;
  if (in_register_000103f0 < in_register_000103a0) {
    fVar1 = in_register_000103a0;
  }
  fVar2 = in_register_000103f4;
  if (in_register_000103f4 < in_register_000103a4) {
    fVar2 = in_register_000103a4;
  }
  fVar5 = in_register_000103f8;
  if (in_register_000103f8 < in_register_000103a8) {
    fVar5 = in_register_000103a8;
  }
  fVar7 = in_vr63;
  if (in_vr63 < in_vr58) {
    fVar7 = in_vr58;
  }
  pfVar9 = (float *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
  *pfVar9 = in_register_000103f0;
  pfVar9[1] = in_register_000103f4;
  pfVar9[2] = in_register_000103f8;
  pfVar9[3] = in_vr63;
  pfVar9 = (float *)((int)&fStack_70 + in_r0 & 0xfffffff0);
  *pfVar9 = fVar1;
  pfVar9[1] = fVar2;
  pfVar9[2] = fVar5;
  pfVar9[3] = fVar7;
  auVar20 = altv207_13(in_vs32,in_vs41);
  pfVar9 = (float *)((uint)(auStack_80 + in_r0) & 0xfffffff0);
  *pfVar9 = fVar3;
  pfVar9[1] = fVar4;
  pfVar9[2] = fVar6;
  pfVar9[3] = fVar8;
  auVar21 = altv207_13(in_vs32,in_vs59);
  fVar3 = in_register_000103f0;
  if (in_register_000103f0 < in_register_00010370) {
    fVar3 = in_register_00010370;
  }
  fVar4 = in_register_000103f4;
  if (in_register_000103f4 < in_register_00010374) {
    fVar4 = in_register_00010374;
  }
  fVar6 = in_register_000103f8;
  if (in_register_000103f8 < in_register_00010378) {
    fVar6 = in_register_00010378;
  }
  fVar8 = in_vr63;
  if (in_vr63 < in_vr55) {
    fVar8 = in_vr55;
  }
  pfVar9 = (float *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
  *pfVar9 = in_register_000103f0;
  pfVar9[1] = in_register_000103f4;
  pfVar9[2] = in_register_000103f8;
  pfVar9[3] = in_vr63;
  pfVar9 = (float *)((int)&fStack_70 + in_r0 & 0xfffffff0);
  *pfVar9 = fVar3;
  pfVar9[1] = fVar4;
  pfVar9[2] = fVar6;
  pfVar9[3] = fVar8;
  altv207_13(in_vs32,auVar21);
  fVar3 = in_register_000103e0;
  if (in_register_00010370 < in_register_000103e0) {
    fVar3 = in_register_00010370;
  }
  fVar4 = in_register_000103e4;
  if (in_register_00010374 < in_register_000103e4) {
    fVar4 = in_register_00010374;
  }
  fVar6 = in_register_000103e8;
  if (in_register_00010378 < in_register_000103e8) {
    fVar6 = in_register_00010378;
  }
  fVar8 = in_vr62;
  if (in_vr55 < in_vr62) {
    fVar8 = in_vr55;
  }
  fVar1 = (float)(1.0 / extraout_f1);
  fVar2 = (float)(extraout_f1 * 0.007874015718698502);
  altv207_13(in_vs32,auVar20);
  pfVar9 = (float *)((uint)(auStack_a0 + in_r0) & 0xfffffff0);
  *pfVar9 = in_register_000103e0;
  pfVar9[1] = in_register_000103e4;
  pfVar9[2] = in_register_000103e8;
  pfVar9[3] = in_vr62;
  pfVar9 = (float *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
  *pfVar9 = in_register_000103f0;
  pfVar9[1] = in_register_000103f4;
  pfVar9[2] = in_register_000103f8;
  pfVar9[3] = in_vr63;
  pfVar9 = (float *)((uint)(auStack_80 + in_r0) & 0xfffffff0);
  *pfVar9 = fVar3;
  pfVar9[1] = fVar4;
  pfVar9[2] = fVar6;
  pfVar9[3] = fVar8;
  altv207_13(in_vs32,in_vs37);
  pfVar9 = (float *)((int)&fStack_70 + in_r0 & 0xfffffff0);
  *pfVar9 = in_register_000103f0 + in_register_00010340;
  pfVar9[1] = in_register_000103f4 + in_register_00010344;
  pfVar9[2] = in_register_000103f8 + in_register_00010348;
  pfVar9[3] = in_vr63 + in_vr52;
  param_4 = param_4 + 8;
  altv300_21(in_vs32,in_vs40);
  altv207_13(in_vs32,in_vs39);
  fVar8 = 127.0;
  pfVar9 = (float *)((int)&fStack_70 + in_r0 & 0xfffffff0);
  *pfVar9 = in_register_00010320 * in_register_00010310;
  pfVar9[1] = in_register_00010324 * in_register_00010310;
  pfVar9[2] = in_register_00010328 * in_register_00010310;
  pfVar9[3] = in_vr50 * in_register_00010310;
  cStack_99 = (char)(int)(fVar1 * fStack_68 * 127.0);
  cVar10 = cStack_99;
  pcVar12[10] = cStack_99;
  cStack_99 = (char)(int)(fVar1 * fStack_6c * 127.0);
  cVar11 = cStack_99;
  cStack_99 = (char)(int)(fVar1 * fStack_70 * 127.0);
  pcVar12[5] = cVar11;
  *pcVar12 = cStack_99;
  fVar3 = (float)(longlong)cStack_99;
  fVar4 = (float)(longlong)cVar10;
  fVar6 = (float)(longlong)cVar11;
  dVar19 = ABS(-(double)(fVar3 * fVar2 - *pfVar13));
  dVar17 = ABS(-(double)(fVar4 * fVar2 - pfVar13[2]));
  dVar18 = ABS(-(double)(fVar6 * fVar2 - pfVar13[1]));
  dVar16 = 0.0;
  if (0.0 < dVar19) {
    dVar16 = dVar19;
  }
  if (dVar16 < dVar18) {
    dVar16 = dVar18;
  }
  if (dVar16 < dVar17) {
    dVar16 = dVar17;
  }
  dVar19 = ABS(-(double)(fVar3 * fVar2 - pfVar13[4]));
  dVar18 = ABS(-(double)(fVar6 * fVar2 - pfVar13[5]));
  dVar17 = ABS(-(double)(fVar4 * fVar2 - pfVar13[6]));
  if (dVar16 < dVar19) {
    dVar16 = dVar19;
  }
  if (dVar16 < dVar18) {
    dVar16 = dVar18;
  }
  if (dVar16 < dVar17) {
    dVar16 = dVar17;
  }
  dVar19 = ABS(-(double)(fVar3 * fVar2 - pfVar13[8]));
  dVar18 = ABS(-(double)(fVar6 * fVar2 - pfVar13[9]));
  dVar17 = ABS(-(double)(fVar4 * fVar2 - pfVar13[10]));
  if (dVar16 < dVar19) {
    dVar16 = dVar19;
  }
  if (dVar16 < dVar18) {
    dVar16 = dVar18;
  }
  if (dVar16 < dVar17) {
    dVar16 = dVar17;
  }
  dVar19 = ABS(-(double)(fVar3 * fVar2 - pfVar13[0xc]));
  dVar18 = ABS(-(double)(fVar6 * fVar2 - pfVar13[0xd]));
  dVar17 = ABS(-(double)(fVar4 * fVar2 - pfVar13[0xe]));
  if (dVar16 < dVar19) {
    dVar16 = dVar19;
  }
  if (dVar16 < dVar18) {
    dVar16 = dVar18;
  }
  if (dVar16 < dVar17) {
    dVar16 = dVar17;
  }
  fVar3 = (float)(dVar16 / param_2) * 255.0 + 1.0;
  if (255.0 <= fVar3) {
    fVar3 = 255.0;
  }
  cStack_99 = (char)(longlong)fVar3;
  lVar15 = 4;
  pcVar12[0xf] = cStack_99;
  iVar14 = 0;
  fVar4 = -127.0;
  fVar3 = 1.0 / ((float)((double)((float)((longlong)fVar3 & 0xff) * 0.003921569) * param_2) *
                0.007874016);
  do {
    pfVar13 = (float *)param_4;
    fVar6 = -((float)(longlong)*pcVar12 * fVar2 - pfVar13[-2]) * fVar3;
    if (fVar6 <= 0.0) {
      if (fVar6 < 0.0) {
        fVar6 = fVar6 - 0.5;
      }
    }
    else {
      fVar6 = fVar6 + 0.5;
    }
    fVar1 = fVar6;
    if ((128.0 <= ABS(fVar6)) && (fVar1 = fVar4, 0.0 < fVar6)) {
      fVar1 = fVar8;
    }
    cStack_89 = (char)(int)fVar1;
    pcVar12[iVar14 + 1] = cStack_89;
    fVar6 = -((float)(longlong)pcVar12[5] * fVar2 - pfVar13[-1]) * fVar3;
    if (fVar6 <= 0.0) {
      if (fVar6 < 0.0) {
        fVar6 = fVar6 - 0.5;
      }
    }
    else {
      fVar6 = fVar6 + 0.5;
    }
    fVar1 = fVar6;
    if ((128.0 <= ABS(fVar6)) && (fVar1 = fVar4, 0.0 < fVar6)) {
      fVar1 = fVar8;
    }
    cStack_89 = (char)(int)fVar1;
    pcVar12[iVar14 + 6] = cStack_89;
    fVar6 = -((float)(longlong)pcVar12[10] * fVar2 - *pfVar13) * fVar3;
    if (fVar6 <= 0.0) {
      if (fVar6 < 0.0) {
        fVar6 = fVar6 - 0.5;
      }
    }
    else {
      fVar6 = fVar6 + 0.5;
    }
    fVar1 = fVar6;
    if ((128.0 <= ABS(fVar6)) && (fVar1 = fVar4, 0.0 < fVar6)) {
      fVar1 = fVar8;
    }
    param_4 = param_4 + 0x10;
    cStack_89 = (char)(int)fVar1;
    pcVar12[iVar14 + 0xb] = cStack_89;
    iVar14 = iVar14 + 1;
    lVar15 = lVar15 + -1;
  } while (lVar15 != 0);
  return;
}

