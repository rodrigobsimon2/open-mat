// rea decompile_all
// name: FUN_82cb7a50
// address: 0x82cb7a50
// body: available
// range: 0x82cb7a50-0x82cb7acf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 08d48c026bed7e9f6ba85b7781969f726cb50a8107b461d82467043fa1912d07
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_result_probe/seeds.tsv (sha256 e2c45094dd6d9c7b1d5f3a0934430af68b2a9569367e86f909b724a81c6a3139: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cb7a50(int param_1)

{
  float *pfVar1;
  undefined4 *puVar2;
  int in_r0;
  undefined8 uVar3;
  undefined8 uVar4;
  double dVar5;
  double dVar6;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs40 [16];
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined8 uStack_30;
  undefined8 uStack_28;
  undefined1 auStack_20 [12];
  undefined4 uStack_14;
  
  uVar4 = *(undefined8 *)(param_1 + 0x7580);
  uVar3 = *(undefined8 *)(param_1 + 0x7588);
  uStack_28._4_4_ = (undefined4)uVar3;
  altv207_13(in_vs32,in_vs40);
  altv207_13(in_vs35,in_vs38);
  pfVar1 = (float *)((uint)(auStack_20 + in_r0) & 0xfffffff0);
  *pfVar1 = in_register_000103f0 - in_register_000103e0;
  pfVar1[1] = in_register_000103f4 - in_register_000103e4;
  pfVar1[2] = in_register_000103f8 - in_register_000103e8;
  pfVar1[3] = in_vr63 - in_vr62;
  uStack_14 = uStack_28._4_4_;
  altv207_13(in_vs32,in_vs36);
  puVar2 = (undefined4 *)(in_r0 + (int)&uStack_30 & 0xfffffff0);
  *puVar2 = in_register_000103c0;
  puVar2[1] = in_register_000103c4;
  puVar2[2] = in_register_000103c8;
  puVar2[3] = in_vr60;
  uStack_30._0_4_ = (float)((ulonglong)uVar4 >> 0x20);
  dVar5 = (double)uStack_30._0_4_;
  uStack_28._0_4_ = (float)((ulonglong)uVar3 >> 0x20);
  dVar6 = (double)uStack_28._0_4_;
  uStack_30 = uVar4;
  uStack_28 = uVar3;
  dVar5 = (double)FUN_82efda48(dVar5,-dVar6,param_1,auStack_20,auStack_20,0x50,&uStack_30,&uStack_30
                              );
  func_0x827a47f8((double)(float)dVar5);
  return;
}

