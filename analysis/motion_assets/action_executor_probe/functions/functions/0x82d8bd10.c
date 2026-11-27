// rea decompile_all
// name: FUN_82d8bd10
// address: 0x82d8bd10
// body: available
// range: 0x82d8bd10-0x82d8c137 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: af3a26b0031e67cbfffdd72a0498c6ef40c9fe47257d062346913ec4935d6fab
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/action_executor_probe/seeds.tsv (sha256 b6a16685feb7c429ddca7a8535072c46a9d63aef5a0af432f7e3b3f81987e43d: 13 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d8bd10(undefined8 param_1,int param_2,int param_3)

{
  bool bVar1;
  int *piVar2;
  int iVar3;
  char cVar4;
  undefined4 uVar5;
  int *piVar6;
  double dVar7;
  double dVar8;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined1 auStack_90 [8];
  int local_88;
  
  piVar2 = (int *)FUN_82efc900();
  iVar3 = (**(code **)(*piVar2 + 0xbc))();
  if ((iVar3 < 0) || (9 < iVar3)) {
    iVar3 = 0;
  }
  else {
    iVar3 = *(int *)((iVar3 + 0x5f) * 4 + DAT_83574a08);
    if ((iVar3 != 0) && (*(int *)(iVar3 + 0x3288) != 0)) {
      return 2;
    }
  }
  if (DAT_8333b2d4 != 0) {
    DAT_8333b2d4 = 0;
    return 0;
  }
  if ((((DAT_83574a08 == 0) || (piVar2[0xbb9] < 0)) ||
      ((*(uint *)(DAT_83574a08 + 0x39d8) & 1 << (piVar2[0xbb9] & 0x3fU)) == 0)) || (param_2 != 0)) {
LAB_82d8bdf0:
    if ((iVar3 != 0) && (*(int *)(iVar3 + 0x667c) != 0)) {
      return 2;
    }
  }
  else if (iVar3 != 0) {
    if (*(int *)(iVar3 + 0x38d4) < 2) {
      return 0;
    }
    goto LAB_82d8bdf0;
  }
  if ((param_3 != 2) && (iVar3 = func_0x82ba5410(piVar2), iVar3 != 0)) {
    return 0;
  }
  iVar3 = (**(code **)(*piVar2 + 0xbc))(piVar2);
  if ((iVar3 < 0) || (9 < iVar3)) {
    uVar5 = 0;
  }
  else {
    uVar5 = *(undefined4 *)((iVar3 + 0x5f) * 4 + DAT_83574a08);
  }
  if (piVar2[0xe2f] != 0) {
    iVar3 = func_0x82efb568(DAT_83577bfc,uVar5,piVar2);
    if (iVar3 == 1) {
      return 2;
    }
    if (iVar3 == 2) {
      if (DAT_8344ac98 == 0) {
        return 0;
      }
      func_0x82b89528(DAT_8344ac98,piVar2[0x199],1);
      return 0;
    }
  }
  iVar3 = func_0x82b9ed88(piVar2,10,1,1);
  if (iVar3 != 0) {
    FUN_82efcac0(auStack_90,(ulonglong)(uint)piVar2[0x1bc5] + 0x330,0x50);
    iVar3 = func_0x822c1278(piVar2,auStack_90);
    if ((iVar3 != 0) &&
       (((*(short *)(iVar3 + 10) == 0x25e || (*(short *)(iVar3 + 10) == 0x26e)) ||
        (*(short *)(iVar3 + 8) == 0x1fa)))) {
      if (local_88 / 10 == 1) {
        return 0;
      }
      if (local_88 == 0x14) {
        return 0;
      }
    }
  }
  dVar8 = 1.0;
  if ((1.0 < (float)piVar2[0x1d12]) && (iVar3 = func_0x822c2840(piVar2), iVar3 != 0)) {
    if (*(short *)(iVar3 + 2) == 2) {
      iVar3 = func_0x82edbf90(DAT_83576fd0,0x8c);
      if (iVar3 != 0) {
        return 0;
      }
    }
    else if ((((*(short *)(iVar3 + 2) == 3) || (*(short *)(iVar3 + 4) == 0x11)) ||
             (*(short *)(iVar3 + 4) == 8)) &&
            (iVar3 = func_0x82edbf90(DAT_83576fd0,0xa2), iVar3 != 0)) {
      return 0;
    }
  }
  iVar3 = func_0x82ba5228(piVar2);
  if (iVar3 == 0) {
    return 2;
  }
  if (*(uint *)(iVar3 + 0xb64) < 2) {
    return 0;
  }
  if (*(uint *)(iVar3 + 0xb64) != 2) {
    return 2;
  }
  local_e0 = 0;
  local_dc = 0;
  local_d8 = 0;
  local_d4 = 0xffffffff;
  local_b4 = 0xffffffff;
  bVar1 = false;
  local_a4 = 0xffffffff;
  local_a0 = 0xffffffff;
  local_d0 = 0;
  local_9c = 0xffffffff;
  local_c4 = 0;
  local_cc = 0;
  local_c8 = 0;
  local_c0 = 8;
  local_bc = 1;
  local_b8 = 0;
  local_b0 = 0;
  local_ac = 0;
  local_a8 = 0;
  local_98 = 0;
  local_94 = 0;
  func_0x822c1278(piVar2,(ulonglong)(uint)piVar2[0x1bb9] + 0x330);
  iVar3 = func_0x82b6dfa8();
  if (iVar3 == 0) {
    cVar4 = func_0x82904660(piVar2 + 0x1675);
    if (cVar4 == '\0') goto LAB_82d8c0c0;
    func_0x822c1278(piVar2,piVar2 + 0x1675);
    iVar3 = func_0x82b6dfa8();
    if (iVar3 == 0) goto LAB_82d8c0c0;
    piVar6 = piVar2 + 0x1675;
  }
  else {
    piVar6 = (int *)(piVar2[0x1bb9] + 0x330);
  }
  FUN_82efcac0(&local_e0,piVar6,0x50);
LAB_82d8c0c0:
  cVar4 = func_0x82904660(&local_e0);
  if (((cVar4 != '\0') && (iVar3 = func_0x82b9c870(piVar2,&local_e0), iVar3 != 0)) &&
     ((*(uint *)(iVar3 + 0x48) & 0xf000) == 0)) {
    bVar1 = true;
  }
  dVar7 = (double)func_0x82edbfd8(DAT_83576fd0,0x50);
  if ((dVar7 == dVar8) && (bVar1)) {
    return 2;
  }
  return 1;
}

