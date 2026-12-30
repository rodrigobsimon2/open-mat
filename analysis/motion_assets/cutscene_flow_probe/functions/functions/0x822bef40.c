// rea decompile_all
// name: FUN_822bef40
// address: 0x822bef40
// body: available
// range: 0x822bef40-0x822bf263 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822bef40(undefined8 param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4,
                 undefined8 param_5)

{
  float fVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  ushort uVar5;
  int iVar6;
  int *piVar7;
  int iVar9;
  uint uVar10;
  int iVar11;
  ulonglong uVar8;
  undefined4 uVar12;
  ulonglong uVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  short *psVar17;
  longlong lVar18;
  ulonglong uVar19;
  undefined1 auStack_1a0 [32];
  undefined1 auStack_180 [32];
  undefined1 auStack_160 [352];
  
  iVar9 = FUN_82efc8f0();
  if ((param_2 & 0xffffffff) == 0) {
    return;
  }
  if ((param_3 & 0xffffffff) == 0) {
    return;
  }
  if ((int)param_4 < 0) {
    return;
  }
  if (*(int *)(iVar9 + 0xc) <= (int)param_4) {
    return;
  }
  iVar14 = (int)param_5;
  if (iVar14 < 0) {
    return;
  }
  lVar18 = (param_4 & 0x1fffffff) * 8;
  uVar10 = func_0x822bb478(lVar18 + (ulonglong)*(uint *)(iVar9 + 0x444));
  if ((int)(uVar10 & 0xffff) <= iVar14) {
    return;
  }
  iVar11 = func_0x822bc510(iVar9,param_4,param_5);
  if (iVar11 == 0) {
    return;
  }
  uVar8 = func_0x822bc480(iVar9);
  if ((int)uVar8 < 0) {
    uVar8 = (ulonglong)DAT_835748f4;
  }
  uVar10 = (int)DAT_835748f8 / 100 + ((int)DAT_835748f8 >> 0x1f);
  FUN_82efe788(auStack_160,0xffffffff8200f49c,
               (ulonglong)DAT_835748f8 +
               ((longlong)(int)uVar10 + (ulonglong)(uVar10 >> 0x1f)) * -100 + uVar8 * 100);
  iVar11 = (int)param_3;
  uVar19 = (ulonglong)*(uint *)(iVar11 + 0xc);
  uVar12 = (**(code **)(*(int *)param_2 + 0xc))
                     (param_2,4,auStack_160,uVar19 - 1,uVar19,uVar19,1,0xffffffffffffffff);
  *(undefined4 *)(iVar11 + 0x754) = uVar12;
  piVar7 = (int *)(*(int *)((int)lVar18 + *(int *)(iVar9 + 0x444) + 4) + iVar14 * 0x40);
  iVar9 = piVar7[1];
  if ((DAT_835748fc == 2) || (DAT_835748fc == 3)) {
    uVar13 = 0xffffffffffffffff;
  }
  else {
    uVar13 = uVar8;
    if (0x13 < (int)uVar8) {
      fVar1 = 0.0;
      *(undefined4 *)(iVar11 + 0x9b0) = 0;
      *(undefined4 *)(iVar11 + 0x9b4) = 0;
      *(undefined4 *)(iVar11 + 0x9b8) = 0;
      *(undefined4 *)(iVar11 + 0x9bc) = 0x3f800000;
LAB_822bf1d0:
      *(float *)(iVar11 + 0x9c0) = fVar1;
      goto LAB_822bf1d4;
    }
  }
  iVar14 = 0;
  if (*(byte *)(*piVar7 + 0xb) != 0) {
    iVar6 = piVar7[0xc];
    iVar16 = 0;
    iVar15 = iVar6;
    do {
      if (((int)((uint)*(ushort *)(iVar15 + 6) << 0x19 | (uint)(*(ushort *)(iVar15 + 6) >> 7)) >>
           0x19 == (int)uVar13) || ((int)uVar13 < 0)) {
        psVar17 = (short *)(iVar14 * 8 + iVar6);
        sVar2 = *psVar17;
        sVar3 = psVar17[1];
        sVar4 = psVar17[2];
        *(undefined4 *)(iVar11 + 0x9bc) = 0x3f800000;
        *(float *)(iVar11 + 0x9b0) = (float)(longlong)sVar2;
        *(float *)(iVar11 + 0x9b8) = (float)(longlong)sVar3;
        *(float *)(iVar11 + 0x9b4) = -(float)(longlong)sVar4;
        uVar5 = psVar17[3];
        *(undefined4 *)(iVar11 + 0x9c4) = 0;
        fVar1 = (float)(longlong)((int)((uint)uVar5 << 0x10) >> 0x17) * 0.017453292;
        goto LAB_822bf1d0;
      }
      iVar14 = iVar14 + 1;
      iVar16 = iVar16 + 8;
      iVar15 = iVar16 + iVar6;
    } while (iVar14 < (int)(uint)*(byte *)(*piVar7 + 0xb));
  }
  *(undefined4 *)(iVar11 + 0x9c4) = 1;
LAB_822bf1d4:
  if (*(short *)(iVar9 + 0xe) == -1) {
    *(undefined4 *)(iVar11 + 0x800) = 0;
  }
  else {
    FUN_82efe788(auStack_1a0,0xffffffff8200f48c);
    FUN_82efe788(auStack_180,0xffffffff8200f494,auStack_160,auStack_1a0);
    uVar12 = (**(code **)(*(int *)param_2 + 0xc))
                       (param_2,8,auStack_180,0xffffffffffffffff,uVar19 + 1,uVar19,1,
                        uVar8 * 1000 + (longlong)*(short *)(iVar9 + 0xe));
    *(undefined4 *)(iVar11 + 0x800) = uVar12;
  }
  return;
}

