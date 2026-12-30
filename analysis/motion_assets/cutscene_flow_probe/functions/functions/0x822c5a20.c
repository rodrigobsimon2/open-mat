// rea decompile_all
// name: FUN_822c5a20
// address: 0x822c5a20
// body: available
// range: 0x822c5a20-0x822c5c8b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822c5a20(undefined8 param_1,longlong param_2,short *param_3)

{
  byte bVar1;
  short sVar2;
  uint uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  longlong lVar7;
  
  iVar5 = FUN_82efc900();
  piVar4 = (int *)param_2;
  *piVar4 = -1;
  piVar4[3] = 0;
  piVar4[6] = 0;
  piVar4[7] = 0;
  piVar4[1] = -1;
  param_2 = param_2 + 0x1c;
  lVar7 = 10;
  piVar4[2] = -1;
  piVar4[4] = -1;
  piVar4[5] = -1;
  do {
    param_2 = param_2 + 4;
    *(undefined4 *)param_2 = 0;
    lVar7 = lVar7 + -1;
  } while (lVar7 != 0);
  piVar4[0x12] = 0;
  *(undefined1 *)(piVar4 + 0x13) = 0;
  piVar4[0x14] = 0;
  piVar4[0x15] = 0;
  piVar4[0x16] = 0;
  piVar4[0x17] = 0;
  piVar4[0x18] = 0;
  piVar4[0x19] = 0;
  piVar4[0x1a] = 0;
  piVar4[0x1b] = 0;
  piVar4[0x1c] = -1;
  piVar4[0x1d] = 0;
  piVar4[0x1e] = 0;
  piVar4[0x1f] = -1;
  piVar4[0x20] = 0;
  piVar4[0x21] = -1;
  sVar2 = *param_3;
  iVar6 = (int)sVar2;
  if (sVar2 == 0x1b9) {
    if (*(int *)(iVar5 + 0x15c) == 0) {
      iVar6 = 0x1c3;
    }
  }
  else if (sVar2 == 0x1b8) {
    if (*(int *)(iVar5 + 0x15c) == 0) {
      iVar6 = 0x1c2;
    }
  }
  else if ((sVar2 == 0x988) && (*(int *)(iVar5 + 0x15c) == 0)) {
    iVar6 = 0x989;
  }
  *piVar4 = iVar6;
  iVar6 = FUN_822c5050(iVar5,param_3[1]);
  piVar4[1] = iVar6;
  piVar4[2] = -1;
  uVar3 = *(uint *)(param_3 + 6);
  piVar4[4] = -1;
  piVar4[5] = -1;
  piVar4[3] = (uVar3 >> 0x1b & 2 | uVar3 >> 0x1e & 1) << 1 | uVar3 >> 0x1d & 1;
  iVar6 = func_0x822c4720(iVar5,*(undefined1 *)(param_3 + 4));
  piVar4[6] = iVar6;
  piVar4[7] = (int)*(char *)(param_3 + 5);
  iVar6 = 0;
  bVar1 = *(byte *)((int)param_3 + 9);
  if (bVar1 < 5) {
    if ((((bVar1 == 1) || (bVar1 == 2)) || (bVar1 == 3)) || (bVar1 != 0)) {
      iVar6 = 1;
    }
    else {
      iVar6 = 0;
    }
  }
  piVar4[0x12] = iVar6;
  *(undefined1 *)(piVar4 + 0x13) = *(undefined1 *)((int)param_3 + 9);
  piVar4[0x14] = *(uint *)(param_3 + 6) >> 0x1b & 1;
  piVar4[0x15] = *(uint *)(param_3 + 6) >> 0x1a & 1;
  piVar4[0x16] = *(uint *)(param_3 + 6) >> 0x1f;
  piVar4[0x17] = 0;
  piVar4[0x1c] = -1;
  iVar6 = FUN_822c4800(iVar5,*(undefined1 *)(param_3 + 3));
  piVar4[0x1d] = iVar6;
  iVar5 = func_0x822c2798(iVar5,*(undefined1 *)((int)param_3 + 7));
  piVar4[0x1e] = iVar5;
  piVar4[0x1f] = -1;
  piVar4[0x21] = -1;
  piVar4[0x18] = (int)param_3[8];
  piVar4[0x19] = (int)param_3[9];
  piVar4[0x1a] = (int)param_3[10];
  piVar4[0x1b] = (int)param_3[0xb];
  piVar4[8] = *(int *)(param_3 + 0xc);
  piVar4[9] = *(int *)(param_3 + 0xe);
  piVar4[10] = *(int *)(param_3 + 0x10);
  piVar4[0xb] = *(int *)(param_3 + 0x12);
  piVar4[0xc] = *(int *)(param_3 + 0x14);
  piVar4[0xd] = *(int *)(param_3 + 0x16);
  piVar4[0xe] = *(int *)(param_3 + 0x18);
  piVar4[0xf] = *(int *)(param_3 + 0x1a);
  piVar4[0x10] = *(int *)(param_3 + 0x1c);
  piVar4[0x11] = *(int *)(param_3 + 0x1e);
  return;
}

