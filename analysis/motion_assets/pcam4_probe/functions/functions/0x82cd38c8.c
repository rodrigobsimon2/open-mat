// rea decompile_all
// name: FUN_82cd38c8
// address: 0x82cd38c8
// body: available
// range: 0x82cd38c8-0x82cd3ab3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f17ed084479d905892c20e2ccf421ca34ca8184ad59b4ac513f7d3b7085740f0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82cd3ab0 to 0x82efc930 FUN_82efc930 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/pcam4_probe/seeds.tsv (sha256 e6d2337e54b889657ccf4f53c3cd48b4f1cc0a7614952a5ac33df61b30c3fbd3: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cd38c8(undefined8 param_1,int param_2,undefined8 *param_3)

{
  float *pfVar1;
  undefined4 *puVar2;
  int in_r0;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs42 [16];
  undefined1 in_vs43 [16];
  undefined4 in_register_00010360;
  undefined4 in_register_00010364;
  undefined4 in_register_00010368;
  undefined4 in_vr54;
  float in_register_00010380;
  float in_register_00010384;
  float in_register_00010388;
  float in_vr56;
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
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined1 auStack_90 [12];
  undefined4 local_84;
  
  puVar3 = (undefined4 *)FUN_82efc8e0();
  iVar5 = 0;
  puVar3[2] = 0;
  puVar3[1] = 0;
  *puVar3 = 0;
  puVar3[3] = 0x3f800000;
  iVar4 = *(int *)(param_2 + 0x420);
  local_94 = 0x3f800000;
  local_98 = 0;
  local_9c = 0;
  local_a0 = 0;
  if (iVar4 < 1) {
    altv207_13(in_vs32,in_vs43);
  }
  else {
    altv207_13(in_vs32,in_vs39);
    do {
      altv207_13(in_vs32,in_vs42);
      iVar5 = iVar5 + 1;
      pfVar1 = (float *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
      *pfVar1 = in_register_000103f0 + in_register_000103e0;
      pfVar1[1] = in_register_000103f4 + in_register_000103e4;
      pfVar1[2] = in_register_000103f8 + in_register_000103e8;
      pfVar1[3] = in_vr63 + in_vr62;
      altv207_13(in_vs32,in_vs38);
      pfVar1 = (float *)((int)&local_a0 + in_r0 & 0xfffffff0);
      *pfVar1 = in_register_000103f0;
      pfVar1[1] = in_register_000103f4;
      pfVar1[2] = in_register_000103f8;
      pfVar1[3] = in_vr63;
    } while (iVar5 < iVar4);
  }
  *(int *)(param_2 + 0x420) = iVar4 + 1;
  if (10 < iVar4 + 1) {
    *(undefined4 *)(param_2 + 0x420) = 10;
  }
  iVar4 = 0;
  *(undefined8 *)(param_2 + 0x410) = *(undefined8 *)(param_2 + 0x400);
  *(undefined8 *)(param_2 + 0x418) = *(undefined8 *)(param_2 + 0x408);
  *(undefined8 *)(param_2 + 0x400) = *(undefined8 *)(param_2 + 0x3f0);
  *(undefined8 *)(param_2 + 0x408) = *(undefined8 *)(param_2 + 0x3f8);
  *(undefined8 *)(param_2 + 0x3f0) = *(undefined8 *)(param_2 + 0x3e0);
  *(undefined8 *)(param_2 + 0x3f8) = *(undefined8 *)(param_2 + 1000);
  *(undefined8 *)(param_2 + 0x3e0) = *(undefined8 *)(param_2 + 0x3d0);
  *(undefined8 *)(param_2 + 1000) = *(undefined8 *)(param_2 + 0x3d8);
  *(undefined8 *)(param_2 + 0x3d0) = *(undefined8 *)(param_2 + 0x3c0);
  *(undefined8 *)(param_2 + 0x3d8) = *(undefined8 *)(param_2 + 0x3c8);
  *(undefined8 *)(param_2 + 0x3c0) = *(undefined8 *)(param_2 + 0x3b0);
  *(undefined8 *)(param_2 + 0x3c8) = *(undefined8 *)(param_2 + 0x3b8);
  *(undefined8 *)(param_2 + 0x3b0) = *(undefined8 *)(param_2 + 0x3a0);
  *(undefined8 *)(param_2 + 0x3b8) = *(undefined8 *)(param_2 + 0x3a8);
  *(undefined8 *)(param_2 + 0x3a0) = *(undefined8 *)(param_2 + 0x390);
  *(undefined8 *)(param_2 + 0x3a8) = *(undefined8 *)(param_2 + 0x398);
  *(undefined8 *)(param_2 + 0x390) = *(undefined8 *)(param_2 + 0x380);
  *(undefined8 *)(param_2 + 0x398) = *(undefined8 *)(param_2 + 0x388);
  *(undefined8 *)(param_2 + 0x380) = *param_3;
  *(undefined8 *)(param_2 + 0x388) = param_3[1];
  if (0 < *(int *)(param_2 + 0x420)) {
    do {
      altv207_13(in_vs32,in_vs43);
      altv207_13(in_vs32,in_vs35);
      iVar4 = iVar4 + 1;
      pfVar1 = (float *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
      *pfVar1 = in_register_000103b0 + in_register_000103c0;
      pfVar1[1] = in_register_000103b4 + in_register_000103c4;
      pfVar1[2] = in_register_000103b8 + in_register_000103c8;
      pfVar1[3] = in_vr59 + in_vr60;
      altv207_13(in_vs32,in_vs40);
      puVar2 = (undefined4 *)(in_r0 + (int)puVar3 & 0xfffffff0);
      *puVar2 = in_register_00010390;
      puVar2[1] = in_register_00010394;
      puVar2[2] = in_register_00010398;
      puVar2[3] = in_vr57;
    } while (iVar4 < *(int *)(param_2 + 0x420));
  }
  altv207_13(in_vs32,in_vs35);
  local_84 = puVar3[3];
  pfVar1 = (float *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
  *pfVar1 = in_register_00010380 + in_register_000103f0;
  pfVar1[1] = in_register_00010384 + in_register_000103f4;
  pfVar1[2] = in_register_00010388 + in_register_000103f8;
  pfVar1[3] = in_vr56 + in_vr63;
  altv207_13(in_vs32,in_vs42);
  puVar3 = (undefined4 *)(in_r0 + (int)puVar3 & 0xfffffff0);
  *puVar3 = in_register_00010360;
  puVar3[1] = in_register_00010364;
  puVar3[2] = in_register_00010368;
  puVar3[3] = in_vr54;
  FUN_82efc930();
  return;
}

