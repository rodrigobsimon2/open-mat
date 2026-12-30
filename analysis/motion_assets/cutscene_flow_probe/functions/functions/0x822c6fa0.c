// rea decompile_all
// name: FUN_822c6fa0
// address: 0x822c6fa0
// body: available
// range: 0x822c6fa0-0x822c71eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822c6fa0(void)

{
  undefined4 *puVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  longlong lVar5;
  ulonglong uVar6;
  int *piVar7;
  
  piVar3 = (int *)FUN_82efc904();
  if (((piVar3[2] & 0x800000U) != 0) && (*(int *)(DAT_833dfa84 + 0x38) != 0)) {
    func_0x827d3c48();
  }
  uVar6 = 1;
  piVar7 = piVar3 + 0x13;
  lVar5 = 10;
  piVar3[2] = piVar3[2] & 0xff7fffff;
  do {
    if (((uint)*(ushort *)((int)piVar3 + 0x16) & (uint)uVar6) != 0) {
      puVar1 = (undefined4 *)*piVar7;
      if (puVar1 != (undefined4 *)0x0) {
        (**(code **)*puVar1)(puVar1,1);
      }
      *piVar7 = 0;
    }
    lVar5 = lVar5 + -1;
    piVar7 = piVar7 + 1;
    uVar6 = (uVar6 & 0x7fffffff) << 1 | uVar6 >> 0x1f;
  } while (lVar5 != 0);
  *(undefined2 *)((int)piVar3 + 0x16) = 0;
  if (DAT_83574a0c != 0) {
    lVar5 = 0;
    uVar6 = 1;
    iVar4 = DAT_83574a0c;
    do {
      if (((uint)*(ushort *)(piVar3 + 5) & (uint)uVar6) != 0) {
        func_0x82bcd468(iVar4,lVar5);
        iVar4 = DAT_83574a0c;
      }
      lVar5 = lVar5 + 1;
      uVar6 = (uVar6 & 0x7fffffff) << 1 | uVar6 >> 0x1f;
    } while ((int)lVar5 < 10);
  }
  *(undefined2 *)(piVar3 + 5) = 0;
  iVar4 = DAT_8344a8b8;
  if (((piVar3[2] & 0x2000000U) != 0) && (DAT_8344a8b8 != 0)) {
    func_0x82b33118(DAT_8344a8b8);
    func_0x8279dfd0(iVar4,1);
    DAT_8344a8b8 = 0;
  }
  uVar2 = piVar3[2];
  piVar3[2] = uVar2 & 0xfdffffff;
  iVar4 = DAT_834501c8;
  if ((uVar2 & 0x80000) != 0) {
    if (DAT_834501c8 != 0) {
      if (*(int *)(DAT_834501c8 + 4) != 0) {
        FUN_822c6270();
      }
      func_0x8279dfd0(iVar4,1);
      DAT_834501c8 = 0;
    }
  }
  iVar4 = DAT_8344add0;
  if (((piVar3[2] & 0x4000000U) != 0) && (DAT_8344add0 != 0)) {
    func_0x82bdf338(DAT_8344add0);
    func_0x8279dfd0(iVar4,1);
    DAT_8344add0 = 0;
  }
  uVar2 = piVar3[2];
  piVar3[2] = uVar2 & 0xfbffffff;
  if ((uVar2 & 0x8000000) != 0) {
    func_0x82ed62c8();
  }
  uVar2 = piVar3[2];
  piVar3[2] = uVar2 & 0xf7ffffff;
  if ((uVar2 & 0x10000000) != 0) {
    func_0x82bab868();
  }
  uVar2 = piVar3[2];
  piVar3[2] = uVar2 & 0xefffffff;
  if ((uVar2 & 0x20000000) != 0) {
    if ((uVar2 & 0x80000000) == 0) {
      func_0x8222d400();
    }
    else {
      func_0x8222d4f8();
    }
  }
  uVar2 = piVar3[2];
  piVar3[2] = uVar2 & 0xdfffffff;
  if ((uVar2 & 0x40000000) != 0) {
    func_0x82eeb6c8();
  }
  piVar3[2] = piVar3[2] & 0xbfffffff;
  *piVar3 = *piVar3 + 1;
  return;
}

