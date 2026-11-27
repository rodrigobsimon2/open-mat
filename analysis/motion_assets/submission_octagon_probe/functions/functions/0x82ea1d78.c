// rea decompile_all
// name: FUN_82ea1d78
// address: 0x82ea1d78
// body: available
// range: 0x82ea1d78-0x82ea202f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa8a32a9fc50091bd66ac2f4487f92f104820d3b5b1fd9ed4aba0f3b1f18e3b0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_octagon_probe/seeds.tsv (sha256 6de7f5b0ea2f9c11c5e4042694f7949d48f2e92d561597adb0313b3501aec78e: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82ea1d78(undefined8 param_1,undefined8 param_2,int param_3)

{
  uint uVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  undefined1 auStack_1b0 [80];
  undefined1 auStack_160 [80];
  undefined1 auStack_110 [80];
  undefined1 auStack_c0 [80];
  undefined1 auStack_70 [112];
  
  puVar2 = (undefined4 *)FUN_82efc90c();
  uVar6 = *(undefined4 *)((int)param_2 + 4);
  puVar2[4] = 0;
  puVar2[7] = 0;
  puVar2[2] = 0;
  *puVar2 = 0xffffffff;
  puVar2[1] = 2;
  puVar2[3] = 0xffffffff;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[8] = 8;
  puVar2[9] = 1;
  puVar2[10] = 0;
  puVar2[0xb] = 0xffffffff;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  puVar2[0xf] = 0xffffffff;
  puVar2[0x10] = 0xffffffff;
  puVar2[0x11] = 0xffffffff;
  puVar2[0x12] = 0;
  puVar2[0x13] = 0;
  iVar3 = func_0x82ea1808(uVar6);
  if (((param_3 == 0) || (param_3 == 1)) || (param_3 == 2)) {
    uVar1 = *(uint *)(iVar3 + 0x240);
    if (4 < uVar1) {
      return puVar2;
    }
    if (uVar1 == 1) {
      puVar5 = auStack_110;
      uVar7 = 0xffffffff8215b300;
    }
    else if (uVar1 == 2) {
      puVar5 = auStack_1b0;
      uVar7 = 0xffffffff8215b2fc;
    }
    else if (uVar1 == 3) {
      puVar5 = auStack_c0;
      uVar7 = 0xffffffff8215b2f8;
    }
    else {
      if (uVar1 != 0) {
        uVar7 = 0xffffffff82150f44;
        goto LAB_82ea2000;
      }
      puVar5 = auStack_70;
      uVar7 = 0xffffffff8215b304;
    }
  }
  else {
    if (((param_3 == 3) || (param_3 == 4)) || (param_3 == 5)) {
      uVar1 = *(uint *)(iVar3 + 0x244);
      if (4 < uVar1) {
        return puVar2;
      }
      if (uVar1 == 1) {
        iVar3 = func_0x82ec55c0(param_2);
        iVar4 = func_0x82ec55c0(param_2);
        uVar6 = *(undefined4 *)(iVar4 + 0x552c);
        puVar5 = auStack_1b0;
        uVar7 = 0xffffffff8215b300;
      }
      else if (uVar1 == 2) {
        iVar3 = func_0x82ec55c0(param_2);
        iVar4 = func_0x82ec55c0(param_2);
        uVar6 = *(undefined4 *)(iVar4 + 0x552c);
        puVar5 = auStack_c0;
        uVar7 = 0xffffffff8215b2fc;
      }
      else if (uVar1 == 3) {
        iVar3 = func_0x82ec55c0(param_2);
        iVar4 = func_0x82ec55c0(param_2);
        uVar6 = *(undefined4 *)(iVar4 + 0x552c);
        puVar5 = auStack_160;
        uVar7 = 0xffffffff8215b2f8;
      }
      else if (uVar1 == 0) {
        iVar3 = func_0x82ec55c0(param_2);
        iVar4 = func_0x82ec55c0(param_2);
        uVar6 = *(undefined4 *)(iVar4 + 0x552c);
        puVar5 = auStack_110;
        uVar7 = 0xffffffff8215b304;
      }
      else {
        iVar3 = func_0x82ec55c0(param_2);
        iVar4 = func_0x82ec55c0(param_2);
        uVar6 = *(undefined4 *)(iVar4 + 0x552c);
        puVar5 = auStack_70;
        uVar7 = 0xffffffff82150f44;
      }
      goto LAB_82ea2010;
    }
    uVar1 = *(uint *)(iVar3 + 0x244);
    if (uVar1 < 5) {
      if (uVar1 == 1) {
LAB_82ea1e58:
        uVar7 = 0xffffffff8215b310;
LAB_82ea2000:
        puVar5 = auStack_160;
      }
      else if ((uVar1 == 2) || (uVar1 == 3)) {
        puVar5 = auStack_c0;
        uVar7 = 0xffffffff8215b30c;
      }
      else {
        if (uVar1 == 0) goto LAB_82ea1e58;
        puVar5 = auStack_1b0;
        uVar7 = 0xffffffff8215b308;
      }
    }
    else {
      puVar5 = auStack_110;
      uVar7 = 0xffffffff8215b310;
    }
  }
  iVar3 = *(int *)((int)param_2 + 4);
  uVar6 = *(undefined4 *)(iVar3 + 0x552c);
LAB_82ea2010:
  uVar7 = func_0x82d866a0(puVar5,uVar6,iVar3,uVar7);
  FUN_82efcac0(puVar2,uVar7,0x50);
  return puVar2;
}

