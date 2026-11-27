// rea decompile_all
// name: FUN_82a5c398
// address: 0x82a5c398
// body: available
// range: 0x82a5c398-0x82a5cb53 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c6023ff5a46cd675a683fd352498707fb03b636b9ce5aad8a4477587d5b9f948
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82a5cb50 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_blend_consumer_probe/seeds.tsv (sha256 7bd02bb7e0aaa661110bdd400dac6993111408b93c5b834a4c80f5be1644733a: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82a5c398(void)

{
  undefined4 *puVar1;
  longlong lVar2;
  uint *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  longlong lVar6;
  uint *puVar7;
  undefined4 *puVar8;
  undefined4 uStack_154;
  char *local_150 [4];
  char *local_140;
  char *local_13c;
  char *local_138;
  char *local_134;
  char *local_130;
  char *local_12c;
  char *local_128;
  char *local_124;
  char *local_120;
  char *local_11c;
  char *local_118;
  char *local_114;
  char *local_110;
  char *local_10c;
  char *local_108;
  char *local_104;
  char *local_100;
  char *local_fc;
  char *local_f8;
  char *local_f4;
  char *local_f0;
  char *local_ec;
  char *local_e8;
  char *local_e4;
  char *local_e0;
  char *local_dc;
  char *local_d8;
  char *local_d4;
  char *local_d0;
  char *local_cc;
  char *local_c8;
  char *local_c4;
  char *local_c0;
  char *local_bc;
  undefined4 uStack_b4;
  char *local_b0 [44];
  
  puVar1 = (undefined4 *)FUN_82efc8d0();
  func_0x829785f8();
  lVar6 = 0;
  puVar1[0x75] = 0;
  puVar8 = puVar1 + 0x8966;
  *puVar1 = &DAT_82121090;
  puVar1[0x74] = 1;
  lVar2 = 3;
  puVar1[0x76] = 0;
  puVar5 = puVar8;
  do {
    func_0x8281bc38(puVar5);
    lVar2 = lVar2 + -1;
    puVar5 = puVar5 + 0x7c;
  } while (-1 < lVar2);
  puVar1[0xc27e] = 0;
  puVar1[0xc27f] = 0;
  puVar1[0xc283] = 0;
  puVar1[0xc280] = 0;
  puVar1[0xc282] = 0;
  puVar1[0xc285] = 0;
  puVar1[0xc287] = 0;
  puVar1[0xc288] = 0;
  puVar1[0xc28b] = 0;
  puVar1[0xc28c] = 0;
  puVar1[0xc289] = 0;
  puVar4 = puVar1 + 0xc294;
  puVar1[0xc284] = 0xffffffff;
  puVar1[0xc281] = 999;
  lVar2 = 3;
  puVar1[0xc286] = 4;
  puVar1[0xc28a] = 0;
  puVar5 = puVar4;
  do {
    func_0x82809870(puVar5);
    lVar2 = lVar2 + -1;
    puVar5 = puVar5 + 10;
  } while (-1 < lVar2);
  puVar1[0xc2bc] = 0;
  puVar1[0xc2bd] = 0;
  puVar1[0xc2be] = 0;
  puVar1[0xc2bf] = 0;
  puVar1[0xc2c0] = 0;
  puVar1[0xc2c1] = 0;
  puVar1[0xc2c2] = 0;
  func_0x8298cb18(puVar1 + 0xc2c3);
  func_0x827a4848(puVar1 + 0x70,0,0x10);
  func_0x827a4848(puVar1 + 0x8b56,0,0xd200);
  func_0x827a4848(puVar1 + 0xc28f,0xffffffffffffffff,0x10);
  func_0x827a4848(puVar1 + 0x77,0,0x4b08);
  puVar3 = puVar1 + 0x1339;
  func_0x827a4848(puVar3,0,0x9d90);
  puVar7 = puVar1 + 0x3a9d;
  func_0x827a4848(puVar7,0,0x13b20);
  puVar5 = puVar1 + 0xbfd6;
  do {
    func_0x82355118(puVar3);
    *puVar3 = *puVar3 & 0xffffffdf;
    func_0x827a0878(puVar5,0x100,0xffffffff82121084,lVar6);
    lVar6 = lVar6 + 1;
    puVar3 = puVar3 + 0x13b2;
    puVar5 = puVar5 + 0x40;
  } while ((int)lVar6 < 2);
  lVar2 = 4;
  do {
    func_0x82355118(puVar7);
    *puVar7 = *puVar7 & 0xffffffdf;
    func_0x8281ba20(puVar8);
    lVar2 = lVar2 + -1;
    puVar7 = puVar7 + 0x13b2;
    puVar8 = puVar8 + 0x7c;
  } while (lVar2 != 0);
  lVar2 = 4;
  do {
    func_0x82809870(puVar4);
    lVar2 = lVar2 + -1;
    puVar4 = puVar4 + 10;
  } while (lVar2 != 0);
  puVar8 = puVar1 + 0xc056;
  puVar1[0xc28d] = 0xffffffff;
  puVar1[0xc28e] = 0xffffffff;
  func_0x827a4850(puVar8,0x4c0);
  local_124 = "a_class";
  local_128 = "b_class";
  local_130 = "d_class";
  local_12c = "c_class";
  local_13c = "gradeon";
  local_150[3] = "notsel";
  local_140 = "sel_deccant_l";
  local_150[1] = "deccant";
  local_cc = "mic_off";
  local_134 = "e_class";
  local_120 = "cq_on_06";
  local_c4 = "no_speak";
  local_150[0] = "deccan";
  local_11c = "cq_off_05";
  local_150[2] = "sel";
  local_c0 = "item7";
  local_138 = "gradeoff";
  local_c8 = "speaking";
  local_118 = "cq_off_04";
  puVar5 = &uStack_154;
  local_bc = "item4";
  local_114 = "cq_off_03";
  local_110 = "cq_off_02";
  lVar2 = 0x26;
  local_100 = "cq_on_00";
  local_e0 = "tango";
  local_10c = "cq_off_01";
  local_108 = "cq_off_00";
  local_104 = "cq_off_06";
  local_fc = "cq_on_01";
  local_f8 = "cq_on_02";
  local_f4 = "cq_on_03";
  local_f0 = "cq_on_04";
  local_ec = "cq_on_05";
  local_e8 = "joinin";
  local_e4 = "not_join";
  local_dc = "nottango";
  local_d8 = "hoston";
  local_d4 = "hostoff";
  local_d0 = "mic_on";
  do {
    puVar5 = puVar5 + 1;
    func_0x8279fe68(puVar8,0x20,*puVar5);
    lVar2 = lVar2 + -1;
    puVar8 = puVar8 + 8;
  } while (lVar2 != 0);
  puVar8 = puVar1 + 0xc186;
  func_0x827a4850(puVar8,0x80);
  local_b0[0] = "on_TOU_menu";
  local_b0[1] = "on_TOU_list";
  local_b0[2] = "on_TOU_bchg";
  local_b0[3] = "OEX_0801_info";
  lVar2 = 4;
  puVar5 = &uStack_b4;
  do {
    puVar5 = puVar5 + 1;
    func_0x8279fe68(puVar8,0x20,*puVar5);
    lVar2 = lVar2 + -1;
    puVar8 = puVar8 + 8;
  } while (lVar2 != 0);
  puVar8 = puVar1 + 0xc1a6;
  func_0x827a4850(puVar8,0x360);
  local_150[0] = "item00";
  local_13c = "item00";
  local_150[1] = "item01";
  local_150[2] = "item02";
  local_150[3] = "item03";
  local_140 = "item04";
  local_138 = "InstanceCt_0000";
  local_134 = "InstanceCt_0001";
  local_130 = "InstanceCt_0002";
  local_128 = "InstanceCt_0004";
  local_12c = "InstanceCt_0003";
  local_124 = "InstanceCt_0005";
  local_120 = "InstanceCt_0006";
  local_11c = "InstanceCt_0007";
  local_118 = "InstanceCt_0008";
  local_114 = "InstanceCt_0009";
  local_110 = "InstanceCt_0010";
  local_10c = "InstanceCt_0011";
  local_104 = "InstanceCt_0013";
  local_108 = "InstanceCt_0012";
  local_100 = "InstanceCt_0014";
  local_fc = "antena";
  puVar5 = &uStack_154;
  local_f8 = "antena_0000";
  lVar2 = 0x1b;
  local_f4 = "antena_0001";
  local_f0 = "antena_000_0000";
  local_ec = "L_Voice_icon";
  local_e8 = "L_Voice_icon_0000";
  do {
    puVar5 = puVar5 + 1;
    func_0x8279fe68(puVar8,0x20,*puVar5);
    lVar2 = lVar2 + -1;
    puVar8 = puVar8 + 8;
  } while (lVar2 != 0);
  FUN_82efc920(puVar1);
  return;
}

