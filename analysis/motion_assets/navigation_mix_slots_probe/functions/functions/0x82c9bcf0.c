// rea decompile_all
// name: FUN_82c9bcf0
// address: 0x82c9bcf0
// body: available
// range: 0x82c9bcf0-0x82c9e303 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4814cb857058185a22eb49be90e629e7ddcb11db2fcdb8d94d8ae4915f48d955
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c9e300 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_slots_probe/seeds.tsv (sha256 95bcb7ac0b9f251526f20d963c14b96ab1ff868ca5c948c6925287ee7e2eca90: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_82c9bcf0(void)

{
  code *pcVar1;
  undefined4 uVar2;
  float *pfVar3;
  bool bVar4;
  int in_r0;
  int *piVar6;
  int iVar7;
  char cVar12;
  short sVar11;
  int iVar8;
  int iVar9;
  ulonglong uVar5;
  int iVar10;
  undefined4 *puVar13;
  int *piVar14;
  undefined8 uVar15;
  int *piVar16;
  undefined8 uVar17;
  int *piVar18;
  ulonglong uVar19;
  int iVar20;
  undefined8 *puVar21;
  undefined4 uVar22;
  int iVar24;
  undefined8 *puVar25;
  uint uVar26;
  ulonglong uVar23;
  int *piVar27;
  ulonglong uVar28;
  uint *puVar29;
  ulonglong uVar30;
  uint uVar31;
  longlong lVar32;
  longlong lVar33;
  double dVar34;
  double dVar35;
  double dVar36;
  double dVar37;
  double dVar38;
  double dVar39;
  undefined8 uVar40;
  undefined1 in_vs32 [16];
  undefined1 auVar41 [16];
  undefined1 in_vs36 [16];
  undefined1 auVar42 [16];
  undefined1 in_vs38 [16];
  undefined1 auVar43 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs41 [16];
  undefined1 auVar44 [16];
  undefined1 in_vs42 [16];
  undefined1 auVar45 [16];
  undefined1 auVar46 [16];
  undefined1 in_vs57 [16];
  undefined1 auVar47 [16];
  undefined1 auVar48 [16];
  undefined1 in_vs59 [16];
  undefined1 in_vs60 [16];
  undefined1 in_vs61 [16];
  undefined1 in_vs62 [16];
  undefined1 in_vs63 [16];
  undefined1 auVar49 [16];
  float in_register_00010200;
  float in_register_00010204;
  float in_register_00010208;
  float in_vr32;
  float in_register_00010210;
  float in_register_00010214;
  float in_register_00010218;
  float in_vr33;
  float in_register_00010220;
  float in_register_00010224;
  float in_register_00010228;
  float in_vr34;
  float in_register_00010230;
  float in_register_00010234;
  float in_register_00010238;
  float in_vr35;
  float in_register_00010250;
  float fVar50;
  float in_register_00010254;
  float in_register_00010258;
  float in_vr37;
  float in_register_00010260;
  float fVar51;
  float in_register_00010264;
  float fVar52;
  float in_register_00010268;
  float fVar53;
  float in_vr38;
  float fVar54;
  float fVar55;
  float fVar56;
  float fVar57;
  float fVar58;
  float in_register_00010280;
  float in_register_00010284;
  float in_register_00010288;
  float in_vr40;
  float in_register_00010290;
  float fVar59;
  float in_register_00010294;
  float fVar60;
  float in_register_00010298;
  float fVar61;
  float in_vr41;
  float fVar62;
  float in_register_000102a0;
  float fVar63;
  float in_register_000102a4;
  float in_register_000102a8;
  float in_vr42;
  undefined4 in_register_000102b0;
  undefined4 in_register_000102b4;
  undefined4 in_register_000102b8;
  undefined4 in_vr43;
  undefined4 in_register_000102c0;
  float fVar64;
  undefined4 in_register_000102c4;
  float fVar65;
  undefined4 in_register_000102c8;
  float fVar66;
  undefined4 in_vr44;
  float fVar67;
  undefined4 in_register_000102d0;
  float fVar68;
  undefined4 in_register_000102d4;
  float fVar69;
  undefined4 in_register_000102d8;
  float fVar70;
  undefined4 in_vr45;
  float fVar71;
  undefined4 in_register_000102e0;
  float fVar72;
  undefined4 in_register_000102e4;
  float fVar73;
  undefined4 in_register_000102e8;
  float fVar74;
  undefined4 in_vr46;
  float fVar75;
  undefined4 in_register_000102f0;
  float fVar76;
  undefined4 in_register_000102f4;
  float fVar77;
  undefined4 in_register_000102f8;
  float fVar78;
  undefined4 in_vr47;
  float fVar79;
  undefined4 in_register_00010300;
  float fVar80;
  undefined4 in_register_00010304;
  float fVar81;
  undefined4 in_register_00010308;
  float fVar82;
  undefined4 in_vr48;
  float fVar83;
  undefined4 in_register_00010310;
  float fVar84;
  undefined4 in_register_00010314;
  float fVar85;
  undefined4 in_register_00010318;
  float fVar86;
  undefined4 in_vr49;
  float fVar87;
  undefined4 in_register_00010320;
  float fVar88;
  undefined4 in_register_00010324;
  float fVar89;
  undefined4 in_register_00010328;
  float fVar90;
  undefined4 in_vr50;
  float fVar91;
  undefined4 in_register_00010330;
  float fVar92;
  undefined4 in_register_00010334;
  float fVar93;
  undefined4 in_register_00010338;
  float fVar94;
  undefined4 in_vr51;
  float fVar95;
  undefined4 in_register_00010340;
  float fVar96;
  undefined4 in_register_00010344;
  float fVar97;
  undefined4 in_register_00010348;
  float fVar98;
  undefined4 in_vr52;
  float fVar99;
  undefined4 in_register_00010350;
  float fVar100;
  undefined4 in_register_00010354;
  float fVar101;
  undefined4 in_register_00010358;
  float fVar102;
  undefined4 in_vr53;
  float fVar103;
  undefined4 in_register_00010360;
  undefined4 in_register_00010364;
  undefined4 in_register_00010368;
  undefined4 in_vr54;
  undefined4 in_register_00010370;
  float fVar104;
  undefined4 in_register_00010374;
  float fVar105;
  undefined4 in_register_00010378;
  float fVar106;
  undefined4 in_vr55;
  float fVar107;
  undefined4 in_register_00010380;
  float fVar108;
  undefined4 in_register_00010384;
  float fVar109;
  undefined4 in_register_00010388;
  float fVar110;
  undefined4 in_vr56;
  float fVar111;
  undefined4 in_register_00010390;
  float fVar112;
  undefined4 in_register_00010394;
  float fVar113;
  undefined4 in_register_00010398;
  float fVar114;
  undefined4 in_vr57;
  float fVar115;
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  float fVar116;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  float fVar117;
  float fVar118;
  float fVar119;
  float fVar120;
  float fVar121;
  float fVar122;
  float fVar123;
  float fVar124;
  undefined1 auVar125 [16];
  undefined1 auVar126 [16];
  float local_290 [2];
  undefined8 local_288;
  undefined1 local_280 [8];
  undefined8 local_278;
  undefined8 local_270;
  undefined8 local_268;
  float local_260;
  float local_25c [3];
  float local_250 [2];
  undefined8 local_248;
  float local_240;
  undefined8 uStack_238;
  undefined1 local_230 [4];
  int iStack_22c;
  undefined8 local_228;
  undefined8 local_218;
  float local_210;
  float local_208;
  undefined4 local_1f0;
  undefined4 local_1ec;
  undefined4 local_1e8;
  undefined4 local_1e4;
  float local_1e0;
  undefined4 local_1dc;
  undefined4 local_1d8;
  float local_1d4;
  undefined4 local_1d0;
  undefined4 local_1cc;
  undefined4 local_1c8;
  undefined4 local_1c4;
  undefined4 local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined1 local_1a0 [32];
  float local_180;
  float local_178;
  undefined1 auStack_150 [48];
  undefined1 auStack_120 [12];
  undefined4 local_114;
  undefined1 auStack_110 [48];
  undefined1 auStack_e0 [224];
  
  FUN_82efc8d0();
  piVar6 = (int *)FUN_82efd1b4();
  dVar35 = (double)func_0x82b989e0(piVar6,1);
  local_240 = (float)dVar35;
  iVar7 = (**(code **)(*piVar6 + 4))(piVar6,0xffffffffffffffff);
  dVar36 = (double)func_0x827a47f8((double)(float)piVar6[0xf6f]);
  auVar125 = vectorSplatImmediateSignedWord128(0);
  dVar34 = 0.5;
  dVar38 = -0.5;
  dVar39 = dVar34;
  if (dVar36 < 0.0) {
    dVar39 = dVar38;
  }
  dVar37 = dVar34;
  if ((double)(float)piVar6[0xf73] < 0.0) {
    dVar37 = dVar38;
  }
  auVar126 = vectorUnpackD3D128(auVar125,4);
  uVar22 = auVar126._12_4_;
  uVar2 = auVar126._8_4_;
  uVar40 = 0x400921fb60000000;
  piVar6[0xf6f] = (int)((float)(longlong)(dVar36 * 32768.0 + dVar39) * 3.0517578e-05);
  uVar17 = *(undefined8 *)(iVar7 + 0x30);
  dVar36 = (double)((float)(longlong)((double)(float)piVar6[0xf73] * 32768.0 + dVar37) *
                   3.0517578e-05);
  uVar15 = *(undefined8 *)(iVar7 + 0x38);
  puVar13 = (undefined4 *)(in_r0 + iVar7 & 0xfffffff0);
  *puVar13 = uVar22;
  puVar13[1] = uVar22;
  puVar13[2] = uVar22;
  puVar13[3] = uVar22;
  puVar13 = (undefined4 *)(iVar7 + 0x10U & 0xfffffff0);
  *puVar13 = uVar22;
  puVar13[1] = uVar22;
  puVar13[2] = uVar22;
  puVar13[3] = uVar2;
  local_288._0_4_ = (float)((ulonglong)uVar15 >> 0x20);
  local_290[0] = (float)((ulonglong)uVar17 >> 0x20);
  dVar39 = dVar34;
  if ((double)local_290[0] < 0.0) {
    dVar39 = dVar38;
  }
  if ((double)local_288._0_4_ < 0.0) {
    dVar34 = dVar38;
  }
  puVar13 = (undefined4 *)(iVar7 + 0x20U & 0xfffffff0);
  *puVar13 = uVar22;
  puVar13[1] = uVar22;
  puVar13[2] = uVar22;
  puVar13[3] = uVar2;
  puVar13 = (undefined4 *)(in_r0 + iVar7 + 0x30 & 0xfffffff0);
  *puVar13 = uVar22;
  puVar13[1] = uVar22;
  puVar13[2] = uVar22;
  puVar13[3] = uVar2;
  dVar39 = (double)((float)(longlong)((double)local_290[0] * 32768.0 + dVar39) * 3.0517578e-05);
  dVar34 = (double)((float)(longlong)((double)local_288._0_4_ * 32768.0 + dVar34) * 3.0517578e-05);
  local_288 = uVar15;
  func_0x8279e7c8(0x400921fb60000000,iVar7,iVar7);
  func_0x8279e778((double)(float)piVar6[0xf6f],iVar7,iVar7);
  *(float *)(iVar7 + 0x30) = (float)dVar39;
  *(float *)(iVar7 + 0x34) = (float)dVar36;
  *(float *)(iVar7 + 0x38) = (float)dVar34;
  func_0x82b9d378(piVar6);
  dVar34 = 1.0;
  local_260 = 1.0;
  (**(code **)(*piVar6 + 0x188))(piVar6);
  (**(code **)(*piVar6 + 4))(piVar6,0xffffffffffffffff);
  iVar7 = (**(code **)(*(int *)piVar6[0x2fd] + 4))((int *)piVar6[0x2fd],0xffffffffffffffff);
  auVar48 = altv207_13(in_vs32,in_vs63);
  auVar47 = altv207_13(in_vs63,in_vs57);
  auVar46 = altv207_13(in_vs63,auVar48);
  altv207_13(in_vs63,auVar46);
  puVar13 = (undefined4 *)(in_r0 + iVar7 & 0xfffffff0);
  *puVar13 = in_register_000103a0;
  puVar13[1] = in_register_000103a4;
  puVar13[2] = in_register_000103a8;
  puVar13[3] = in_vr58;
  puVar13 = (undefined4 *)(iVar7 + 0x10U & 0xfffffff0);
  *puVar13 = in_register_00010390;
  puVar13[1] = in_register_00010394;
  puVar13[2] = in_register_00010398;
  puVar13[3] = in_vr57;
  puVar13 = (undefined4 *)(iVar7 + 0x20U & 0xfffffff0);
  *puVar13 = in_register_00010380;
  puVar13[1] = in_register_00010384;
  puVar13[2] = in_register_00010388;
  puVar13[3] = in_vr56;
  puVar13 = (undefined4 *)(iVar7 + 0x30U & 0xfffffff0);
  *puVar13 = in_register_00010370;
  puVar13[1] = in_register_00010374;
  puVar13[2] = in_register_00010378;
  puVar13[3] = in_vr55;
  (**(code **)(*piVar6 + 8))(piVar6,0xffffffffffffffff);
  iVar7 = (**(code **)(*(int *)piVar6[0x2fd] + 8))((int *)piVar6[0x2fd],0xffffffffffffffff);
  altv207_13(in_vs32,in_vs63);
  altv207_13(in_vs63,auVar47);
  altv207_13(in_vs63,auVar48);
  altv207_13(in_vs63,auVar46);
  puVar13 = (undefined4 *)(in_r0 + iVar7 & 0xfffffff0);
  *puVar13 = in_register_00010360;
  puVar13[1] = in_register_00010364;
  puVar13[2] = in_register_00010368;
  puVar13[3] = in_vr54;
  puVar13 = (undefined4 *)(iVar7 + 0x10U & 0xfffffff0);
  *puVar13 = in_register_00010350;
  puVar13[1] = in_register_00010354;
  puVar13[2] = in_register_00010358;
  puVar13[3] = in_vr53;
  puVar13 = (undefined4 *)(iVar7 + 0x20U & 0xfffffff0);
  *puVar13 = in_register_00010340;
  puVar13[1] = in_register_00010344;
  puVar13[2] = in_register_00010348;
  puVar13[3] = in_vr52;
  puVar13 = (undefined4 *)(iVar7 + 0x30U & 0xfffffff0);
  *puVar13 = in_register_00010330;
  puVar13[1] = in_register_00010334;
  puVar13[2] = in_register_00010338;
  puVar13[3] = in_vr51;
  if (piVar6[0x2fe] != 0) {
    (**(code **)(*piVar6 + 4))(piVar6,0xffffffffffffffff);
    iVar7 = (**(code **)(*(int *)piVar6[0x2fe] + 4))((int *)piVar6[0x2fe],0xffffffffffffffff);
    altv207_13(in_vs32,in_vs63);
    altv207_13(in_vs63,auVar47);
    altv207_13(in_vs63,auVar48);
    altv207_13(in_vs63,auVar46);
    puVar13 = (undefined4 *)(in_r0 + iVar7 & 0xfffffff0);
    *puVar13 = in_register_00010320;
    puVar13[1] = in_register_00010324;
    puVar13[2] = in_register_00010328;
    puVar13[3] = in_vr50;
    puVar13 = (undefined4 *)(iVar7 + 0x20U & 0xfffffff0);
    *puVar13 = in_register_00010300;
    puVar13[1] = in_register_00010304;
    puVar13[2] = in_register_00010308;
    puVar13[3] = in_vr48;
    puVar13 = (undefined4 *)(iVar7 + 0x10U & 0xfffffff0);
    *puVar13 = in_register_00010310;
    puVar13[1] = in_register_00010314;
    puVar13[2] = in_register_00010318;
    puVar13[3] = in_vr49;
    puVar13 = (undefined4 *)(iVar7 + 0x30U & 0xfffffff0);
    *puVar13 = in_register_000102f0;
    puVar13[1] = in_register_000102f4;
    puVar13[2] = in_register_000102f8;
    puVar13[3] = in_vr47;
    (**(code **)(*piVar6 + 8))(piVar6,0xffffffffffffffff);
    iVar7 = (**(code **)(*(int *)piVar6[0x2fe] + 8))((int *)piVar6[0x2fe],0xffffffffffffffff);
    altv207_13(in_vs32,in_vs63);
    altv207_13(in_vs63,auVar47);
    altv207_13(in_vs63,auVar48);
    altv207_13(in_vs63,auVar46);
    puVar13 = (undefined4 *)(in_r0 + iVar7 & 0xfffffff0);
    *puVar13 = in_register_000102e0;
    puVar13[1] = in_register_000102e4;
    puVar13[2] = in_register_000102e8;
    puVar13[3] = in_vr46;
    puVar13 = (undefined4 *)(iVar7 + 0x10U & 0xfffffff0);
    *puVar13 = in_register_000102d0;
    puVar13[1] = in_register_000102d4;
    puVar13[2] = in_register_000102d8;
    puVar13[3] = in_vr45;
    puVar13 = (undefined4 *)(iVar7 + 0x20U & 0xfffffff0);
    *puVar13 = in_register_000102c0;
    puVar13[1] = in_register_000102c4;
    puVar13[2] = in_register_000102c8;
    puVar13[3] = in_vr44;
    puVar13 = (undefined4 *)(iVar7 + 0x30U & 0xfffffff0);
    *puVar13 = in_register_000102b0;
    puVar13[1] = in_register_000102b4;
    puVar13[2] = in_register_000102b8;
    puVar13[3] = in_vr43;
  }
  (**(code **)(*(int *)piVar6[0x1bb9] + 0x28))(dVar35);
  if (piVar6[0x1bce] != 0) {
    func_0x82e73838(piVar6[0x1bce],piVar6[0x1bb9]);
  }
  func_0x822424c8(piVar6[0x1bb9],1,0);
  func_0x822489e8(piVar6[0x2fd]);
  if (piVar6[0x30d] != 0) {
    func_0x82238ee8();
  }
  piVar6[0x1ca6] = 1;
  (**(code **)(*piVar6 + 0x18))(piVar6);
  (**(code **)(*(int *)piVar6[0x1bab] + 0x10))();
  piVar6[0xe61] = -1;
  iVar7 = func_0x82c5db50(piVar6);
  if (iVar7 == 0) {
    piVar6[0xe5d] = piVar6[0xe5c];
    piVar6[0xe5c] = piVar6[0xe57];
  }
  else {
    iVar7 = func_0x82c5db60(piVar6);
    if (iVar7 != 0) {
      if (piVar6[0xe57] != piVar6[0xe5c]) {
        piVar6[0xe61] = *(int *)(piVar6[0x1bb9] + 0xbdc);
      }
      piVar6[0xe5d] = piVar6[0xe5c];
      piVar6[0xe5c] = piVar6[0xe57];
    }
  }
  dVar39 = 0.0;
  if ((piVar6[0xc31] != 0) || (piVar6[0xc32] != 0)) {
    if (0.0 < (float)piVar6[0xc33]) {
      piVar6[0xc33] = (int)-(DAT_833c80f0 * DAT_8333a044 - (float)piVar6[0xc33]);
    }
    else {
      func_0x82c8bde8(piVar6);
    }
  }
  piVar6[0xc30] = 0;
  if ((piVar6[0x1bd2] != 0) && (piVar6[0x1c82] != 0)) {
    local_25c[0] = (float)dVar34;
    iVar7 = func_0x82b96380(piVar6 + 0x1bd5,local_25c);
    if (iVar7 == 0) {
      local_25c[0] = (float)dVar34;
    }
    (**(code **)(*(int *)piVar6[0x1bd2] + 0x28))((double)(float)((double)local_25c[0] * dVar35));
  }
  uVar15 = *(undefined8 *)(piVar6[0x1bb9] + 0xb0);
  local_278 = *(undefined8 *)(piVar6[0x1bb9] + 0xb8);
  func_0x82242450(piVar6[0x1bca]);
  func_0x82d7fe78(piVar6,0);
  func_0x822458d0(piVar6[0x1bb9],*(undefined4 *)(piVar6[0x2fd] + 200),auStack_110);
  iVar7 = piVar6[0x1bb9];
  fVar63 = in_register_000102a0;
  if ((*(int *)(iVar7 + 0x10c) == 0) &&
     (local_260 = *(float *)(iVar7 + 0x1c0), (double)local_260 < dVar34)) {
    uVar17 = *(undefined8 *)(iVar7 + 0x200);
    local_288 = *(undefined8 *)(iVar7 + 0x208);
    in_vs42 = altv300_21(in_vs32,in_vs38);
    in_vs41 = altv207_13(in_vs32,in_vs39);
    pfVar3 = (float *)((int)&local_270 + in_r0 & 0xfffffff0);
    *pfVar3 = in_register_00010290 * in_register_000102a0;
    pfVar3[1] = in_register_00010294 * in_register_000102a0;
    pfVar3[2] = in_register_00010298 * in_register_000102a0;
    pfVar3[3] = in_vr41 * in_register_000102a0;
    local_268 = CONCAT44((int)((ulonglong)local_268 >> 0x20),(float)dVar34);
    *(undefined8 *)(iVar7 + 0x200) = local_270;
    *(undefined8 *)(iVar7 + 0x208) = local_268;
    in_register_00010284 = in_register_000102a0;
    in_register_00010288 = in_register_000102a0;
    in_vr40 = in_register_000102a0;
    (**(code **)(*(int *)piVar6[0x1bb9] + 0x44))((int *)piVar6[0x1bb9],local_268,1);
    iVar7 = piVar6[0x1bb9];
    *(undefined8 *)(iVar7 + 0x200) = uVar17;
    *(undefined8 *)(iVar7 + 0x208) = local_288;
    in_register_00010280 = in_register_000102a0;
  }
  (**(code **)(*(int *)piVar6[0x1bb9] + 0x70))();
  if (((int *)piVar6[0x1bd2] != (int *)0x0) && (piVar6[0x1c82] != 0)) {
    (**(code **)(*(int *)piVar6[0x1bd2] + 0x70))();
  }
  func_0x82242450(piVar6[0x1bc0],piVar6[0x1bb9]);
  dVar35 = (double)*(float *)(piVar6[0x1bb9] + 0x210);
  iVar7 = (**(code **)(*piVar6 + 0x17c))(piVar6);
  if (iVar7 != 0) {
    dVar35 = -dVar35;
  }
  if (dVar35 != dVar39) {
    uVar19 = (ulonglong)*(uint *)(piVar6[0x1bb9] + 0x50);
    uVar26 = *(uint *)(piVar6[0x2fd] + 0x154);
    if ((((uVar19 != 0) && (-1 < (int)uVar26)) && ((int)uVar26 < *(int *)(piVar6[0x1bb9] + 0x78)))
       && (uVar19 = ((ulonglong)uVar26 + ((ulonglong)uVar26 & 0x3fffffff) * 4 & 0xfffffff) * 0x10 +
                    uVar19, (uVar19 & 0xffffffff) != 0)) {
      func_0x827a3bb8(uVar19,local_1a0);
      func_0x8279e418(-dVar35,local_230);
      func_0x82238ba0(local_230,local_1a0);
      func_0x827a3f78(uVar19,local_230);
    }
  }
  func_0x82d7fe78(piVar6,1);
  if (dVar35 != dVar39) {
    uVar19 = (ulonglong)*(uint *)(piVar6[0x1bb9] + 0x50);
    uVar26 = *(uint *)(piVar6[0x2fd] + 0x154);
    if (((uVar19 != 0) && (-1 < (int)uVar26)) &&
       (((int)uVar26 < *(int *)(piVar6[0x1bb9] + 0x78) &&
        (uVar19 = ((ulonglong)uVar26 + ((ulonglong)uVar26 & 0x3fffffff) * 4 & 0xfffffff) * 0x10 +
                  uVar19, (uVar19 & 0xffffffff) != 0)))) {
      func_0x827a3bb8(uVar19,local_1a0);
      func_0x8279e418(dVar35,local_230);
      func_0x82238ba0(local_230,local_1a0);
      func_0x827a3f78(uVar19,local_230);
    }
  }
  func_0x822458d0(piVar6[0x1bb9],*(undefined4 *)(piVar6[0x2fd] + 200),auStack_150);
  piVar18 = (int *)piVar6[0x2fd];
  auVar43 = altv207_13(in_vs32,in_vs42);
  iVar7 = *piVar18;
  auVar42 = altv207_13(in_vs32,in_vs41);
  pcVar1 = *(code **)(iVar7 + 8);
  pfVar3 = (float *)(in_r0 + (int)local_290 & 0xfffffff0);
  *pfVar3 = in_register_00010250 - in_register_00010260;
  pfVar3[1] = in_register_00010254 - in_register_00010264;
  pfVar3[2] = in_register_00010258 - in_register_00010268;
  pfVar3[3] = in_vr37 - in_vr38;
  local_288 = CONCAT44(local_288._0_4_,local_114);
  altv207_13(in_vs32,in_vs39);
  pfVar3 = (float *)(in_r0 + (int)local_250 & 0xfffffff0);
  *pfVar3 = in_register_00010230;
  pfVar3[1] = in_register_00010234;
  pfVar3[2] = in_register_00010238;
  pfVar3[3] = in_vr35;
  (*pcVar1)(piVar18,0xffffffffffffffff,iVar7,local_250,local_290,local_290,auStack_120,auStack_e0);
  altv207_13(in_vs40,auVar47);
  altv207_13(in_vs32,in_vs40);
  altv207_13(in_vs40,auVar48);
  auVar46 = altv207_13(in_vs40,auVar46);
  fVar116 = auVar125._0_4_;
  fVar113 = auVar125._4_4_;
  fVar109 = auVar125._8_4_;
  fVar105 = auVar125._12_4_;
  local_288 = CONCAT44(local_248._0_4_,(float)dVar39);
  auVar49 = altv207_13(auVar46,in_vs39);
  fVar80 = fVar116 * in_register_00010220 + fVar113 * fVar116 + fVar109 * in_register_00010210 +
           fVar105 * in_register_00010200;
  fVar81 = fVar116 * in_register_00010224 + fVar113 * fVar113 + fVar109 * in_register_00010214 +
           fVar105 * in_register_00010204;
  fVar82 = fVar116 * in_register_00010228 + fVar113 * fVar109 + fVar109 * in_register_00010218 +
           fVar105 * in_register_00010208;
  fVar83 = fVar116 * in_vr34 + fVar113 * fVar105 + fVar109 * in_vr33 + fVar105 * in_vr32;
  pfVar3 = (float *)((int)&local_270 + in_r0 & 0xfffffff0);
  *pfVar3 = fVar80;
  pfVar3[1] = fVar81;
  pfVar3[2] = fVar82;
  pfVar3[3] = fVar83;
  fVar84 = fVar81;
  fVar85 = fVar83;
  fVar86 = fVar81;
  fVar87 = fVar83;
  fVar88 = fVar80;
  fVar89 = fVar82;
  fVar90 = fVar80;
  fVar91 = fVar82;
  fVar92 = fVar83;
  fVar93 = fVar83;
  fVar94 = fVar83;
  fVar95 = fVar83;
  fVar96 = fVar82;
  fVar97 = fVar82;
  fVar98 = fVar82;
  fVar99 = fVar82;
  fVar100 = fVar81;
  fVar101 = fVar81;
  fVar102 = fVar81;
  fVar103 = fVar81;
  fVar104 = in_vr34;
  fVar106 = in_vr33;
  fVar107 = in_vr32;
  fVar108 = in_register_00010228;
  fVar110 = in_register_00010218;
  fVar111 = in_register_00010208;
  fVar112 = in_register_00010224;
  fVar114 = in_register_00010214;
  fVar115 = in_register_00010204;
  fVar64 = in_register_00010220;
  fVar59 = in_register_00010210;
  fVar65 = in_register_00010200;
  fVar117 = fVar109;
  fVar118 = in_register_00010208;
  fVar119 = fVar105;
  fVar120 = in_vr32;
  fVar60 = fVar116;
  fVar66 = in_register_00010200;
  fVar61 = fVar113;
  fVar67 = in_register_00010204;
  fVar121 = in_register_00010228;
  fVar122 = in_register_00010218;
  fVar123 = in_vr34;
  fVar124 = in_vr33;
  fVar62 = in_register_00010220;
  FUN_82c61948(piVar6);
  if ((double)*(float *)(piVar6[0x1bb9] + 0xb60) != dVar39) {
    dVar35 = (double)func_0x827a47f8((double)(float)((double)*(float *)(piVar6[0x1bb9] + 0xb60) +
                                                    (double)(float)piVar6[0xf6f]));
    piVar6[0xf6f] = (int)(float)dVar35;
    dVar35 = (double)func_0x827a47f8((double)(*(float *)(piVar6[0x1bb9] + 0xb60) +
                                             (float)piVar6[0x1a13]));
    piVar6[0x1a13] = (int)(float)dVar35;
  }
  func_0x822424c8(piVar6[0x1bb9],1,0);
  if ((piVar6[0x1bd2] != 0) && (piVar6[0x1c82] != 0)) {
    func_0x822424c8(piVar6[0x1bd2],1,0);
  }
  if (piVar6[0xfd1] != 0) {
    iVar7 = 0;
    uVar19 = (ulonglong)*(uint *)(piVar6[0x2fd] + 0xbc);
    if (0 < (int)*(uint *)(piVar6[0x2fd] + 0xbc)) {
      iVar8 = piVar6[0x1bca];
      iVar9 = 0;
      do {
        iVar10 = *(int *)(piVar6[0x1bb9] + 0x50);
        if (((iVar10 == 0) || (iVar7 < 0)) ||
           (iVar10 = iVar10 + iVar9, *(int *)(piVar6[0x1bb9] + 0x78) <= iVar7)) {
          iVar10 = 0;
        }
        iVar24 = piVar6[0x1bd2];
        if (((iVar24 == 0) || (*(int *)(iVar24 + 0x50) == 0)) ||
           ((iVar7 < 0 ||
            (iVar20 = *(int *)(iVar24 + 0x50) + iVar9, *(int *)(iVar24 + 0x78) <= iVar7)))) {
          iVar20 = 0;
        }
        iVar24 = *(int *)(iVar8 + 0x50);
        if (((iVar24 == 0) || (iVar7 < 0)) ||
           (iVar24 = iVar24 + iVar9, *(int *)(iVar8 + 0x78) <= iVar7)) {
          iVar24 = 0;
        }
        if ((iVar10 != 0) && (iVar24 != 0)) {
          *(undefined4 *)(iVar10 + 0x10) = *(undefined4 *)(iVar24 + 0x10);
          *(undefined4 *)(iVar10 + 0x18) = *(undefined4 *)(iVar24 + 0x18);
          if (iVar20 != 0) {
            *(undefined4 *)(iVar20 + 0x10) = *(undefined4 *)(iVar24 + 0x10);
            *(undefined4 *)(iVar20 + 0x18) = *(undefined4 *)(iVar24 + 0x18);
          }
        }
        iVar7 = iVar7 + 1;
        iVar9 = iVar9 + 0x50;
        uVar19 = uVar19 - 1;
      } while (uVar19 != 0);
    }
  }
  func_0x822489e8(piVar6[0x2fd]);
  if (piVar6[0x30d] != 0) {
    func_0x82238ee8();
  }
  piVar6[0x1ca6] = 1;
  (**(code **)(*piVar6 + 0x18))(piVar6);
  func_0x82b57118(piVar6);
  iVar7 = (**(code **)(*(int *)piVar6[0x2fd] + 4))((int *)piVar6[0x2fd],0xffffffffffffffff);
  if (piVar6[0x1090] == 0) {
    uVar17 = *(undefined8 *)(iVar7 + 0x30);
    local_288 = *(undefined8 *)(iVar7 + 0x38);
  }
  else {
    uVar17 = *(undefined8 *)(piVar6 + 0x108c);
    local_288 = *(undefined8 *)(piVar6 + 0x108e);
    piVar6[0x1090] = 0;
  }
  fVar68 = auVar126._12_4_;
  fVar71 = auVar126._8_4_;
  pfVar3 = (float *)(in_r0 + iVar7 & 0xfffffff0);
  *pfVar3 = fVar68;
  pfVar3[1] = fVar68;
  pfVar3[2] = fVar68;
  pfVar3[3] = fVar68;
  pfVar3 = (float *)(in_r0 + iVar7 + 0x10 & 0xfffffff0);
  *pfVar3 = fVar68;
  pfVar3[1] = fVar68;
  pfVar3[2] = fVar68;
  pfVar3[3] = fVar71;
  pfVar3 = (float *)(in_r0 + iVar7 + 0x20 & 0xfffffff0);
  *pfVar3 = fVar68;
  pfVar3[1] = fVar68;
  pfVar3[2] = fVar68;
  pfVar3[3] = fVar71;
  pfVar3 = (float *)(in_r0 + iVar7 + 0x30 & 0xfffffff0);
  *pfVar3 = fVar68;
  pfVar3[1] = fVar68;
  pfVar3[2] = fVar68;
  pfVar3[3] = fVar71;
  fVar69 = fVar68;
  fVar70 = fVar68;
  fVar72 = fVar68;
  fVar73 = fVar68;
  fVar74 = fVar68;
  fVar75 = fVar71;
  fVar76 = fVar68;
  fVar77 = fVar68;
  fVar78 = fVar68;
  fVar79 = fVar68;
  func_0x8279e7c8(uVar40,iVar7,iVar7);
  func_0x8279e778((double)(float)piVar6[0xf6f],iVar7,iVar7);
  local_290[1] = (float)uVar17;
  local_290[0] = (float)((ulonglong)uVar17 >> 0x20);
  *(float *)(iVar7 + 0x34) = local_290[1];
  *(float *)(iVar7 + 0x30) = local_290[0];
  *(float *)(iVar7 + 0x38) = local_288._0_4_;
  iVar7 = (**(code **)(*(int *)piVar6[0x2fd] + 8))((int *)piVar6[0x2fd],0xffffffffffffffff);
  auVar45 = altv207_13(auVar46,in_vs59);
  altv207_13(auVar46,auVar49);
  auVar44 = altv207_13(auVar46,in_vs61);
  altv207_13(auVar46,in_vs60);
  pfVar3 = (float *)(in_r0 + iVar7 & 0xfffffff0);
  *pfVar3 = fVar63;
  pfVar3[1] = in_register_000102a4;
  pfVar3[2] = in_register_000102a8;
  pfVar3[3] = in_vr42;
  puVar13 = (undefined4 *)(iVar7 + 0x30U & 0xfffffff0);
  *puVar13 = in_register_000102b0;
  puVar13[1] = in_register_000102b4;
  puVar13[2] = in_register_000102b8;
  puVar13[3] = in_vr43;
  pfVar3 = (float *)(iVar7 + 0x10U & 0xfffffff0);
  *pfVar3 = in_register_00010290;
  pfVar3[1] = in_register_00010294;
  pfVar3[2] = in_register_00010298;
  pfVar3[3] = in_vr41;
  pfVar3 = (float *)(iVar7 + 0x20U & 0xfffffff0);
  *pfVar3 = in_register_00010280;
  pfVar3[1] = in_register_00010284;
  pfVar3[2] = in_register_00010288;
  pfVar3[3] = in_vr40;
  if ((piVar6[0x1a0b] != 0) && (piVar6[0x1a1b] != 3)) {
    piVar18 = (int *)piVar6[0x2fd];
    iVar7 = (**(code **)(*piVar18 + 4))(piVar18,piVar18[0x55]);
    uVar17 = *(undefined8 *)(iVar7 + 0x30);
    local_288 = *(undefined8 *)(iVar7 + 0x38);
    func_0x827a47f8((double)((float)piVar6[0x1a13] - (float)piVar6[0xf6f]));
    *(float *)(iVar7 + 0x30) = (float)dVar39;
    *(float *)(iVar7 + 0x34) = (float)dVar39;
    *(float *)(iVar7 + 0x38) = (float)dVar39;
    func_0x8279e778(iVar7,iVar7);
    local_290[0] = (float)((ulonglong)uVar17 >> 0x20);
    local_290[1] = (float)uVar17;
    *(float *)(iVar7 + 0x30) = local_290[0];
    *(float *)(iVar7 + 0x34) = local_290[1];
    *(float *)(iVar7 + 0x38) = local_288._0_4_;
  }
  iVar7 = (**(code **)(*(int *)piVar6[0x2fe] + 4))((int *)piVar6[0x2fe],0xffffffffffffffff);
  fVar50 = auVar126._12_4_;
  fVar54 = auVar126._8_4_;
  uVar17 = *(undefined8 *)(iVar7 + 0x30);
  local_288 = *(undefined8 *)(iVar7 + 0x38);
  pfVar3 = (float *)(in_r0 + iVar7 & 0xfffffff0);
  *pfVar3 = fVar50;
  pfVar3[1] = fVar50;
  pfVar3[2] = fVar50;
  pfVar3[3] = fVar50;
  pfVar3 = (float *)(in_r0 + iVar7 + 0x10 & 0xfffffff0);
  *pfVar3 = fVar50;
  pfVar3[1] = fVar50;
  pfVar3[2] = fVar50;
  pfVar3[3] = fVar54;
  pfVar3 = (float *)(in_r0 + iVar7 + 0x20 & 0xfffffff0);
  *pfVar3 = fVar50;
  pfVar3[1] = fVar50;
  pfVar3[2] = fVar50;
  pfVar3[3] = fVar54;
  pfVar3 = (float *)(in_r0 + iVar7 + 0x30 & 0xfffffff0);
  *pfVar3 = fVar50;
  pfVar3[1] = fVar50;
  pfVar3[2] = fVar50;
  pfVar3[3] = fVar54;
  fVar51 = fVar50;
  fVar52 = fVar50;
  fVar53 = fVar50;
  fVar55 = fVar50;
  fVar56 = fVar50;
  fVar57 = fVar50;
  fVar58 = fVar50;
  func_0x8279e7c8(uVar40,iVar7,iVar7);
  func_0x8279e778((double)(float)piVar6[0xf6f],iVar7,iVar7);
  local_290[0] = (float)((ulonglong)uVar17 >> 0x20);
  local_290[1] = (float)uVar17;
  *(float *)(iVar7 + 0x38) = local_288._0_4_;
  *(float *)(iVar7 + 0x30) = local_290[0];
  *(float *)(iVar7 + 0x34) = local_290[1];
  iVar7 = (**(code **)(*(int *)piVar6[0x2fe] + 8))((int *)piVar6[0x2fe],0xffffffffffffffff);
  auVar41 = altv207_13(auVar46,auVar49);
  altv207_13(auVar46,in_vs60);
  altv207_13(auVar46,in_vs59);
  auVar126 = altv207_13(auVar46,in_vs61);
  pfVar3 = (float *)(iVar7 + 0x30U & 0xfffffff0);
  *pfVar3 = in_register_00010200;
  pfVar3[1] = in_register_00010204;
  pfVar3[2] = in_register_00010208;
  pfVar3[3] = in_vr32;
  pfVar3 = (float *)(in_r0 + iVar7 & 0xfffffff0);
  *pfVar3 = in_register_00010230;
  pfVar3[1] = in_register_00010234;
  pfVar3[2] = in_register_00010238;
  pfVar3[3] = in_vr35;
  pfVar3 = (float *)(iVar7 + 0x10U & 0xfffffff0);
  *pfVar3 = in_register_00010220;
  pfVar3[1] = in_register_00010224;
  pfVar3[2] = in_register_00010228;
  pfVar3[3] = in_vr34;
  pfVar3 = (float *)(iVar7 + 0x20U & 0xfffffff0);
  *pfVar3 = in_register_00010210;
  pfVar3[1] = in_register_00010214;
  pfVar3[2] = in_register_00010218;
  pfVar3[3] = in_vr33;
  if ((piVar6[0x1a0b] != 0) && (piVar6[0x1a1b] != 3)) {
    piVar18 = (int *)piVar6[0x2fe];
    iVar7 = (**(code **)(*piVar18 + 4))(piVar18,piVar18[0x55]);
    uVar17 = *(undefined8 *)(iVar7 + 0x30);
    local_288 = *(undefined8 *)(iVar7 + 0x38);
    func_0x827a47f8((double)((float)piVar6[0x1a13] - (float)piVar6[0xf6f]));
    *(float *)(iVar7 + 0x30) = (float)dVar39;
    *(float *)(iVar7 + 0x34) = (float)dVar39;
    *(float *)(iVar7 + 0x38) = (float)dVar39;
    func_0x8279e778(iVar7,iVar7);
    local_290[0] = (float)((ulonglong)uVar17 >> 0x20);
    local_290[1] = (float)uVar17;
    *(float *)(iVar7 + 0x30) = local_290[0];
    *(float *)(iVar7 + 0x34) = local_290[1];
    *(float *)(iVar7 + 0x38) = local_288._0_4_;
  }
  uVar17 = (**(code **)(*(int *)piVar6[0x2fe] + 4))((int *)piVar6[0x2fe],0);
  iVar7 = (**(code **)(*(int *)piVar6[0x2fd] + 4))((int *)piVar6[0x2fd],0);
  uVar19 = 8;
  puVar21 = &uStack_238;
  puVar25 = (undefined8 *)(iVar7 + -8);
  lVar32 = 8;
  do {
    puVar25 = puVar25 + 1;
    puVar21 = puVar21 + 1;
    *puVar21 = *puVar25;
    lVar32 = lVar32 + -1;
  } while (lVar32 != 0);
  iVar7 = (**(code **)(*(int *)piVar6[0x2fe] + 4))((int *)piVar6[0x2fe],0);
  puVar21 = (undefined8 *)&local_1a8;
  lVar32 = 8;
  puVar25 = (undefined8 *)(iVar7 + -8);
  do {
    puVar25 = puVar25 + 1;
    puVar21 = puVar21 + 1;
    *puVar21 = *puVar25;
    lVar32 = lVar32 + -1;
  } while (lVar32 != 0);
  dVar35 = (double)FUN_82efda48((double)local_210,(double)local_208);
  dVar36 = (double)(float)dVar35;
  dVar35 = (double)FUN_82efda48((double)local_180,(double)local_178);
  func_0x827a47f8((double)(float)(dVar36 - (double)(float)dVar35));
  func_0x8279e778(uVar17,uVar17);
  *(int *)(piVar6[0x2fd] + 0xd0) = piVar6[0x1a35];
  (**(code **)(*(int *)piVar6[0x2fd] + 0x10))();
  if ((int *)piVar6[0x2fe] != (int *)0x0) {
    (**(code **)(*(int *)piVar6[0x2fe] + 0x10))();
  }
  func_0x82d76ba0(piVar6);
  iVar7 = piVar6[0x1bb4];
  bVar4 = false;
  uVar17 = 0;
  if (iVar7 != 0) {
    dVar35 = (double)*(float *)(iVar7 + 0xc);
    if ((((piVar6[0xe6e] == 0) || (sVar11 = *(short *)(piVar6 + 0x158f), sVar11 == 4)) ||
        (sVar11 == 0xb)) || (((sVar11 == 0xc || (sVar11 == 0xd)) || (sVar11 == 0xe)))) {
      if (dVar35 < dVar34) {
        dVar35 = (double)(float)(dVar35 + 0.0033333334140479565);
      }
    }
    else if (dVar39 < dVar35) {
      dVar35 = (double)(float)(dVar35 - 0.0625);
    }
    dVar36 = dVar39;
    if ((dVar39 <= dVar35) && (dVar36 = dVar35, dVar34 < dVar35)) {
      dVar36 = dVar34;
    }
    *(float *)(iVar7 + 0xc) = (float)dVar36;
  }
  if (piVar6[0xe70] != 0) {
    piVar6[0xe70] = 0;
  }
  if (piVar6[0x1bb3] == 0) {
LAB_82c9cc30:
    if ((((piVar6[0xe65] == 0) || (piVar6[0x1054] != 0)) ||
        ((iVar7 = func_0x82b44780(DAT_83574a08), iVar7 != 0 ||
         ((iVar7 = func_0x82b446c0(DAT_83574a08), iVar7 != 0 || (piVar6[0xe7b] != 0)))))) ||
       (DAT_83541ebc != '\0')) goto LAB_82c9cde0;
    piVar18 = piVar6 + 0x1860;
    local_1e0 = (float)dVar39;
    local_1d4 = (float)dVar39;
    local_1f0 = 0;
    local_1ec = 0;
    local_1e8 = 0;
    local_1e4 = 0xffffffff;
    local_1dc = 0;
    local_1d8 = 0;
    local_1d0 = 8;
    local_1cc = 1;
    local_1c8 = 0;
    local_1c4 = 0xffffffff;
    local_1c0 = 0;
    local_1bc = 0;
    local_1b8 = 0;
    local_1b4 = 0xffffffff;
    local_1b0 = 0xffffffff;
    local_1ac = 0xffffffff;
    local_1a8 = 0;
    local_1a4 = 0;
    cVar12 = func_0x82904660(piVar18);
    if (cVar12 == '\0') {
      piVar18 = (int *)(piVar6[0x1bb9] + 0x330);
    }
    FUN_82efcac0(&local_1f0,piVar18,0x50);
    iVar7 = func_0x822c1278(piVar6,&local_1f0);
    if (((((iVar7 != 0) && (*(short *)(iVar7 + 2) == 5)) || (iVar8 = piVar6[0x1bb4], iVar8 == 0)) ||
        ((iVar7 != 0 &&
         ((((*(short *)(iVar7 + 4) == 10 && (*(int *)(piVar6[0x1bb9] + 0x580) == 0)) &&
           (*(int *)(piVar6[0x1bb9] + 0x57c) == 0)) ||
          (((sVar11 = *(short *)(iVar7 + 2), sVar11 == 8 || (sVar11 == 9)) ||
           ((sVar11 == 6 || ((sVar11 == 7 || (sVar11 == 0xe)))))))))))) ||
       ((piVar6[0xe6e] != 0 ||
        ((((sVar11 = *(short *)(piVar6 + 0x158f), sVar11 == 4 || (sVar11 == 0xb)) || (sVar11 == 0xc)
          ) || ((sVar11 == 0xd || (sVar11 == 0xe)))))))) goto LAB_82c9cde0;
LAB_82c9cdfc:
    func_0x82c0b958(iVar8,uVar17);
  }
  else {
    func_0x82c5fdf8(piVar6);
    if ((((*(int *)(piVar6[0x1bb3] + 0x150) != 0) &&
         (iVar7 = (**(code **)(*piVar6 + 0xbc))(piVar6), -1 < iVar7)) && (iVar7 < 10)) &&
       ((iVar7 = *(int *)((iVar7 + 0x5f) * 4 + DAT_83574a08), iVar7 != 0 &&
        (iVar7 = func_0x82c1ea20((ulonglong)*(uint *)(iVar7 + 0x6ee4) + 0x294), iVar7 != 0)))) {
      func_0x82c00b38(piVar6[0x1bb3],0);
    }
    func_0x82c0bd08(piVar6[0x1bb3],uVar15,local_278,local_270,local_268);
    func_0x82c8fb50(piVar6);
    iVar7 = func_0x82ba5340(piVar6);
    if ((iVar7 != 0) && (*(int *)(piVar6[0x1bb3] + 0x150) != 0)) {
      bVar4 = true;
      uVar17 = 1;
    }
    if ((piVar6[0xe65] == 0) ||
       (((iVar7 = piVar6[0x1bb9], *(int *)(iVar7 + 0x580) == 0 && (*(int *)(iVar7 + 0x57c) == 0)) &&
        (*(int *)(iVar7 + 0x588) == 0)))) {
      if (!bVar4) goto LAB_82c9cc18;
    }
    else {
      bVar4 = false;
      uVar17 = 2;
LAB_82c9cc18:
      if (piVar6[0xe67] == 0) {
        uVar17 = 2;
      }
      if (!bVar4) goto LAB_82c9cc30;
    }
LAB_82c9cde0:
    iVar8 = piVar6[0x1bb4];
    if ((iVar8 != 0) && (dVar39 < (double)*(float *)(iVar8 + 8))) {
      uVar17 = 1;
      goto LAB_82c9cdfc;
    }
  }
  if (piVar6[0x1bb5] != 0) {
    iVar7 = func_0x82b96990(piVar6);
    if ((iVar7 == 0) || (bVar4)) {
LAB_82c9ce64:
      iVar7 = piVar6[0x1bb5];
      if ((double)*(float *)(iVar7 + 8) <= dVar39) goto LAB_82c9ce7c;
      uVar15 = 1;
    }
    else {
      iVar7 = func_0x822c2840(piVar6);
      if ((iVar7 == 0) || (*(short *)(iVar7 + 2) != 0x10)) {
        if (piVar6[0xeb0] == 0) goto LAB_82c9ce64;
        iVar7 = piVar6[0x1bb5];
        uVar15 = 0;
      }
      else {
        iVar7 = piVar6[0x1bb5];
        uVar15 = 0;
      }
    }
    func_0x82c0bb70(iVar7,uVar15);
  }
LAB_82c9ce7c:
  if (piVar6[0x1085] == 0) {
    if (piVar6[0x1084] != 0) {
      sVar11 = func_0x82c5d490(piVar6);
      if ((((sVar11 == 4) || (sVar11 == 0xb)) || (sVar11 == 0xc)) ||
         ((sVar11 == 0xd || (sVar11 == 0xe)))) {
        piVar18 = (int *)piVar6[0x2fd];
        iVar7 = piVar18[0x5a];
      }
      else {
        piVar18 = (int *)piVar6[0x2fd];
        iVar7 = 0;
      }
      iVar7 = (**(code **)(*piVar18 + 8))(piVar18,iVar7);
      *(undefined8 *)(piVar6 + 0x1080) = *(undefined8 *)(iVar7 + 0x30);
      *(undefined8 *)(piVar6 + 0x1082) = *(undefined8 *)(iVar7 + 0x38);
      goto LAB_82c9d0fc;
    }
  }
  else {
    iVar7 = piVar6[0x2fd];
    sVar11 = func_0x82c5d490(piVar6);
    if (((sVar11 == 4) || (sVar11 == 0xb)) ||
       ((sVar11 == 0xc || ((sVar11 == 0xd || (sVar11 == 0xe)))))) {
      piVar18 = (int *)piVar6[0x2fd];
      iVar8 = piVar18[0x5a];
    }
    else {
      piVar18 = (int *)piVar6[0x2fd];
      iVar8 = 0;
    }
    iVar8 = (**(code **)(*piVar18 + 8))(piVar18,iVar8);
    local_268 = *(undefined8 *)(iVar8 + 0x38);
    if (piVar6[0x1084] == 0) {
      sVar11 = func_0x82c5d490(piVar6);
      if ((((sVar11 == 4) || (sVar11 == 0xb)) || (sVar11 == 0xc)) ||
         ((sVar11 == 0xd || (sVar11 == 0xe)))) {
        uVar15 = *(undefined8 *)(piVar6 + 0x1082);
        auVar49 = altv207_13(auVar126,in_vs39);
        in_vs62 = altv300_21(auVar126,in_vs36);
        local_278._4_4_ = (undefined4)uVar15;
        in_vs60 = altv207_13(auVar126,auVar44);
        fVar117 = fVar60 - auVar125._0_4_;
        fVar118 = fVar66 - auVar125._4_4_;
        fVar119 = fVar61 - auVar125._8_4_;
        fVar120 = fVar67 - auVar125._12_4_;
        pfVar3 = (float *)((uint)(local_280 + in_r0) & 0xfffffff0);
        *pfVar3 = fVar117;
        pfVar3[1] = fVar118;
        pfVar3[2] = fVar119;
        pfVar3[3] = fVar120;
        auVar48 = altv207_13(auVar126,auVar42);
        fVar112 = fVar64 * fVar62;
        fVar113 = fVar116 * fVar62;
        fVar114 = fVar59 * fVar62;
        fVar115 = fVar65 * fVar62;
        pfVar3 = (float *)((int)local_290 + in_r0 & 0xfffffff0);
        *pfVar3 = fVar112;
        pfVar3[1] = fVar113;
        pfVar3[2] = fVar114;
        pfVar3[3] = fVar115;
        fVar121 = fVar62;
        fVar122 = fVar62;
        fVar123 = fVar62;
        fVar124 = fVar62;
      }
      else {
        uVar15 = *(undefined8 *)(piVar6 + 0x1082);
        local_278._4_4_ = (undefined4)uVar15;
        altv207_13(auVar126,in_vs39);
        altv300_21(auVar126,in_vs36);
        altv207_13(auVar126,auVar44);
        fVar96 = fVar100 - fVar108;
        fVar97 = fVar101 - fVar109;
        fVar98 = fVar102 - fVar110;
        fVar99 = fVar103 - fVar111;
        pfVar3 = (float *)((uint)(local_280 + in_r0) & 0xfffffff0);
        *pfVar3 = fVar96;
        pfVar3[1] = fVar97;
        pfVar3[2] = fVar98;
        pfVar3[3] = fVar99;
        altv207_13(auVar126,auVar42);
        fVar88 = fVar92 * fVar104;
        fVar89 = fVar93 * fVar104;
        fVar90 = fVar94 * fVar104;
        fVar91 = fVar95 * fVar104;
        pfVar3 = (float *)((int)local_290 + in_r0 & 0xfffffff0);
        *pfVar3 = fVar88;
        pfVar3[1] = fVar89;
        pfVar3[2] = fVar90;
        pfVar3[3] = fVar91;
      }
      local_288 = CONCAT44(local_288._0_4_,local_278._4_4_);
      altv207_13(auVar126,auVar49);
      uVar22 = *(undefined4 *)(iVar7 + 0xfc);
      altv207_13(auVar126,auVar45);
      fVar76 = fVar84 + fVar80;
      fVar77 = fVar85 + fVar81;
      fVar78 = fVar86 + fVar82;
      fVar79 = fVar87 + fVar83;
      pfVar3 = (float *)((uint)(local_280 + in_r0) & 0xfffffff0);
      *pfVar3 = fVar76;
      pfVar3[1] = fVar77;
      pfVar3[2] = fVar78;
      pfVar3[3] = fVar79;
      local_278 = CONCAT44((int)((ulonglong)uVar15 >> 0x20),uVar22);
      altv207_13(auVar126,auVar44);
      pfVar3 = (float *)(in_r0 + iVar7 + 0xf0 & 0xfffffff0);
      *pfVar3 = fVar72;
      pfVar3[1] = fVar73;
      pfVar3[2] = fVar74;
      pfVar3[3] = fVar75;
      local_268 = local_288;
    }
    else {
      *(undefined8 *)(piVar6 + 0x1080) = local_270;
      *(undefined8 *)(piVar6 + 0x1082) = local_268;
LAB_82c9d0fc:
      piVar6[0x1081] = (int)(float)dVar39;
      piVar6[0x1084] = 0;
    }
  }
  piVar18 = (int *)piVar6[0x2fd];
  dVar35 = (double)*(float *)(piVar6[0x1bb9] + 0x1c0);
  iVar7 = piVar18[0x60];
  iVar8 = piVar18[0x61];
  iVar9 = (**(code **)(*piVar18 + 8))(piVar18,piVar18[0x55]);
  local_248 = *(undefined8 *)(iVar9 + 0x38);
  iVar7 = (**(code **)(*(int *)piVar6[0x2fd] + 8))((int *)piVar6[0x2fd],iVar7);
  uVar15 = *(undefined8 *)(iVar7 + 0x30);
  local_268 = *(undefined8 *)(iVar7 + 0x38);
  piVar18 = (int *)piVar6[0x2fd];
  pfVar3 = (float *)((int)local_250 + in_r0 & 0xfffffff0);
  fVar59 = *pfVar3;
  fVar60 = pfVar3[1];
  fVar61 = pfVar3[2];
  fVar62 = pfVar3[3];
  pcVar1 = *(code **)(*piVar18 + 8);
  altv207_13(auVar126,auVar43);
  fVar64 = fVar68 - fVar59;
  fVar65 = fVar69 - fVar60;
  fVar66 = fVar70 - fVar61;
  fVar67 = fVar71 - fVar62;
  pfVar3 = (float *)((uint)(local_280 + in_r0) & 0xfffffff0);
  *pfVar3 = fVar64;
  pfVar3[1] = fVar65;
  pfVar3[2] = fVar66;
  pfVar3[3] = fVar67;
  local_278._4_4_ = local_268._4_4_;
  altv207_13(auVar126,auVar49);
  puVar13 = (undefined4 *)(in_r0 + (int)&local_270 & 0xfffffff0);
  *puVar13 = in_register_000102b0;
  puVar13[1] = in_register_000102b4;
  puVar13[2] = in_register_000102b8;
  puVar13[3] = in_vr43;
  local_228 = local_268;
  iVar7 = (*pcVar1)(piVar18,iVar8,&local_270,&local_270);
  uVar17 = *(undefined8 *)(iVar7 + 0x30);
  local_288 = *(undefined8 *)(iVar7 + 0x38);
  iVar7 = piVar6[0xfd2];
  auVar46 = altv207_13(auVar126,auVar43);
  fVar59 = fVar63 - fVar59;
  fVar60 = in_register_000102a4 - fVar60;
  fVar61 = in_register_000102a8 - fVar61;
  fVar62 = in_vr42 - fVar62;
  pfVar3 = (float *)((uint)(local_280 + in_r0) & 0xfffffff0);
  *pfVar3 = fVar59;
  pfVar3[1] = fVar60;
  pfVar3[2] = fVar61;
  pfVar3[3] = fVar62;
  local_278 = CONCAT44(local_278._0_4_,local_288._4_4_);
  altv207_13(auVar126,auVar46);
  pfVar3 = (float *)((int)local_290 + in_r0 & 0xfffffff0);
  *pfVar3 = in_register_00010280;
  pfVar3[1] = in_register_00010284;
  pfVar3[2] = in_register_00010288;
  pfVar3[3] = in_vr40;
  local_218 = local_288;
  if (((iVar7 == 0) && (iVar7 = *(int *)(piVar6[0x1bb9] + 0x560), iVar7 != -1)) && (dVar35 < dVar34)
     ) {
    iVar8 = piVar6[0x2fd];
    dVar35 = (double)func_0x82efefa8(dVar35,0x4024000000000000);
    in_vs39 = altv207_13(auVar126,auVar49);
    uVar22 = *(undefined4 *)(iVar8 + 0xfc);
    local_278 = (&local_228)[iVar7 * 2];
    local_240 = (float)(dVar34 - (double)(float)dVar35);
    auVar43 = altv207_13(auVar41,in_vs62);
    auVar47 = altv207_13(auVar126,in_vs39);
    auVar42 = altv300_21(auVar126,auVar46);
    pfVar3 = (float *)((uint)(local_280 + in_r0) & 0xfffffff0);
    *pfVar3 = in_register_00010230 - fVar51;
    pfVar3[1] = in_register_00010234 - fVar52;
    pfVar3[2] = in_register_00010238 - fVar53;
    pfVar3[3] = in_vr35 - fVar54;
    altv207_13(auVar126,auVar43);
    auVar49 = altv300_21(auVar126,auVar42);
    pfVar3 = (float *)((uint)(local_280 + in_r0) & 0xfffffff0);
    *pfVar3 = in_register_00010210 * fVar50;
    pfVar3[1] = in_register_00010214 * fVar50;
    pfVar3[2] = in_register_00010218 * fVar50;
    pfVar3[3] = in_vr33 * fVar50;
    fVar116 = auVar125._0_4_;
    in_vs61 = altv207_13(auVar126,auVar47);
    pfVar3 = (float *)((uint)(local_230 + in_r0) & 0xfffffff0);
    *pfVar3 = fVar121 * fVar116;
    pfVar3[1] = fVar122 * fVar116;
    pfVar3[2] = fVar123 * fVar116;
    pfVar3[3] = fVar124 * fVar116;
    local_228 = CONCAT44(local_228._0_4_,local_278._4_4_);
    altv207_13(auVar126,auVar44);
    pfVar3 = (float *)((int)local_250 + in_r0 & 0xfffffff0);
    *pfVar3 = fVar55 + fVar117;
    pfVar3[1] = fVar56 + fVar118;
    pfVar3[2] = fVar57 + fVar119;
    pfVar3[3] = fVar58 + fVar120;
    local_248 = CONCAT44(local_228._0_4_,uVar22);
    auVar47 = altv207_13(auVar126,in_vs61);
    pfVar3 = (float *)(in_r0 + iVar8 + 0xf0 & 0xfffffff0);
    *pfVar3 = fVar112;
    pfVar3[1] = fVar113;
    pfVar3[2] = fVar114;
    pfVar3[3] = fVar115;
    piVar6[0x1085] = 0;
    piVar6[0x1087] = 0;
    piVar6[0x1088] = 0;
  }
  pcVar1 = *(code **)(*piVar6 + 0x18c);
  *(undefined8 *)(piVar6 + 0xfaa) = local_268;
  *(undefined8 *)(piVar6 + 0xfa8) = uVar15;
  *(undefined8 *)(piVar6 + 0xfac) = uVar17;
  *(undefined8 *)(piVar6 + 0xfae) = local_288;
  (*pcVar1)((double)DAT_8333a130,piVar6);
  piVar18 = (int *)piVar6[0x2fd];
  iVar7 = (**(code **)(*piVar18 + 4))(piVar18,0xffffffffffffffff);
  auVar125 = altv207_13(auVar126,in_vs60);
  piVar27 = (int *)piVar6[0x2fd];
  uVar15 = *(undefined8 *)(iVar7 + 0x30);
  local_268 = *(undefined8 *)(iVar7 + 0x38);
  pcVar1 = *(code **)(*piVar27 + 8);
  altv207_13(auVar126,in_vs39);
  pfVar3 = (float *)(in_r0 + (int)local_250 & 0xfffffff0);
  *pfVar3 = fVar104 + fVar108;
  pfVar3[1] = fVar105 + fVar109;
  pfVar3[2] = fVar106 + fVar110;
  pfVar3[3] = fVar107 + fVar111;
  local_248 = CONCAT44(local_248._0_4_,local_268._4_4_);
  altv207_13(auVar126,auVar46);
  pfVar3 = (float *)(in_r0 + (int)&local_270 & 0xfffffff0);
  *pfVar3 = fVar100;
  pfVar3[1] = fVar101;
  pfVar3[2] = fVar102;
  pfVar3[3] = fVar103;
  iVar8 = (*pcVar1)(piVar27,0xffffffffffffffff,local_250,&local_270,&local_270,pcVar1,local_268,
                    local_250);
  altv207_13(auVar126,auVar49);
  altv207_13(auVar126,in_vs61);
  altv207_13(auVar49,auVar47);
  altv207_13(auVar49,auVar48);
  pfVar3 = (float *)(in_r0 + iVar8 & 0xfffffff0);
  *pfVar3 = fVar96;
  pfVar3[1] = fVar97;
  pfVar3[2] = fVar98;
  pfVar3[3] = fVar99;
  pfVar3 = (float *)(iVar8 + 0x20U & 0xfffffff0);
  *pfVar3 = fVar84;
  pfVar3[1] = fVar85;
  pfVar3[2] = fVar86;
  pfVar3[3] = fVar87;
  pfVar3 = (float *)(iVar8 + 0x10U & 0xfffffff0);
  *pfVar3 = fVar88;
  pfVar3[1] = fVar89;
  pfVar3[2] = fVar90;
  pfVar3[3] = fVar91;
  pfVar3 = (float *)(iVar8 + 0x30U & 0xfffffff0);
  *pfVar3 = fVar92;
  pfVar3[1] = fVar93;
  pfVar3[2] = fVar94;
  pfVar3[3] = fVar95;
  iVar8 = (**(code **)(*(int *)piVar6[0x2fd] + 8))((int *)piVar6[0x2fd],0xffffffffffffffff);
  local_270._0_4_ = (undefined4)((ulonglong)uVar15 >> 0x20);
  local_270._4_4_ = (undefined4)uVar15;
  *(undefined4 *)(iVar8 + 0x30) = local_270._0_4_;
  *(undefined4 *)(iVar8 + 0x34) = local_270._4_4_;
  *(undefined4 *)(iVar8 + 0x38) = local_268._0_4_;
  if ((piVar6[0x1085] == 0) || (piVar6[0x1087] == 0)) {
    *(undefined4 *)(iVar7 + 0x30) = local_270._0_4_;
    *(undefined4 *)(iVar7 + 0x34) = local_270._4_4_;
    *(undefined4 *)(iVar7 + 0x38) = local_268._0_4_;
  }
  *(undefined8 *)(piVar6 + 0x108c) = uVar15;
  *(undefined8 *)(piVar6 + 0x108e) = local_268;
  func_0x82756648(piVar6[0x2fd],piVar18 + 0x3c);
  if (piVar6[0x1088] != 0) {
    piVar6[0x1087] = piVar6[0x1088];
    piVar6[0x1088] = 0;
  }
  func_0x822489e8(piVar6[0x2fd]);
  (**(code **)(*(int *)piVar6[0x2fd] + 4))((int *)piVar6[0x2fd],0xffffffffffffffff);
  iVar7 = (**(code **)(*piVar6 + 4))(piVar6,0xffffffffffffffff);
  altv207_13(auVar126,in_vs61);
  altv207_13(in_vs61,auVar47);
  altv207_13(in_vs61,auVar48);
  altv207_13(in_vs61,auVar125);
  pfVar3 = (float *)(iVar7 + 0x20U & 0xfffffff0);
  *pfVar3 = fVar72;
  pfVar3[1] = fVar73;
  pfVar3[2] = fVar74;
  pfVar3[3] = fVar75;
  pfVar3 = (float *)(in_r0 + iVar7 & 0xfffffff0);
  *pfVar3 = fVar80;
  pfVar3[1] = fVar81;
  pfVar3[2] = fVar82;
  pfVar3[3] = fVar83;
  pfVar3 = (float *)(iVar7 + 0x30U & 0xfffffff0);
  *pfVar3 = fVar68;
  pfVar3[1] = fVar69;
  pfVar3[2] = fVar70;
  pfVar3[3] = fVar71;
  pfVar3 = (float *)(iVar7 + 0x10U & 0xfffffff0);
  *pfVar3 = fVar76;
  pfVar3[1] = fVar77;
  pfVar3[2] = fVar78;
  pfVar3[3] = fVar79;
  (**(code **)(*(int *)piVar6[0x2fd] + 8))((int *)piVar6[0x2fd],0xffffffffffffffff);
  iVar7 = (**(code **)(*piVar6 + 8))(piVar6,0xffffffffffffffff);
  altv207_13(auVar126,in_vs61);
  altv207_13(in_vs61,auVar47);
  altv207_13(in_vs61,auVar48);
  altv207_13(in_vs61,auVar125);
  pfVar3 = (float *)(iVar7 + 0x20U & 0xfffffff0);
  *pfVar3 = fVar63;
  pfVar3[1] = in_register_000102a4;
  pfVar3[2] = in_register_000102a8;
  pfVar3[3] = in_vr42;
  pfVar3 = (float *)(iVar7 + 0x30U & 0xfffffff0);
  *pfVar3 = fVar59;
  pfVar3[1] = fVar60;
  pfVar3[2] = fVar61;
  pfVar3[3] = fVar62;
  pfVar3 = (float *)(in_r0 + iVar7 & 0xfffffff0);
  *pfVar3 = fVar64;
  pfVar3[1] = fVar65;
  pfVar3[2] = fVar66;
  pfVar3[3] = fVar67;
  puVar13 = (undefined4 *)(iVar7 + 0x10U & 0xfffffff0);
  *puVar13 = in_register_000102b0;
  puVar13[1] = in_register_000102b4;
  puVar13[2] = in_register_000102b8;
  puVar13[3] = in_vr43;
  if ((piVar6[0xfc1] != 0) && (piVar6[0xfc1] != 1)) {
    if ((piVar6[0xfc4] & 0x80000000U) != 0) {
      piVar6[0x14] = piVar6[0xfc8];
      piVar6[0x15] = piVar6[0xfc9];
      piVar6[0x16] = piVar6[0xfca];
      *(undefined8 *)(piVar6 + 0x108e) = *(undefined8 *)(piVar6 + 0xfca);
      *(undefined8 *)(piVar6 + 0x108c) = *(undefined8 *)(piVar6 + 0xfc8);
      if (piVar6[0x1085] != 0) {
        piVar6[0x1084] = 1;
      }
      piVar6[0xfc4] = piVar6[0xfc4] & 0x7fffffff;
    }
    if ((piVar6[0xfc4] & 0x40000000U) != 0) {
      piVar6[0xf6f] = piVar6[0xfcc];
      piVar6[0xfc4] = piVar6[0xfc4] & 0xbfffffff;
    }
  }
  if ((piVar6 == (int *)0xffffa9c2) ||
     (((*(short *)((int)piVar6 + 0x5642) != 4 && (*(short *)((int)piVar6 + 0x5642) != 0x195)) &&
      ((piVar6 == (int *)0xffffa9c2 ||
       ((*(short *)((int)piVar6 + 0x5642) != 0xd &&
        ((piVar6 == (int *)0xffffa9c2 || (*(short *)((int)piVar6 + 0x5642) != 0xe)))))))))) {
    if (((piVar6[0xf41] == 0) && (piVar6[0xf42] == 0)) &&
       ((piVar6 == (int *)0xffffa9c2 ||
        ((*(short *)(piVar6 + 0x1590) != 5 &&
         ((piVar6 == (int *)0xffffa9c2 ||
          ((*(short *)(piVar6 + 0x1591) != 0x130 &&
           ((piVar6 == (int *)0xffffa9c2 ||
            ((*(short *)(piVar6 + 0x1591) != 0x131 &&
             ((piVar6 == (int *)0xffffa9c2 ||
              ((*(short *)((int)piVar6 + 0x5646) != 0x526 &&
               ((piVar6 == (int *)0xffffa9c2 || (*(short *)((int)piVar6 + 0x5642) != 0x15)))))))))))
           ))))))))) {
      if (piVar6[0x1b0e] != 0) {
        piVar6[0xf4d] = 1;
        goto LAB_82c9d738;
      }
      iVar7 = func_0x82b6dfa8();
      if (iVar7 == 0) {
        piVar6[0xf4d] = 0;
        goto LAB_82c9d738;
      }
      piVar6[0xf4d] = -2;
      if (piVar6[0xc11] != 0x16) goto LAB_82c9d738;
      iVar7 = -3;
    }
    else {
      iVar7 = 2;
    }
  }
  else {
    iVar7 = -4;
  }
  piVar6[0xf4d] = iVar7;
LAB_82c9d738:
  if (*(int *)(piVar6[0x1bb9] + 0xbb4) == 0) {
    piVar6[0xf70] = piVar6[0xf6f];
  }
  else {
    piVar18 = (int *)piVar6[0x2fd];
    iVar7 = (**(code **)(*piVar18 + 8))(piVar18,piVar18[0x56]);
    local_248._0_4_ = (float)((ulonglong)*(undefined8 *)(iVar7 + 0x28) >> 0x20);
    dVar34 = (double)local_248._0_4_;
    local_250[0] = (float)((ulonglong)*(undefined8 *)(iVar7 + 0x20) >> 0x20);
    local_248 = *(undefined8 *)(iVar7 + 0x28);
    dVar34 = (double)FUN_82efda48((double)local_250[0],-dVar34);
    dVar34 = (double)func_0x827a47f8((double)((float)dVar34 - *(float *)(piVar6[0x1bb9] + 3000)));
    piVar6[0xf70] = (int)(float)dVar34;
  }
  piVar6[0x1b68] = -1;
  piVar18 = piVar6 + 0x15c2;
  lVar32 = 4;
  puVar13 = (undefined4 *)((int)&uStack_238 + 4);
  uVar26 = DAT_8335645c;
  iVar7 = DAT_83356458;
  do {
    if (piVar18[-0x14] == 1) {
      if ((uVar26 & 1) == 0) {
        uVar26 = uVar26 | 1;
        DAT_83356458 = -1;
        iVar7 = -1;
        DAT_8335645c = uVar26;
      }
      if (piVar18[-0x15] == iVar7) goto LAB_82c9d808;
LAB_82c9d834:
      uVar22 = 1;
    }
    else {
LAB_82c9d808:
      if (((piVar18[-0x14] == 2) && (piVar18[-0x15] != -1)) ||
         ((piVar18[-0x14] == 3 && (piVar18[-0x15] != 0)))) goto LAB_82c9d834;
      uVar22 = 0;
    }
    iVar8 = *piVar18;
    puVar13[1] = uVar22;
    if (iVar8 == 1) {
      if ((uVar26 & 1) == 0) {
        uVar26 = uVar26 | 1;
        DAT_83356458 = -1;
        iVar7 = -1;
        DAT_8335645c = uVar26;
      }
      if (piVar18[-1] == iVar7) goto LAB_82c9d87c;
LAB_82c9d8a8:
      uVar22 = 1;
    }
    else {
LAB_82c9d87c:
      if (((*piVar18 == 2) && (piVar18[-1] != -1)) || ((*piVar18 == 3 && (piVar18[-1] != 0))))
      goto LAB_82c9d8a8;
      uVar22 = 0;
    }
    iVar8 = piVar18[0x14];
    puVar13[2] = uVar22;
    if (iVar8 == 1) {
      if ((uVar26 & 1) == 0) {
        uVar26 = uVar26 | 1;
        DAT_83356458 = -1;
        iVar7 = -1;
        DAT_8335645c = uVar26;
      }
      if (piVar18[0x13] == iVar7) goto LAB_82c9d8f0;
LAB_82c9d91c:
      uVar22 = 1;
    }
    else {
LAB_82c9d8f0:
      if (((piVar18[0x14] == 2) && (piVar18[0x13] != -1)) ||
         ((piVar18[0x14] == 3 && (piVar18[0x13] != 0)))) goto LAB_82c9d91c;
      uVar22 = 0;
    }
    iVar8 = piVar18[0x28];
    puVar13[3] = uVar22;
    if (iVar8 == 1) {
      if ((uVar26 & 1) == 0) {
        uVar26 = uVar26 | 1;
        DAT_83356458 = -1;
        iVar7 = -1;
        DAT_8335645c = uVar26;
      }
      if (piVar18[0x27] == iVar7) goto LAB_82c9d964;
LAB_82c9d990:
      uVar22 = 1;
    }
    else {
LAB_82c9d964:
      if (((piVar18[0x28] == 2) && (piVar18[0x27] != -1)) ||
         ((piVar18[0x28] == 3 && (piVar18[0x27] != 0)))) goto LAB_82c9d990;
      uVar22 = 0;
    }
    piVar18 = piVar18 + 0x50;
    puVar13 = puVar13 + 4;
    *puVar13 = uVar22;
    lVar32 = lVar32 + -1;
  } while (lVar32 != 0);
  uVar5 = (**(code **)(*piVar6 + 0x128))(piVar6);
  iVar7 = func_0x82ba4bd8(piVar6);
  iVar8 = 0;
  if (iVar7 == 0) {
    iVar7 = 0;
  }
  else {
    FUN_82efcac0(local_1a0,iVar7 + 0x330,0x50);
    iVar8 = func_0x82b9c870(piVar6,local_1a0);
    iVar7 = *(int *)(iVar7 + 0x598);
  }
  uVar26 = 0;
  if (iVar7 != piVar6[0xcc1]) {
    piVar6[0xcc1] = iVar7;
    uVar26 = (uint)LZCOUNT(iVar7) >> 5;
  }
  if (iVar7 != 0) {
    uVar19 = 0x800008;
  }
  lVar32 = 0;
  piVar18 = piVar6 + 0x1bbb;
  piVar27 = piVar6 + 0xcc2;
  iVar7 = -0x2d6c - (int)piVar6;
  do {
    piVar14 = &iStack_22c;
    iVar9 = *(int *)((int)piVar27 + piVar6[0x1bb9] + iVar7);
    lVar33 = 4;
    piVar16 = piVar18;
    do {
      if ((piVar14[-1] == 0) || ((double)(float)piVar16[-0x49e] <= dVar39)) {
        *(undefined4 *)((int)piVar27 + *piVar16 + iVar7) = 0;
      }
      else {
        iVar9 = *(int *)((int)piVar27 + *piVar16 + iVar7) + iVar9;
      }
      if ((*piVar14 == 0) || ((double)(float)piVar16[-0x49d] <= dVar39)) {
        *(undefined4 *)((int)piVar27 + piVar16[1] + iVar7) = 0;
      }
      else {
        iVar9 = *(int *)((int)piVar27 + piVar16[1] + iVar7) + iVar9;
      }
      if ((piVar14[1] == 0) || ((double)(float)piVar16[-0x49c] <= dVar39)) {
        *(undefined4 *)((int)piVar27 + piVar16[2] + iVar7) = 0;
      }
      else {
        iVar9 = *(int *)((int)piVar27 + piVar16[2] + iVar7) + iVar9;
      }
      if ((piVar14[2] == 0) || ((double)(float)piVar16[-0x49b] <= dVar39)) {
        *(undefined4 *)((int)piVar27 + piVar16[3] + iVar7) = 0;
      }
      else {
        iVar9 = *(int *)((int)piVar27 + piVar16[3] + iVar7) + iVar9;
      }
      piVar16 = piVar16 + 4;
      piVar14 = piVar14 + 4;
      lVar33 = lVar33 + -1;
    } while (lVar33 != 0);
    if (iVar9 == 0) {
      if ((*piVar27 != 0) &&
         (func_0x82cfab98(*(undefined4 *)(piVar6[0x1c8a] + 0x88),lVar32,0xfffffffffffffff7,0,
                          0xffffffff82c1d438), (uVar5 & 0xffffffff) != 0)) {
        func_0x82d63680(uVar5,lVar32,0xfffffffffffbfff7,0);
        func_0x82d636c8(uVar5,lVar32,0xffffffffffffffff);
      }
    }
    else if ((*piVar27 == 0) &&
            (func_0x82cfab98(*(undefined4 *)(piVar6[0x1c8a] + 0x88),lVar32,0xffffffffffffffff,uVar19
                             ,0xffffffff82c1d438), (uVar5 & 0xffffffff) != 0)) {
      uVar30 = 0xffffffffffffffff;
      uVar28 = 0xffffffffffffffff;
      if (iVar8 != 0) {
        uVar30 = (ulonglong)(*(int *)(iVar8 + 0x70) >> 0x18);
        uVar28 = (ulonglong)((*(int *)(iVar8 + 0x70) << 8) >> 0x18);
        iVar10 = (**(code **)(*piVar6 + 0xbc))(piVar6);
        if ((((-1 < iVar10) && (iVar10 < 10)) &&
            (iVar10 = *(int *)((iVar10 + 0x5f) * 4 + DAT_83574a08), iVar10 != 0)) &&
           ((iVar10 = *(int *)(iVar10 + 0x3d0c), 2 < iVar10 && (iVar10 < 5)))) {
          uVar31 = *(uint *)(iVar8 + 0x90);
          if (-1 < (longlong)((int)uVar31 >> 0x18)) {
            uVar30 = (longlong)((int)uVar31 >> 0x18);
          }
          uVar23 = (ulonglong)((int)(uVar31 << 8 | uVar31 >> 0x18) >> 0x18);
          if (-1 < (longlong)uVar23) {
            uVar28 = uVar23;
          }
        }
        if (DAT_8333a760 != 0) {
          uVar30 = (ulonglong)DAT_8333a764;
          uVar28 = (ulonglong)DAT_8333a768;
        }
      }
      if (((iVar8 == 0) || (piVar6[0xe34] == 0)) ||
         (iVar10 = func_0x82ce7938(piVar6[0xe34],uVar30,lVar32), iVar10 == 0)) {
        uVar28 = 0xffffffffffffffff;
        uVar30 = uVar5;
        uVar23 = uVar19;
      }
      else {
        uVar30 = (**(code **)(*piVar6 + 0x128))(piVar6);
        uVar23 = uVar19 | 0x40000;
      }
      func_0x82d636c8(uVar30,lVar32,uVar28);
      func_0x82d63680(uVar5,lVar32,0xffffffffffffffff,uVar23);
    }
    if ((uVar26 != 0) &&
       (func_0x82cfab98(*(undefined4 *)(piVar6[0x1c8a] + 0x88),lVar32,0xffffffffff7fffff,0,
                        0xffffffff82c1d438), (uVar5 & 0xffffffff) != 0)) {
      func_0x82d63680(uVar5,lVar32,0xffffffffff7fffff,0);
    }
    lVar32 = lVar32 + 1;
    *piVar27 = iVar9;
    piVar27 = piVar27 + 1;
  } while ((int)lVar32 < 0x57);
  lVar32 = 0;
  puVar29 = (uint *)(piVar6 + 0xd19);
  do {
    piVar16 = &iStack_22c;
    uVar26 = *(uint *)((int)puVar29 + piVar6[0x1bb9] + iVar7);
    lVar33 = 4;
    piVar27 = piVar18;
    do {
      if ((piVar16[-1] == 0) || ((double)(float)piVar27[-0x49e] <= dVar39)) {
        *(undefined4 *)((int)puVar29 + *piVar27 + iVar7) = 0;
      }
      else {
        uVar26 = *(uint *)((int)puVar29 + *piVar27 + iVar7) | uVar26;
      }
      if ((*piVar16 == 0) || ((double)(float)piVar27[-0x49d] <= dVar39)) {
        *(undefined4 *)((int)puVar29 + piVar27[1] + iVar7) = 0;
      }
      else {
        uVar26 = *(uint *)((int)puVar29 + piVar27[1] + iVar7) | uVar26;
      }
      if ((piVar16[1] == 0) || ((double)(float)piVar27[-0x49c] <= dVar39)) {
        *(undefined4 *)((int)puVar29 + piVar27[2] + iVar7) = 0;
      }
      else {
        uVar26 = *(uint *)((int)puVar29 + piVar27[2] + iVar7) | uVar26;
      }
      if ((piVar16[2] == 0) || ((double)(float)piVar27[-0x49b] <= dVar39)) {
        *(undefined4 *)((int)puVar29 + piVar27[3] + iVar7) = 0;
      }
      else {
        uVar26 = *(uint *)((int)puVar29 + piVar27[3] + iVar7) | uVar26;
      }
      piVar27 = piVar27 + 4;
      piVar16 = piVar16 + 4;
      lVar33 = lVar33 + -1;
    } while (lVar33 != 0);
    if (uVar26 == 0) {
      if ((*puVar29 != 0) &&
         (func_0x82cfab98(*(undefined4 *)(piVar6[0x1c8a] + 0x88),lVar32,0xfffffffffffcffff,0,
                          0xffffffff82c1d438), (uVar5 & 0xffffffff) != 0)) {
        uVar31 = 0;
        uVar15 = 0xfffffffffffcffff;
LAB_82c9deb8:
        func_0x82d63680(uVar5,lVar32,uVar15,uVar31);
      }
    }
    else if (*puVar29 == 0) {
      uVar31 = uVar26 & 0x30000;
      func_0x82cfab98(*(undefined4 *)(piVar6[0x1c8a] + 0x88),lVar32,0xffffffffffffffff,uVar31,
                      0xffffffff82c1d438);
      if ((uVar5 & 0xffffffff) != 0) {
        uVar15 = 0xffffffffffffffff;
        goto LAB_82c9deb8;
      }
    }
    lVar32 = lVar32 + 1;
    *puVar29 = uVar26;
    puVar29 = puVar29 + 1;
  } while ((int)lVar32 < 0x57);
  if (((DAT_83574a08 == 0) || (iVar8 = (**(code **)(*piVar6 + 0xbc))(piVar6), iVar8 < 0)) ||
     (9 < iVar8)) {
    piVar27 = (int *)0x0;
  }
  else {
    piVar27 = *(int **)((iVar8 + 0x5f) * 4 + DAT_83574a08);
  }
  lVar32 = 0;
  puVar29 = (uint *)(piVar6 + 0xdc7);
  iVar8 = -0x2ec8 - (int)piVar6;
  do {
    piVar14 = &iStack_22c;
    uVar26 = *(uint *)((int)puVar29 + piVar6[0x1bb9] + iVar8);
    uVar31 = *(uint *)((int)puVar29 + piVar6[0x1bb9] + iVar7);
    lVar33 = 4;
    piVar16 = piVar18;
    do {
      if ((piVar14[-1] == 0) || ((double)(float)piVar16[-0x49e] <= dVar39)) {
        *(undefined4 *)((int)puVar29 + *piVar16 + iVar8) = 0;
        *(undefined4 *)((int)puVar29 + *piVar16 + iVar7) = 0;
      }
      else {
        uVar26 = *(uint *)((int)puVar29 + *piVar16 + iVar8) | uVar26;
        uVar31 = *(uint *)((int)puVar29 + *piVar16 + iVar7) | uVar31;
      }
      if ((*piVar14 == 0) || ((double)(float)piVar16[-0x49d] <= dVar39)) {
        *(undefined4 *)((int)puVar29 + piVar16[1] + iVar8) = 0;
        *(undefined4 *)((int)puVar29 + piVar16[1] + iVar7) = 0;
      }
      else {
        uVar26 = *(uint *)((int)puVar29 + piVar16[1] + iVar8) | uVar26;
        uVar31 = *(uint *)((int)puVar29 + piVar16[1] + iVar7) | uVar31;
      }
      if ((piVar14[1] == 0) || ((double)(float)piVar16[-0x49c] <= dVar39)) {
        *(undefined4 *)((int)puVar29 + piVar16[2] + iVar8) = 0;
        *(undefined4 *)((int)puVar29 + piVar16[2] + iVar7) = 0;
      }
      else {
        uVar26 = *(uint *)((int)puVar29 + piVar16[2] + iVar8) | uVar26;
        uVar31 = *(uint *)((int)puVar29 + piVar16[2] + iVar7) | uVar31;
      }
      if ((piVar14[2] == 0) || ((double)(float)piVar16[-0x49b] <= dVar39)) {
        *(undefined4 *)((int)puVar29 + piVar16[3] + iVar8) = 0;
        *(undefined4 *)((int)puVar29 + piVar16[3] + iVar7) = 0;
      }
      else {
        uVar26 = *(uint *)((int)puVar29 + piVar16[3] + iVar8) | uVar26;
        uVar31 = *(uint *)((int)puVar29 + piVar16[3] + iVar7) | uVar31;
      }
      piVar16 = piVar16 + 4;
      piVar14 = piVar14 + 4;
      lVar33 = lVar33 + -1;
    } while (lVar33 != 0);
    if (uVar26 == 0) {
      if ((puVar29[-0x57] != 0) &&
         (func_0x82cfab98(*(undefined4 *)(piVar6[0x1c8a] + 0x88),lVar32,0xffffffffffefffff,0,
                          0xffffffff82c1d438), (uVar5 & 0xffffffff) != 0)) {
        uVar17 = 0;
        uVar19 = uVar5;
        uVar15 = 0xffffffffffefffff;
LAB_82c9e118:
        func_0x82d63680(uVar19,lVar32,uVar15,uVar17);
      }
    }
    else if (puVar29[-0x57] == 0) {
      func_0x82cfab98(*(undefined4 *)(piVar6[0x1c8a] + 0x88),lVar32,0xffffffffffffffff,0x100000,
                      0xffffffff82c1d438);
      iVar9 = (**(code **)(*piVar6 + 0x128))(piVar6);
      if (iVar9 != 0) {
        uVar19 = (**(code **)(*piVar6 + 0x128))(piVar6);
        uVar17 = 0x100000;
        uVar15 = 0xffffffffffffffff;
        goto LAB_82c9e118;
      }
    }
    puVar29[-0x57] = uVar26;
    if (piVar27 != (int *)0x0) {
      if (uVar31 == 0) {
        if (*puVar29 != 0) {
          iVar9 = (**(code **)(*piVar27 + 0x124))(piVar27);
          func_0x82cfab98(*(undefined4 *)(iVar9 + 0x88),lVar32,0xffffffffffdfffff,0,
                          0xffffffff82c1d438);
          iVar9 = (**(code **)(*piVar27 + 0x128))(piVar27);
          if (iVar9 != 0) {
            uVar17 = (**(code **)(*piVar27 + 0x128))(piVar27);
            uVar40 = 0;
            uVar15 = 0xffffffffffdfffff;
            goto LAB_82c9e21c;
          }
        }
      }
      else if (*puVar29 == 0) {
        iVar9 = (**(code **)(*piVar27 + 0x124))(piVar27);
        func_0x82cfab98(*(undefined4 *)(iVar9 + 0x88),lVar32,0xffffffffffffffff,0x200000,
                        0xffffffff82c1d438);
        iVar9 = (**(code **)(*piVar27 + 0x128))(piVar27);
        if (iVar9 != 0) {
          uVar17 = (**(code **)(*piVar27 + 0x128))(piVar27);
          uVar40 = 0x200000;
          uVar15 = 0xffffffffffffffff;
LAB_82c9e21c:
          func_0x82d63680(uVar17,lVar32,uVar15,uVar40);
        }
      }
    }
    lVar32 = lVar32 + 1;
    *puVar29 = uVar31;
    puVar29 = puVar29 + 1;
    if (0x56 < (int)lVar32) {
      func_0x82c7b9c8(piVar6);
      if ((((piVar6[0xb25] == 0) && (piVar6[0xb26] == 0)) || (piVar6[0x3bc] != 0)) ||
         (((piVar6[0x3be] != 0 || (piVar6[0x3c0] != 0)) ||
          ((piVar6[0x3c1] != 0 || ((piVar6[0x3c2] != 0 || (bVar4 = true, piVar6[0x3c3] != 0))))))))
      {
        bVar4 = false;
      }
      if (piVar6[0x1454] == 0) {
        if (bVar4) {
          func_0x828d5820(piVar6,0x10);
          piVar6[0x1454] = 1;
        }
      }
      else if (!bVar4) {
        func_0x828d5820(piVar6,0x38);
        piVar6[0x1454] = 0;
      }
      FUN_82efd200();
      FUN_82efc920();
      return;
    }
  } while( true );
}

