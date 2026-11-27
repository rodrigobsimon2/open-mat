// rea decompile_all
// name: FUN_82db2068
// address: 0x82db2068
// body: available
// range: 0x82db2068-0x82db249f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b1c5fa0b8d9f53cdaea659a5e6191c03583142604104f35a9959a1fa467fff4f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82db22f4 to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82db2430 to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82db249c to 0x82efc948 FUN_82efc948 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/cmd_map_final_probe/seeds.tsv (sha256 2e15699a3922fc31aa0bad21911537b31ca089b1fedf4771662a6967836a5136: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82db2068(undefined8 param_1,undefined8 param_2,undefined8 param_3,int param_4)

{
  uint uVar1;
  undefined4 *puVar4;
  longlong lVar2;
  undefined8 uVar3;
  char cVar6;
  int iVar5;
  int *piVar7;
  undefined1 auStack_140 [4];
  undefined4 local_13c;
  undefined4 local_134;
  undefined1 auStack_f0 [4];
  undefined4 local_ec;
  undefined4 local_e4;
  undefined1 auStack_a0 [160];
  
  puVar4 = (undefined4 *)FUN_82efc8f8();
  piVar7 = (int *)param_2;
  lVar2 = (**(code **)(*piVar7 + 0x2c))(param_2,param_3);
  uVar3 = func_0x82db0a28(param_2,lVar2 != 0);
  func_0x82d87218(auStack_140,*(undefined4 *)(piVar7[1] + 0x552c),piVar7[1],param_3,uVar3,0);
  cVar6 = func_0x82904660(auStack_140);
  if (cVar6 != '\0') {
    lVar2 = func_0x82d726f8(*(undefined4 *)(piVar7[1] + 0x5158),0x800000);
    iVar5 = func_0x822c1278(piVar7[1],auStack_140);
    if ((iVar5 != 0) && ((*(short *)(iVar5 + 10) == 0x25e || (*(short *)(iVar5 + 10) == 0x26e)))) {
      uVar1 = *(uint *)(*(int *)(piVar7[1] + 0x426c) + 0x2a8);
      if ((((uVar1 & 0x20000000) != 0) ||
          (((uVar1 & 0x10000000) != 0 || (*(int *)(piVar7[1] + 0x3084) != -1)))) &&
         ((iVar5 = func_0x82d72898(param_3,0xd80000), iVar5 != 0 &&
          ((iVar5 = func_0x82d71d70(param_3,0xd80000), iVar5 == 0 &&
           (iVar5 = func_0x82d72a08(param_3), iVar5 == 2000)))))) {
        local_13c = 0;
        local_134 = 0xffffffff;
      }
    }
    if (lVar2 != 0) goto LAB_82db22f8;
  }
  func_0x82db1918(auStack_f0,piVar7[1],param_3);
  iVar5 = func_0x822c1278(piVar7[1],auStack_f0);
  if ((iVar5 != 0) && ((*(short *)(iVar5 + 10) == 0x25e || (*(short *)(iVar5 + 10) == 0x26e)))) {
    uVar1 = *(uint *)(*(int *)(piVar7[1] + 0x426c) + 0x2a8);
    if ((((uVar1 & 0x20000000) != 0) ||
        (((uVar1 & 0x10000000) != 0 || (*(int *)(piVar7[1] + 0x3084) != -1)))) &&
       ((iVar5 = func_0x82d72898(param_3,0xd80000), iVar5 != 0 &&
        ((iVar5 = func_0x82d71d70(param_3,0xd80000), iVar5 == 0 &&
         (iVar5 = func_0x82d72a08(param_3), iVar5 == 2000)))))) {
      local_ec = 0;
      local_e4 = 0xffffffff;
    }
  }
  cVar6 = func_0x82904660(auStack_f0);
  if (cVar6 != '\0') {
    if (param_4 == 0) {
      if ((((~*(uint *)(*(int *)(piVar7[1] + 0x426c) + 0x1b4) & 0x180000) == 0) &&
          (iVar5 = func_0x82d726f8(param_3,0xd80000), iVar5 != 0)) &&
         (iVar5 = func_0x82d70fb0(param_3), iVar5 == 1)) {
        *(undefined4 *)(piVar7[1] + 0x319c) = 1;
      }
      uVar3 = func_0x82c8c648(auStack_a0,piVar7[1],auStack_f0);
      FUN_82efcac0(auStack_f0,uVar3,0x50);
    }
    FUN_82efcac0(puVar4,auStack_f0,0x50);
    FUN_82efc948(puVar4);
    return;
  }
LAB_82db22f8:
  cVar6 = func_0x82904660(auStack_140);
  if (cVar6 != '\0') {
    if (param_4 == 0) {
      if ((((~*(uint *)(*(int *)(piVar7[1] + 0x426c) + 0x1b4) & 0x180000) == 0) &&
          (iVar5 = func_0x82d726f8(param_3,0xd80000), iVar5 != 0)) &&
         (iVar5 = func_0x82d70fb0(param_3), iVar5 == 1)) {
        *(undefined4 *)(piVar7[1] + 0x319c) = 1;
      }
      uVar3 = func_0x82c8c648(auStack_a0,piVar7[1],auStack_140);
      FUN_82efcac0(auStack_140,uVar3,0x50);
    }
    if (((int)param_3 == 1000) || ((int)param_3 == 0x3f2)) {
      iVar5 = piVar7[1];
      FUN_82efcac0(auStack_a0,auStack_140,0x50);
      if (((iVar5 != 0) && (iVar5 = func_0x822c1278(iVar5,auStack_a0), iVar5 != 0)) &&
         ((*(short *)(iVar5 + 10) == 0x25f || (*(short *)(iVar5 + 10) == 0x26b)))) {
        iVar5 = func_0x82ec55c0(param_2);
        iVar5 = *(int *)(iVar5 + 0x664);
        if ((-1 < iVar5) && (iVar5 < 2)) {
          iVar5 = *(int *)((iVar5 + 1) * 4 + DAT_83574a68);
          if (iVar5 != 0) {
            func_0x82bb59f8(iVar5,0x13,0);
          }
        }
      }
    }
    FUN_82efcac0(puVar4,auStack_140,0x50);
    FUN_82efc948(puVar4);
    return;
  }
  *puVar4 = 0xffffffff;
  puVar4[2] = 0;
  puVar4[3] = 0xffffffff;
  puVar4[1] = 2;
  puVar4[5] = 0;
  puVar4[6] = 0;
  puVar4[4] = 0;
  puVar4[8] = 8;
  puVar4[7] = 0;
  puVar4[9] = 1;
  puVar4[10] = 0;
  puVar4[0xb] = 0xffffffff;
  puVar4[0xc] = 0;
  puVar4[0xd] = 0;
  puVar4[0xe] = 0;
  puVar4[0xf] = 0xffffffff;
  puVar4[0x10] = 0xffffffff;
  puVar4[0x11] = 0xffffffff;
  puVar4[0x12] = 0;
  puVar4[0x13] = 0;
  FUN_82efc948(puVar4);
  return;
}

