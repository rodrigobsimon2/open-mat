// rea decompile_all
// name: FUN_822c6af0
// address: 0x822c6af0
// body: available
// range: 0x822c6af0-0x822c6cf3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822c6af0(void)

{
  ushort uVar1;
  uint uVar2;
  int *piVar4;
  int iVar5;
  ulonglong uVar3;
  int iVar6;
  int *piVar7;
  uint uVar8;
  double dVar9;
  int aiStack_1e0 [120];
  
  piVar4 = (int *)FUN_82efc8fc();
  if ((piVar4[2] & 0x400000U) != 0) {
    *piVar4 = 0x18;
    piVar4[2] = piVar4[2] & 0xffafffff;
  }
  iVar6 = DAT_83574a0c;
  uVar1 = *(ushort *)((int)piVar4 + 0x16);
  uVar8 = 0;
  piVar7 = piVar4 + 0x13;
  while ((((uVar2 = 1 << (uVar8 & 0x3f), (uVar2 & uVar1) != 0 || (*piVar7 != 0)) ||
          (iVar5 = func_0x822281d0(iVar6,uVar8), iVar5 == -1)) ||
         (*(int *)((iVar5 + 6) * 4 + iVar6) == 0))) {
    uVar8 = uVar8 + 1;
    piVar7 = piVar7 + 1;
    if (9 < (int)uVar8) {
      *piVar4 = *piVar4 + 1;
      return;
    }
  }
  iVar5 = func_0x822281d0(iVar6,uVar8);
  if (iVar5 == -1) {
    iVar6 = 0;
  }
  else {
    iVar6 = *(int *)((iVar5 + 6) * 4 + iVar6);
  }
  piVar7 = piVar4 + uVar8 * 99 + 0x27;
  dVar9 = 1.0;
  if (*piVar7 < 0) {
    if (DAT_83576fc8 == 0) goto LAB_822c6cdc;
    func_0x82edbbd8(DAT_83576fc8,*(int *)(iVar6 + 0x18) / 100,&stack0x00000000 + -0x1e0,1);
    piVar7 = (int *)(&stack0x00000000 + -0x1e0);
  }
  else if (piVar7 == (int *)0x0) goto LAB_822c6cdc;
  if (((float)piVar7[0x61] < 0.5) || (2.0 <= (float)piVar7[0x61])) {
    piVar7[0x61] = (int)(float)dVar9;
  }
  piVar7[0x62] = piVar7[0x61];
  uVar3 = func_0x82220188(0x2dd0);
  if ((uVar3 & 0xffffffff) == 0) {
    iVar5 = 0;
  }
  else {
    iVar5 = func_0x82b65d38(uVar3,*(undefined4 *)(iVar6 + 0x14),*(undefined4 *)(iVar6 + 0x18),
                            0xffffffffffffffff);
  }
  piVar4[uVar8 + 0x13] = iVar5;
  if (iVar5 != 0) {
    *(undefined4 *)(iVar5 + 0x680) = 9;
    func_0x82b65288(dVar9,piVar4[uVar8 + 0x13],iVar6,DAT_835749a8,piVar7,
                    *(undefined4 *)(iVar6 + 0x28),0xffffffff83570000,0,0);
  }
LAB_822c6cdc:
  *(ushort *)((int)piVar4 + 0x16) = *(ushort *)((int)piVar4 + 0x16) | (ushort)uVar2;
  return;
}

