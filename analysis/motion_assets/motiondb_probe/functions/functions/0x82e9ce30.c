// rea decompile_all
// name: FUN_82e9ce30
// address: 0x82e9ce30
// body: available
// range: 0x82e9ce30-0x82e9d0c7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c01ff6c2f3c1dd81dbd71c743edda4fb2f8b9ac5179bb0c4bc955e4e440a8ed
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motiondb_probe/seeds.tsv (sha256 161fb56e5fec87923707d187b50c28ab72b710e08fd8e14d240364e6bbed9a96: 31 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 30 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82e9ce30(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  int iVar6;
  undefined8 uVar5;
  undefined2 uVar7;
  undefined4 *puVar8;
  undefined1 auStack_130 [3];
  undefined1 local_12d;
  undefined1 auStack_12c [2];
  undefined1 local_12a;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 auStack_d0 [20];
  undefined1 auStack_80 [128];
  
  uVar4 = FUN_82efc908();
  iVar6 = func_0x82b44780(DAT_83574a08);
  piVar2 = (int *)param_2;
  if ((((iVar6 != 0) || (iVar6 = func_0x82b446c0(DAT_83574a08), iVar6 != 0)) ||
      (*(int *)(piVar2[1] + 0x39ec) != 0)) && (iVar6 = func_0x82ba3148(piVar2[1]), iVar6 != 6)) {
    func_0x82c5ec60(piVar2[1],0);
    (**(code **)(*piVar2 + 0x50))(uVar4,param_2);
    return uVar4;
  }
  iVar6 = piVar2[1];
  local_120 = 0;
  local_11c = 0;
  local_110 = 0;
  local_104 = 0;
  local_118 = 0;
  local_114 = 0xffffffff;
  local_10c = 0;
  local_108 = 0;
  local_100 = 8;
  local_fc = 1;
  local_f8 = 0;
  local_f4 = 0xffffffff;
  local_f0 = 0;
  local_ec = 0;
  local_e8 = 0;
  local_e4 = 0xffffffff;
  local_e0 = 0xffffffff;
  local_dc = 0xffffffff;
  local_d8 = 0;
  local_d4 = 0;
  FUN_82efcac0(auStack_d0,(ulonglong)*(uint *)(iVar6 + 0x6ee4) + 0x330,0x50);
  iVar6 = func_0x822c1278(iVar6,auStack_d0);
  if (iVar6 != 0) {
    if (((*(short *)(iVar6 + 10) == 0x25e) || (*(short *)(iVar6 + 10) == 0x26e)) ||
       ((sVar1 = *(short *)(iVar6 + 2), sVar1 == 8 || ((sVar1 == 9 || (sVar1 == 0xe)))))) {
      puVar8 = auStack_d0;
      goto LAB_82e9d0b0;
    }
    sVar1 = *(short *)(iVar6 + 6);
    if ((sVar1 == 0x191) || (sVar1 == 0x1a2)) {
      if ((*(int *)(piVar2[1] + 0x2c94) == 0) && (*(int *)(piVar2[1] + 0x2c98) == 0)) {
        uVar5 = (**(code **)(*piVar2 + 400))(param_2,sVar1 == 0x1a2);
        func_0x82b7fe00(auStack_80,&local_120,uVar5);
        local_108 = (**(code **)(*(int *)piVar2[1] + 0x180))();
      }
      puVar8 = &local_120;
      goto LAB_82e9d0b0;
    }
  }
  func_0x82ef1160(auStack_12c);
  uVar3 = DAT_83576fe8;
  iVar6 = piVar2[1];
  uVar7 = func_0x82c5d490(iVar6);
  func_0x82edb008(uVar3,auStack_130,uVar7,iVar6,0);
  local_12d = 0x31;
  local_12a = 0x39;
  uVar5 = FUN_82ef2718(auStack_80,DAT_83577768,auStack_130,auStack_12c,
                       *(undefined4 *)(iVar6 + 0x7248));
  FUN_82efcac0(&local_120,uVar5,0x50);
  local_108 = (**(code **)(*(int *)piVar2[1] + 0x180))();
  (**(code **)(*piVar2 + 0xd8))(param_2);
  puVar8 = &local_120;
LAB_82e9d0b0:
  FUN_82efcac0(uVar4,puVar8,0x50);
  return uVar4;
}

