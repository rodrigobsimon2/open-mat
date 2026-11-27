// rea decompile_all
// name: FUN_82be3f90
// address: 0x82be3f90
// body: available
// range: 0x82be3f90-0x82be407b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be3f90(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar1;
  float *pfVar2;
  undefined8 uVar3;
  undefined1 in_vs32 [16];
  undefined1 in_vs37 [16];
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
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined1 auStack_60 [48];
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  
  uVar3 = FUN_82efc90c();
  func_0x827a3bb8(param_2,auStack_60);
  iVar1 = (int)param_2;
  local_30 = *(undefined4 *)(iVar1 + 0x10);
  local_2c = *(undefined4 *)(iVar1 + 0x14);
  local_28 = *(undefined4 *)(iVar1 + 0x18);
  func_0x827a43c0(uVar3,param_2,param_3);
  func_0x827a3b60(uVar3,uVar3);
  altv207_13(in_vs32,in_vs43);
  altv207_13(in_vs32,in_vs42);
  altv207_13(in_vs32,in_vs41);
  altv207_13(in_vs32,in_vs40);
  altv207_13(in_vs32,in_vs37);
  pfVar2 = (float *)((int)uVar3 + 0x10U & 0xfffffff0);
  *pfVar2 = in_register_000103f0 * in_register_000103f0 +
            in_register_000103f4 * in_register_000103d0 +
            in_register_000103f8 * in_register_000103e0 + in_vr63 * in_register_000103c0;
  pfVar2[1] = in_register_000103f0 * in_register_000103f4 +
              in_register_000103f4 * in_register_000103d4 +
              in_register_000103f8 * in_register_000103e4 + in_vr63 * in_register_000103c4;
  pfVar2[2] = in_register_000103f0 * in_register_000103f8 +
              in_register_000103f4 * in_register_000103d8 +
              in_register_000103f8 * in_register_000103e8 + in_vr63 * in_register_000103c8;
  pfVar2[3] = in_register_000103f0 * in_vr63 + in_register_000103f4 * in_vr61 +
              in_register_000103f8 * in_vr62 + in_vr63 * in_vr60;
  return;
}

