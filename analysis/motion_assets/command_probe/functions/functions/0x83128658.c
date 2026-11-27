// rea decompile_all
// name: FUN_83128658
// address: 0x83128658
// body: available
// range: 0x83128658-0x831288d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 21a0dd0f6d7ec10e9c25d85673df10625779410bb862ec5e7dd15ed52678838a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/command_probe/seeds.tsv (sha256 99725935852a0fad2251f924db61ffe89653eea32474037669ad1b602bf17304: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_83128658(undefined8 param_1,double param_2,undefined8 param_3,ulonglong param_4,int param_5
                 ,int param_6,undefined8 param_7)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  undefined4 *puVar9;
  double extraout_f1;
  double dVar10;
  double dVar11;
  double dVar12;
  undefined1 auStack_100 [8];
  undefined4 local_f8;
  undefined4 local_f4;
  undefined1 auStack_f0 [8];
  ulonglong local_e8;
  undefined1 auStack_e0 [2];
  ushort local_de;
  undefined1 auStack_d0 [208];
  
  FUN_82efc8f0();
  piVar1 = (int *)FUN_82efd1b8();
  uVar7 = 1;
  *piVar1 = (int)param_4;
  piVar1[1] = param_5;
  piVar1[2] = param_6;
  dVar11 = 0.0;
  piVar1[5] = 0;
  piVar1[6] = 1;
  piVar1[4] = 0;
  piVar1[3] = -1;
  piVar1[7] = 1;
  if ((param_4 & 0xffffffff) == 0) goto LAB_82efc940;
  iVar5 = *(int *)((int)param_4 + 0x28);
  if ((iVar5 < 0) || (9 < iVar5)) {
    iVar5 = 0;
  }
  else {
    iVar5 = *(int *)((iVar5 + 0x5f) * 4 + DAT_83574a08);
  }
  dVar10 = extraout_f1;
  iVar2 = func_0x831263f0(param_4 + 0x10);
  if (iVar2 == 0) goto LAB_82efc940;
  func_0x82d84778(auStack_100,*(undefined4 *)(iVar2 + 0x552c),param_7,0);
  func_0x82d86260(*(undefined4 *)(iVar2 + 0x552c),iVar2,auStack_f0);
  piVar3 = (int *)func_0x82ef2718(auStack_d0,DAT_83577768,auStack_f0,auStack_100,
                                  *(undefined4 *)(iVar2 + 0x7248));
  if (piVar3[1] == 2) {
    iVar4 = *piVar3;
  }
  else {
    iVar4 = -1;
  }
  piVar1[3] = iVar4;
  dVar12 = dVar11;
  if (*(int *)(*piVar1 + 0x3f94) != -1) {
    iVar4 = piVar1[1];
    if (iVar4 == 1) {
LAB_83128790:
      local_f8 = 0x22;
      uVar6 = 2;
      local_f4 = 0x23;
    }
    else {
      if (iVar4 != 2) {
        if (iVar4 != 3) goto LAB_8312880c;
        goto LAB_83128790;
      }
      uVar6 = 1;
      local_f8 = 0xe7;
    }
    if (uVar6 != 0) {
      puVar9 = &local_f8;
      uVar8 = uVar6;
      do {
        iVar4 = func_0x831274f0(*piVar1,auStack_e0,*(undefined4 *)(iVar5 + 0x664),
                                *(undefined4 *)(*piVar1 + 0x3f94),*puVar9);
        if (iVar4 != 0) {
          local_e8 = (ulonglong)local_de;
          dVar11 = (double)(float)((double)local_e8 + dVar11);
        }
        uVar8 = uVar8 - 1;
        puVar9 = puVar9 + 1;
      } while (uVar8 != 0);
    }
    dVar11 = (double)(float)(dVar11 / (double)uVar6);
    local_e8 = uVar6;
  }
LAB_8312880c:
  if (piVar1[3] != -1) {
    if (piVar1[2] == 0) {
      local_f8 = 0xe7;
    }
    else {
      if (piVar1[2] != 1) goto LAB_831288b4;
      local_f8 = 0x22;
      uVar7 = 2;
      local_f4 = 0x23;
    }
    if (uVar7 != 0) {
      puVar9 = &local_f8;
      uVar6 = uVar7;
      do {
        iVar5 = func_0x831274f0(*piVar1,auStack_e0,*(undefined4 *)(iVar2 + 0x664),piVar1[3],*puVar9)
        ;
        if (iVar5 != 0) {
          local_e8 = (ulonglong)local_de;
          dVar12 = (double)(float)((double)local_e8 + dVar12);
        }
        uVar6 = uVar6 - 1;
        puVar9 = puVar9 + 1;
      } while (uVar6 != 0);
    }
    dVar12 = (double)(float)(dVar12 / (double)uVar7);
    local_e8 = uVar7;
  }
LAB_831288b4:
  piVar1[4] = (int)((float)(dVar12 + param_2) - (float)(dVar11 + dVar10));
LAB_82efc940:
  FUN_82efd204();
  return;
}

