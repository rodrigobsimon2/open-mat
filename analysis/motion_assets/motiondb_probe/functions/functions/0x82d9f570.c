// rea decompile_all
// name: FUN_82d9f570
// address: 0x82d9f570
// body: available
// range: 0x82d9f570-0x82d9f917 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c01ff6c2f3c1dd81dbd71c743edda4fb2f8b9ac5179bb0c4bc955e4e440a8ed
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motiondb_probe/seeds.tsv (sha256 161fb56e5fec87923707d187b50c28ab72b710e08fd8e14d240364e6bbed9a96: 31 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 30 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82d9f570(undefined8 param_1,undefined8 param_2,int *param_3,int *param_4)

{
  int iVar3;
  int *piVar4;
  int iVar5;
  longlong lVar1;
  int iVar6;
  undefined8 uVar2;
  undefined4 *puVar7;
  undefined8 uVar8;
  longlong lVar9;
  byte bVar10;
  undefined1 local_120 [8];
  undefined1 auStack_118 [8];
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
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined1 auStack_c0 [8];
  undefined1 auStack_b8 [8];
  undefined1 auStack_b0 [176];
  
  iVar3 = FUN_82efc8ec();
  lVar9 = 0;
  func_0x82ef1160(auStack_b8);
  func_0x82d83ce8(auStack_c0);
  iVar6 = *(int *)(iVar3 + 0x664);
  local_110 = 0;
  local_10c = 0;
  local_108 = 0;
  local_104 = 0xffffffff;
  local_100 = 0;
  local_fc = 0;
  local_f4 = 0;
  local_f8 = 0;
  local_f0 = 8;
  local_ec = 1;
  local_e8 = 0;
  local_e4 = 0xffffffff;
  local_e0 = 0;
  local_dc = 0;
  local_d8 = 0;
  local_d4 = 0xffffffff;
  local_d0 = 0xffffffff;
  local_cc = 0xffffffff;
  local_c8 = 0;
  local_c4 = 0;
  if ((iVar6 < 0) || (1 < iVar6)) {
    iVar6 = 0;
  }
  else {
    iVar6 = *(int *)((iVar6 + 1) * 4 + DAT_83574a68);
  }
  if ((iVar6 != -0xe88) &&
     ((((*(short *)(iVar6 + 0xe8a) == 8 || (*(short *)(iVar6 + 0xe8a) == 9)) &&
       (*(int *)(iVar3 + 0x5528) != 0)) && (piVar4 = (int *)func_0x82dbc6d0(), piVar4 != (int *)0x0)
      ))) {
    iVar5 = (**(code **)(*piVar4 + 0x104))();
    if (iVar5 == 0) {
      lVar1 = (**(code **)(*piVar4 + 0x110))(piVar4);
      bVar10 = -(lVar1 != 0) & 0x14;
      goto LAB_82d9f6b8;
    }
  }
  bVar10 = 0;
LAB_82d9f6b8:
  if ((iVar6 == -0xe88) || ((*(short *)(iVar6 + 0xe8a) != 6 && (*(short *)(iVar6 + 0xe8a) != 7)))) {
    uVar8 = 0;
  }
  else {
    uVar8 = 1;
  }
  uVar8 = func_0x82d86ed0(auStack_b0,*(undefined4 *)(iVar3 + 0x552c),param_2,auStack_c0,bVar10,uVar8
                          ,1,0);
  FUN_82efcac0(&local_110,uVar8,0x50);
  iVar6 = func_0x82b9c7e8(iVar3,&local_110);
  if (iVar6 != 0) {
    iVar6 = func_0x82ef14c8(DAT_83577770,*(undefined2 *)(iVar6 + 0x34));
    uVar8 = func_0x82c5d490(iVar3);
    if (iVar6 != 0) {
      func_0x82c5f358(iVar3,*(undefined2 *)(iVar6 + 0xc));
      uVar2 = func_0x82d86ed0(auStack_b0,*(undefined4 *)(iVar3 + 0x552c),1000,auStack_c0,bVar10,0,1,
                              0);
      FUN_82efcac0(&local_110,uVar2,0x50);
      puVar7 = (undefined4 *)func_0x82b9c7e8(iVar3,&local_110);
      if ((puVar7 != (undefined4 *)0x0) && (*(int *)(iVar3 + 0x552c) != 0)) {
        func_0x82d847a8(iVar3,auStack_118);
        iVar5 = FUN_82ef1920(DAT_83577768,auStack_118,*puVar7,*(undefined4 *)(iVar3 + 0x7248));
        if (iVar5 != 0) {
          lVar1 = FUN_82efe768(local_120);
          if (0 < lVar1 + 1) {
            iVar5 = func_0x82ef14c8(DAT_83577770,*(undefined2 *)(puVar7 + 0xd));
            *param_4 = (int)*(short *)(iVar5 + 0xc);
            lVar9 = lVar1 + 1;
          }
        }
      }
      uVar2 = func_0x82d86ed0(auStack_b0,*(undefined4 *)(iVar3 + 0x552c),0x3f2,auStack_c0,bVar10,0,1
                              ,0);
      FUN_82efcac0(&local_110,uVar2,0x50);
      puVar7 = (undefined4 *)func_0x82b9c7e8(iVar3,&local_110);
      if ((puVar7 != (undefined4 *)0x0) && (*(int *)(iVar3 + 0x552c) != 0)) {
        func_0x82d847a8(iVar3,auStack_118);
        iVar5 = FUN_82ef1920(DAT_83577768,auStack_118,*puVar7,*(undefined4 *)(iVar3 + 0x7248));
        if (iVar5 != 0) {
          lVar1 = FUN_82efe768(local_120);
          if ((int)lVar9 < (int)(lVar1 + 1)) {
            iVar5 = func_0x82ef14c8(DAT_83577770,*(undefined2 *)(puVar7 + 0xd));
            *param_4 = (int)*(short *)(iVar5 + 0xc);
            lVar9 = lVar1 + 1;
          }
        }
      }
      if ((int)lVar9 != 0) {
        *param_3 = (int)*(short *)(iVar6 + 0xc);
      }
    }
    func_0x82c5f358(iVar3,uVar8);
  }
  return lVar9;
}

