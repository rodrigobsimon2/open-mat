// rea decompile_all
// name: FUN_82c73e38
// address: 0x82c73e38
// body: available
// range: 0x82c73e38-0x82c74617 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0d8b6bd911272e2eabb2f7e539c90df27c97fc0ca037e11c562dc82ff274217d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter_announce_probe/seeds.tsv (sha256 9f815c4bca277130fea89932525d43c44e9b19f655c6636dd01ce9899d22d975: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 1 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82c73e38(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  float fVar1;
  int iVar2;
  undefined4 *puVar3;
  float *pfVar4;
  undefined4 *puVar5;
  undefined1 *puVar6;
  longlong lVar7;
  double dVar8;
  double dVar9;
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
  float fStack_100;
  uint uStack_fc;
  float fStack_f8;
  uint uStack_f4;
  float afStack_f0 [2];
  float fStack_e8;
  float fStack_e0;
  
  FUN_82efc8fc();
  iVar2 = FUN_82efd180();
  lVar7 = 5;
  *(undefined4 *)(iVar2 + 0xdb0) = *(undefined4 *)(iVar2 + 0x724c);
  puVar5 = (undefined4 *)(iVar2 + 0x724c);
  puVar3 = (undefined4 *)(iVar2 + 0xdb0);
  do {
    puVar5 = puVar5 + 1;
    puVar3 = puVar3 + 1;
    *puVar3 = *puVar5;
    lVar7 = lVar7 + -1;
  } while (lVar7 != 0);
  puVar6 = (undefined1 *)(iVar2 + 0xdb0);
  dVar8 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,0);
  dVar9 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,1);
  dVar10 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,2);
  dVar11 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,3);
  dVar12 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,4);
  dVar13 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,5);
  dVar14 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,6);
  dVar15 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,7);
  dVar16 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,8);
  dVar17 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,9);
  dVar18 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,10);
  dVar19 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,0xb);
  dVar20 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,0xc);
  dVar21 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,0xd);
  dVar22 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,0xe);
  dVar23 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,0xf);
  dVar24 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,0x10);
  dVar25 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,0x11);
  dVar26 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,0x12);
  afStack_f0[0] = (float)dVar26;
  dVar26 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,0x13);
  fStack_e8 = (float)dVar26;
  dVar26 = (double)func_0x82ee13f8(puVar6,param_2,param_3,param_4,0x14);
  fStack_e0 = (float)dVar26;
  func_0x82ee13f8(puVar6,param_2,param_3,param_4,0x15);
  fVar1 = afStack_f0[0];
  _fStack_100 = CONCAT44(0x78,uStack_fc);
  uStack_f4 = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdb0) * dVar8);
  _fStack_f8 = CONCAT44(uStack_f4,uStack_f4);
  pfVar4 = &fStack_100;
  if (uStack_f4 < 0x79) {
    pfVar4 = &fStack_f8;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *puVar6 = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdb1) * dVar9);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(iVar2 + 0xdb1) = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdb2) * dVar10);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(iVar2 + 0xdb2) = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdb3) * dVar11);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(iVar2 + 0xdb3) = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdb4) * dVar12);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(iVar2 + 0xdb4) = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdb5) * dVar13);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(iVar2 + 0xdb5) = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdb6) * dVar14);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(iVar2 + 0xdb6) = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdb7) * dVar15);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(iVar2 + 0xdb7) = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdb8) * dVar16);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(iVar2 + 0xdb8) = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdb9) * dVar17);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(iVar2 + 0xdb9) = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdba) * dVar18);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(iVar2 + 0xdba) = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdbb) * dVar19);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(iVar2 + 0xdbb) = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdbc) * dVar20);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(iVar2 + 0xdbc) = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdbd) * dVar21);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(iVar2 + 0xdbd) = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdbe) * dVar22);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(iVar2 + 0xdbe) = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdbf) * dVar23);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(iVar2 + 0xdbf) = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdc0) * dVar24);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  _fStack_f8 = CONCAT44(0x78,uStack_f4);
  *(char *)(iVar2 + 0xdc0) = SUB41(*pfVar4,0);
  uStack_fc = (uint)(longlong)((double)*(byte *)(iVar2 + 0xdc1) * dVar25);
  _fStack_100 = CONCAT44(uStack_fc,uStack_fc);
  pfVar4 = &fStack_f8;
  if (uStack_fc < 0x79) {
    pfVar4 = &fStack_100;
  }
  afStack_f0[0] = 1.68156e-43;
  *(char *)(iVar2 + 0xdc1) = SUB41(*pfVar4,0);
  uStack_f4 = (uint)(longlong)((float)*(byte *)(iVar2 + 0xdc2) * fVar1);
  _fStack_f8 = CONCAT44(uStack_f4,uStack_f4);
  pfVar4 = afStack_f0;
  if (uStack_f4 < 0x79) {
    pfVar4 = &fStack_f8;
  }
  *(char *)(iVar2 + 0xdc2) = SUB41(*pfVar4,0);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

