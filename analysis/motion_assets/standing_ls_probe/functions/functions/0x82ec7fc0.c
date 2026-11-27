// rea decompile_all
// name: FUN_82ec7fc0
// address: 0x82ec7fc0
// body: available
// range: 0x82ec7fc0-0x82ec8343 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5b489a343fee508b84f43cc9fefc0b21346b18e9a63425149929e3aa6fec67fd
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_ls_probe/seeds.tsv (sha256 23bba5afdc26a51d9a08bf558a7158f2a0323b0a60f9018ba1cecc50446612bb: 16 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 15 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ec7fc0(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  code *pcVar1;
  uint uVar2;
  undefined8 uVar3;
  int iVar5;
  undefined8 uVar4;
  undefined4 uVar6;
  char cVar7;
  int *piVar8;
  double dVar9;
  undefined1 auStack_130 [36];
  undefined4 local_10c;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 uStack_fc;
  undefined4 local_f8;
  undefined4 uStack_f4;
  undefined4 local_f0;
  undefined4 uStack_ec;
  undefined4 local_e8;
  undefined4 uStack_e4;
  undefined4 local_e0;
  undefined4 uStack_dc;
  undefined4 local_d8;
  undefined4 uStack_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  longlong local_b0;
  undefined1 auStack_a0 [160];
  
  uVar3 = FUN_82efc8fc();
  local_f8 = 0;
  local_100 = 0xffffffff;
  dVar9 = 0.0;
  local_f0 = 0;
  uStack_f4 = 0xffffffff;
  uStack_e4 = 0;
  uStack_fc = 2;
  uStack_ec = 0;
  local_e8 = 0;
  local_e0 = 8;
  uStack_dc = 1;
  local_d8 = 0;
  uStack_d4 = 0xffffffff;
  local_d0 = 0;
  local_cc = 0;
  local_c8 = 0;
  local_c4 = 0xffffffff;
  local_c0 = 0xffffffff;
  local_bc = 0xffffffff;
  local_b8 = 0;
  local_b4 = 0;
  iVar5 = func_0x82d72028(param_2,param_3);
  piVar8 = (int *)param_2;
  if (iVar5 == 0) {
    iVar5 = func_0x82d72c00(param_2,param_3);
    if ((iVar5 != 0) || (iVar5 = func_0x82d72d08(param_2,param_3), iVar5 != 0)) {
      pcVar1 = *(code **)(*piVar8 + 0x5c);
      goto LAB_82ec8098;
    }
  }
  else {
    pcVar1 = *(code **)(*piVar8 + 0x58);
LAB_82ec8098:
    uVar4 = (*pcVar1)(auStack_a0,param_2,param_3,0);
    FUN_82efcac0(&local_100,uVar4,0x50);
  }
  if (piVar8[0x17] == -1) {
    iVar5 = piVar8[1];
    uVar4 = func_0x82ec55c0(param_2);
    dVar9 = (double)func_0x82c5ea88(iVar5,uVar4,0);
    iVar5 = func_0x82edbf90(DAT_83576fd0,0x117);
    local_b0 = (longlong)iVar5;
    if (((double)local_b0 <= dVar9) &&
       (((iVar5 = func_0x822c2840(piVar8[1]), iVar5 == 0 || (*(short *)(iVar5 + 8) != 0x51d)) &&
        (iVar5 = func_0x82ec74c8(param_2,piVar8[1]), iVar5 != 0)))) {
      func_0x82b7fe00(auStack_a0,&local_100,0x61b4b);
      local_e8 = (**(code **)(*(int *)piVar8[1] + 0x180))();
    }
    goto LAB_82ec82ec;
  }
  iVar5 = func_0x82ec74c8(param_2,piVar8[1]);
  if (iVar5 == 0) goto LAB_82ec82ec;
  iVar5 = (**(code **)(*piVar8 + 0x118))(param_2);
  if (iVar5 == 0) goto LAB_82ec82ec;
  iVar5 = (**(code **)(*piVar8 + 0xf8))(param_2);
  if (iVar5 == 0) {
    uVar2 = piVar8[0x17];
  }
  else {
    uVar2 = piVar8[0x19];
  }
  if (uVar2 < 4) {
    if (uVar2 == 1) {
      param_3 = 0x7d4;
    }
    else if (uVar2 == 2) {
      param_3 = 0x7d2;
    }
    else if (uVar2 == 0) {
      param_3 = 0x7d1;
    }
    else {
      param_3 = 0x7d3;
    }
  }
  else {
    param_3 = 0xffffffffffffffff;
  }
  uVar6 = (**(code **)(*(int *)piVar8[1] + 0x180))();
  iVar5 = (int)param_3;
  if (iVar5 == 0x7d1) {
    uVar4 = 0x61b4b;
LAB_82ec81b4:
    func_0x82b7fe00(auStack_a0,&local_100,uVar4);
  }
  else {
    if (iVar5 == 0x7d3) {
      uVar4 = 0x61b4d;
      goto LAB_82ec81b4;
    }
    if (iVar5 == 0x7d4) {
      uVar4 = 0x61b4c;
      goto LAB_82ec81b4;
    }
  }
  cVar7 = func_0x82904660(&local_100);
  if (cVar7 != '\0') {
    local_e8 = uVar6;
  }
  iVar5 = entry(piVar8[1],&local_100);
  if ((iVar5 == 0) || (*(short *)(iVar5 + 8) != 0x51e)) {
    iVar5 = piVar8[1];
    *(undefined4 *)(iVar5 + 0x3b8c) = 0;
    *(float *)(iVar5 + 0x3ba0) = (float)dVar9;
    *(float *)(iVar5 + 0x3bac) = (float)dVar9;
    *(undefined4 *)(iVar5 + 0x3b90) = 0xffffffff;
    *(undefined4 *)(iVar5 + 0x3b94) = 2;
    *(undefined4 *)(iVar5 + 0x3b98) = 0;
    *(undefined4 *)(iVar5 + 0x3b9c) = 0xffffffff;
    *(undefined4 *)(iVar5 + 0x3bb8) = 0;
    *(undefined4 *)(iVar5 + 0x3bc4) = 0;
    *(undefined4 *)(iVar5 + 0x3bbc) = 0xffffffff;
    *(undefined4 *)(iVar5 + 0x3bc0) = 0;
    *(undefined4 *)(iVar5 + 0x3bc8) = 0;
    *(undefined4 *)(iVar5 + 0x3bcc) = 0xffffffff;
    *(undefined4 *)(iVar5 + 0x3bd0) = 0xffffffff;
    *(undefined4 *)(iVar5 + 0x3bd4) = 0xffffffff;
    *(undefined4 *)(iVar5 + 0x3be0) = 0xfffffffe;
  }
LAB_82ec82ec:
  iVar5 = *piVar8;
  local_10c = (undefined4)param_3;
  local_104 = 0;
  FUN_82efcac0(auStack_130,&local_d0,0x20);
  (**(code **)(iVar5 + 0x110))
            (uVar3,param_2,CONCAT44(local_100,uStack_fc),CONCAT44(local_f8,uStack_f4),
             CONCAT44(local_f0,uStack_ec),CONCAT44(local_e8,uStack_e4),CONCAT44(local_e0,uStack_dc),
             CONCAT44(local_d8,uStack_d4));
  return uVar3;
}

