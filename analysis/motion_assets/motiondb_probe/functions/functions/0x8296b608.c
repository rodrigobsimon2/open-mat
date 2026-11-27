// rea decompile_all
// name: FUN_8296b608
// address: 0x8296b608
// body: available
// range: 0x8296b608-0x8296bac7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c01ff6c2f3c1dd81dbd71c743edda4fb2f8b9ac5179bb0c4bc955e4e440a8ed
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motiondb_probe/seeds.tsv (sha256 161fb56e5fec87923707d187b50c28ab72b710e08fd8e14d240364e6bbed9a96: 31 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 30 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8296b608(undefined8 param_1,longlong param_2,ulonglong param_3,undefined8 param_4,
                 longlong param_5,undefined4 *param_6,undefined8 param_7)

{
  undefined4 uVar1;
  longlong lVar2;
  short sVar5;
  int iVar3;
  int iVar4;
  longlong lVar6;
  int iVar7;
  int *piVar8;
  undefined8 uVar9;
  undefined1 local_90;
  undefined1 local_8f;
  undefined1 local_8e;
  undefined1 local_8d;
  undefined1 local_8c;
  undefined1 local_8b;
  undefined4 local_80 [2];
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  
  lVar2 = FUN_82efc8e8();
  if ((DAT_83574928 == 8) || (iVar7 = DAT_83574a08, DAT_83574928 == 9)) {
    iVar7 = 0;
  }
  if (((int)param_2 < 0) || (9 < (int)param_2)) {
    piVar8 = (int *)0x0;
  }
  else {
    piVar8 = *(int **)((int)((param_2 + 0x5fU & 0xffffffff) << 2) + iVar7);
  }
  iVar7 = param_6[3];
  if (((*(int *)(iVar7 + 8) == 1) || (*(int *)(iVar7 + 8) == 2)) &&
     ((*(uint *)(iVar7 + 0x20) & 1) != 0)) {
    lVar2 = param_5 * 0x19c + lVar2;
    *(int *)((int)lVar2 + 4) = *(char *)(param_6[2] + 0xf) + -0x2f;
  }
  else {
    lVar2 = param_5 * 0x19c + lVar2;
    *(undefined4 *)((int)lVar2 + 4) = 0;
  }
  iVar3 = DAT_8344a8ac;
  uVar1 = *(undefined4 *)(DAT_8344a8ac + 0x5dc);
  func_0x82b29b88(DAT_8344a8ac,1);
  func_0x82b29c10(iVar3,0x5e77116f);
  if (param_6[6] == 0) {
    sVar5 = func_0x82c5d3e8(piVar8);
    iVar4 = (**(code **)(*piVar8 + 0x180))(piVar8);
    if (((iVar4 == 0) || ((int)param_4 != 5)) ||
       (((((sVar5 != 0xd0 && ((sVar5 != 0xd1 && (sVar5 != 0xd2)))) && (sVar5 != 0xd3)) &&
         ((((sVar5 != 0xd4 && (sVar5 != 0xd5)) && (sVar5 != 0xd6)) &&
          ((sVar5 != 0xd7 && (sVar5 != 0xd8)))))) &&
        (((sVar5 != 0xd9 && ((sVar5 != 0xda && (sVar5 != 0xdb)))) &&
         ((sVar5 != 0xf0 &&
          ((((sVar5 != 0xf1 && (sVar5 != 0xf2)) && (sVar5 != 0xf3)) &&
           (((sVar5 != 0xf6 && (sVar5 != 0xf7)) && ((sVar5 != 0xf8 && (sVar5 != 0xf9)))))))))))))) {
      iVar4 = func_0x82908aa8(param_6[4]);
      if (iVar4 == 0) {
        uVar9 = func_0x82b29cb0(iVar3,0x4edd0daf,0);
        func_0x82b29d10(iVar3,0x139,uVar9);
        uVar9 = 0x4edd0dae;
      }
      else {
        uVar9 = func_0x82b29cb0(iVar3,0x4edd0dae,0);
        func_0x82b29d10(iVar3,0x139,uVar9);
        uVar9 = 0x4edd0daf;
      }
    }
    else {
      uVar9 = func_0x82b29cb0(iVar3,0x4edd0dae,0);
      func_0x82b29d10(iVar3,0x139,uVar9);
      uVar9 = 0x4edd0daf;
    }
    uVar9 = func_0x82b29cb0(iVar3,uVar9,0);
  }
  else {
    uVar9 = 0xffffffff82004128;
    func_0x82b29d10(iVar3,0x139,0xffffffff82004128);
  }
  func_0x82b29d10(iVar3,0x13a,uVar9);
  func_0x82b29b88(iVar3,uVar1);
  iVar3 = func_0x82b48440(*(undefined4 *)(piVar8[0x109b] + 0x414));
  if (iVar3 == 2) {
    uVar9 = func_0x82b9a478(piVar8,0);
    func_0x82ef9638(local_80,param_6[4],param_3,uVar9);
    iVar3 = func_0x82a77658(local_80);
    if (iVar3 == 0) {
      func_0x82ef9638(local_80,param_6[4],param_3,*(char *)(param_6[4] + 3) == '1');
      local_90 = 0;
      local_8f = 0;
      local_8e = 0;
      local_8d = 0;
      local_8c = 0;
      local_8b = 0;
      func_0x82ef9098(local_80,&local_90);
      iVar7 = piVar8[0x1c92];
      iVar3 = FUN_82ef17a8(DAT_83577768,&local_90,iVar7);
      iVar7 = *(int *)((iVar3 + 1) * 0x20 + iVar7);
      if (iVar7 != 0) {
        iVar4 = func_0x82908050(param_2,iVar3);
        if (iVar4 == 0) {
          uVar9 = FUN_82ef1dd0(DAT_8357776c,iVar7,param_7,1);
        }
        else {
          uVar9 = func_0x82908128(param_2,iVar7,param_7,iVar3,1,1);
        }
        func_0x827a0a78(lVar2 + 8,0x80,uVar9);
      }
      *(int *)((int)lVar2 + 0x188) = iVar3;
      goto LAB_8296ba28;
    }
  }
  iVar3 = func_0x82908050(param_2,*param_6);
  if (iVar3 == 0) {
    uVar9 = FUN_82ef1dd0(DAT_8357776c,iVar7,param_7,0);
  }
  else {
    uVar9 = func_0x82908128(param_2,iVar7,param_7,*param_6,1,0);
  }
  func_0x827a0a78(lVar2 + 8,0x80,uVar9);
  *(undefined4 *)((int)lVar2 + 0x188) = *param_6;
LAB_8296ba28:
  local_80[0] = 0;
  local_78 = 0;
  local_74 = 0;
  local_70 = 0;
  local_6c = 0;
  uVar9 = func_0x82b48440(*(undefined4 *)(piVar8[0x109b] + 0x414));
  if (((*(uint *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
     (((int)param_3 < 0 || (*(int *)(DAT_8357498c + 4) <= (int)param_3)))) {
    lVar6 = 0;
  }
  else {
    lVar6 = (param_3 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
  }
  func_0x82909220(param_2,param_6[4],piVar8,lVar6,param_4,lVar2 + 0x108,0x40,uVar9);
  return;
}

