// rea decompile_all
// name: FUN_822c1068
// address: 0x822c1068
// body: available
// range: 0x822c1068-0x822c1213 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822c1068(undefined8 param_1,longlong param_2,longlong param_3)

{
  uint uVar1;
  undefined4 *puVar2;
  int iVar6;
  undefined8 uVar3;
  longlong lVar4;
  ulonglong uVar5;
  undefined4 *puVar7;
  longlong lVar8;
  
  iVar6 = FUN_82efc904();
  *(undefined4 *)(iVar6 + 0x4c8) = 1;
  puVar2 = (undefined4 *)param_2;
  if (((int)puVar2[2] < 1) || (puVar2[5] == 0)) {
    *(undefined4 *)(iVar6 + 0x4c8) = 5;
  }
  else {
    if ((*(int *)(iVar6 + 0xc) != 0) || (*(int *)(iVar6 + 0x18) != 0)) {
      *(undefined4 *)(iVar6 + 0xc) = 0;
      if (*(int *)(iVar6 + 0x18) != 0) {
        func_0x8279dfd0(*(int *)(iVar6 + 0x18),1);
      }
      *(undefined4 *)(iVar6 + 0x18) = 0;
    }
    uVar3 = func_0x8279c6c8();
    func_0x8279d358(0x1b);
    *(undefined4 *)(iVar6 + 4) = *puVar2;
    *(undefined4 *)(iVar6 + 8) = puVar2[1];
    uVar1 = puVar2[2];
    *(uint *)(iVar6 + 0xc) = uVar1;
    lVar4 = (ulonglong)uVar1 * 0x88;
    *(undefined4 *)(iVar6 + 0x10) = puVar2[3];
    if (0x1e1e1e1 < (ulonglong)uVar1) {
      lVar4 = -1;
    }
    uVar5 = func_0x827a9df0(lVar4);
    *(int *)(iVar6 + 0x18) = (int)uVar5;
    if ((uVar5 & 0xffffffff) == 0) {
      *(undefined4 *)(iVar6 + 0x4c8) = 5;
      func_0x8279d358(uVar3);
    }
    else {
      FUN_82efcac0(uVar5,puVar2[5],(ulonglong)*(uint *)(iVar6 + 0xc) * 0x88);
      param_2 = param_2 + 0x14;
      puVar7 = (undefined4 *)(iVar6 + 0x18);
      lVar4 = 9;
      do {
        param_2 = param_2 + 4;
        puVar7 = puVar7 + 1;
        *puVar7 = *(undefined4 *)param_2;
        lVar4 = lVar4 + -1;
      } while (lVar4 != 0);
      FUN_82efcac0(iVar6 + 0x40,param_3,0x2e8);
      lVar4 = param_3 + 0x2e4;
      puVar7 = (undefined4 *)(iVar6 + 0x324);
      lVar8 = 7;
      do {
        lVar4 = lVar4 + 4;
        puVar7 = puVar7 + 1;
        *puVar7 = *(undefined4 *)lVar4;
        lVar8 = lVar8 + -1;
      } while (lVar8 != 0);
      FUN_82efcac0(iVar6 + 0x344,param_3 + 0x304,0xf0);
      *(undefined4 *)(iVar6 + 0x4d4) = puVar2[4];
      if (DAT_83575e80 != 0) {
        FUN_822c0d48(iVar6);
        FUN_82efcac0(param_3 + 0x304,iVar6 + 0x344,0xf0);
      }
      func_0x8279d358(uVar3);
    }
  }
  return;
}

