// rea decompile_all
// name: FUN_82c73e38
// address: 0x82c73e38
// body: available
// range: 0x82c73e38-0x82c7475b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c73e38(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int *piVar4;
  int iVar5;
  int *piVar6;
  float *pfVar7;
  int *piVar8;
  longlong lVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  double dVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  float fStack_100;
  uint uStack_fc;
  float fStack_f8;
  uint uStack_f4;
  float fStack_f0;
  uint uStack_ec;
  float fStack_e8;
  uint uStack_e4;
  float fStack_e0;
  uint uStack_dc;
  
  FUN_82efc8fc();
  piVar4 = (int *)FUN_82efd180();
  lVar9 = 5;
  piVar4[0x36c] = piVar4[0x1c93];
  piVar6 = piVar4 + 0x1c93;
  piVar8 = piVar4 + 0x36c;
  do {
    piVar6 = piVar6 + 1;
    piVar8 = piVar8 + 1;
    *piVar8 = *piVar6;
    lVar9 = lVar9 + -1;
  } while (lVar9 != 0);
  piVar6 = piVar4 + 0x36c;
  dVar10 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,0);
  dVar11 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,1);
  dVar12 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,2);
  dVar13 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,3);
  dVar14 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,4);
  dVar15 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,5);
  dVar16 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,6);
  dVar17 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,7);
  dVar18 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,8);
  dVar19 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,9);
  dVar20 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,10);
  dVar21 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,0xb);
  dVar22 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,0xc);
  dVar23 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,0xd);
  dVar24 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,0xe);
  dVar25 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,0xf);
  dVar26 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,0x10);
  dVar27 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,0x11);
  dVar28 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,0x12);
  fStack_f0 = (float)dVar28;
  dVar28 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,0x13);
  fStack_e8 = (float)dVar28;
  dVar28 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,0x14);
  fStack_e0 = (float)dVar28;
  dVar28 = (double)func_0x82ee13f8(piVar6,param_2,param_3,param_4,0x15);
  fVar3 = fStack_e0;
  fVar2 = fStack_e8;
  fVar1 = fStack_f0;
  _fStack_100 = CONCAT44(0x78,uStack_fc);
  uStack_f4 = (uint)(longlong)((double)*(byte *)(piVar4 + 0x36c) * dVar10);
  _fStack_f8 = CONCAT44(uStack_f4,uStack_f4);
  pfVar7 = &fStack_100;
  if (uStack_f4 < 0x79) {
    pfVar7 = &fStack_f8;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)piVar6 = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)((int)piVar4 + 0xdb1) * dVar11);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)((int)piVar4 + 0xdb1) = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)((int)piVar4 + 0xdb2) * dVar12);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)((int)piVar4 + 0xdb2) = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)((int)piVar4 + 0xdb3) * dVar13);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)((int)piVar4 + 0xdb3) = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(piVar4 + 0x36d) * dVar14);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(piVar4 + 0x36d) = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)((int)piVar4 + 0xdb5) * dVar15);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)((int)piVar4 + 0xdb5) = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)((int)piVar4 + 0xdb6) * dVar16);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)((int)piVar4 + 0xdb6) = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)((int)piVar4 + 0xdb7) * dVar17);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)((int)piVar4 + 0xdb7) = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(piVar4 + 0x36e) * dVar18);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(piVar4 + 0x36e) = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)((int)piVar4 + 0xdb9) * dVar19);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)((int)piVar4 + 0xdb9) = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)((int)piVar4 + 0xdba) * dVar20);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)((int)piVar4 + 0xdba) = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)((int)piVar4 + 0xdbb) * dVar21);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)((int)piVar4 + 0xdbb) = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(piVar4 + 0x36f) * dVar22);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(piVar4 + 0x36f) = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)((int)piVar4 + 0xdbd) * dVar23);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)((int)piVar4 + 0xdbd) = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)((int)piVar4 + 0xdbe) * dVar24);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)((int)piVar4 + 0xdbe) = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)((int)piVar4 + 0xdbf) * dVar25);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)((int)piVar4 + 0xdbf) = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(piVar4 + 0x370) * dVar26);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(piVar4 + 0x370) = SUB41(*pfVar7,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)((int)piVar4 + 0xdc1) * dVar27);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar7 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar7 = &fStack_100;
  }
  _fStack_f0 = CONCAT44(0x78,uStack_ec);
  *(char *)((int)piVar4 + 0xdc1) = SUB41(*pfVar7,0);
  uStack_f4 = (uint)(longlong)((float)*(byte *)((int)piVar4 + 0xdc2) * fVar1);
  _fStack_f8 = CONCAT44(uStack_f4,uStack_f4);
  pfVar7 = &fStack_f0;
  if (uStack_f4 < 0x79) {
    pfVar7 = &fStack_f8;
  }
  _fStack_e8 = CONCAT44(0x78,uStack_e4);
  *(char *)((int)piVar4 + 0xdc2) = SUB41(*pfVar7,0);
  uStack_ec = (uint)(longlong)((float)*(byte *)((int)piVar4 + 0xdc3) * fVar2);
  _fStack_f0 = CONCAT44(uStack_ec,uStack_ec);
  pfVar7 = &fStack_e8;
  if (uStack_ec < 0x79) {
    pfVar7 = &fStack_f0;
  }
  _fStack_e0 = CONCAT44(0x78,uStack_dc);
  *(char *)((int)piVar4 + 0xdc3) = SUB41(*pfVar7,0);
  uStack_e4 = (uint)(longlong)((float)*(byte *)(piVar4 + 0x371) * fVar3);
  _fStack_e8 = CONCAT44(uStack_e4,uStack_e4);
  pfVar7 = &fStack_e0;
  if (uStack_e4 < 0x79) {
    pfVar7 = &fStack_e8;
  }
  _fStack_f0 = CONCAT44(0x78,uStack_ec);
  *(char *)(piVar4 + 0x371) = SUB41(*pfVar7,0);
  uStack_dc = (uint)(longlong)((double)*(byte *)((int)piVar4 + 0xdc5) * dVar28);
  _fStack_e0 = CONCAT44(uStack_dc,uStack_dc);
  pfVar7 = &fStack_f0;
  if (uStack_dc < 0x79) {
    pfVar7 = &fStack_e0;
  }
  piVar8 = piVar4 + 0x1c99;
  *(char *)((int)piVar4 + 0xdc5) = SUB41(*pfVar7,0);
  piVar6 = piVar4 + 0x36c;
  lVar9 = 5;
  piVar4[0x1c99] = piVar4[0x36c];
  do {
    piVar6 = piVar6 + 1;
    piVar8 = piVar8 + 1;
    *piVar8 = *piVar6;
    lVar9 = lVar9 + -1;
  } while (lVar9 != 0);
  iVar5 = (**(code **)(*piVar4 + 0xbc))(piVar4);
  if ((-1 < iVar5) && (iVar5 < 10)) {
    if (*(int *)((iVar5 + 0x5f) * 4 + DAT_83574a08) != 0) {
      func_0x82c8f960();
    }
  }
  FUN_82efd1cc();
  return;
}

