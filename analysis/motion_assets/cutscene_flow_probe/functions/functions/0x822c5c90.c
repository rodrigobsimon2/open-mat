// rea decompile_all
// name: FUN_822c5c90
// address: 0x822c5c90
// body: available
// range: 0x822c5c90-0x822c5ea3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_822c5c90(undefined8 param_1,undefined4 *param_2)

{
  short sVar1;
  int iVar4;
  int iVar5;
  undefined8 uVar2;
  longlong lVar3;
  ulonglong uVar6;
  short *local_70;
  uint local_6c;
  
  iVar4 = FUN_82efc8e8();
  param_2[2] = 0;
  param_2[3] = 0;
  *param_2 = 0x7fffffff;
  param_2[1] = 0x35;
  param_2[4] = 1;
  param_2[5] = 0;
  param_2[6] = 0;
  param_2[7] = 2;
  param_2[8] = 0;
  param_2[9] = 0;
  param_2[10] = 0;
  param_2[0xb] = 0;
  param_2[0xc] = 0;
  param_2[0xd] = 0;
  param_2[0xe] = 0xffffffff;
  iVar5 = func_0x822c4348(iVar4,&local_70);
  if ((((iVar5 != 0) && (local_70 != (short *)0x0)) && (uVar6 = (ulonglong)local_6c, uVar6 != 0)) &&
     (0 < local_70[1])) {
    uVar2 = func_0x8279c6c8();
    func_0x8279d358(0x1b);
    lVar3 = (longlong)local_70[1] * 0x88;
    if (0x1e1e1e1 < ((longlong)local_70[1] & 0xffffffffU)) {
      lVar3 = -1;
    }
    iVar5 = func_0x827a9df0(lVar3);
    param_2[5] = iVar5;
    if (iVar5 != 0) {
      *(undefined4 *)(iVar4 + 0x1b0) = 0;
      iVar5 = 0;
      *(undefined4 *)(iVar4 + 0x1b4) = 1;
      *(undefined4 *)(iVar4 + 0x1b8) = 0xffffffff;
      *(undefined4 *)(iVar4 + 0x1bc) = 0xffffffff;
      *(undefined4 *)(iVar4 + 0x1c0) = 0xffffffff;
      sVar1 = local_70[1];
      param_2[2] = (int)sVar1;
      if (0 < sVar1) {
        lVar3 = 0;
        do {
          FUN_822c5a20(iVar4,lVar3 + (ulonglong)(uint)param_2[5],uVar6);
          iVar5 = iVar5 + 1;
          uVar6 = uVar6 + 0x40;
          lVar3 = lVar3 + 0x88;
        } while (iVar5 < (int)param_2[2]);
      }
      iVar5 = FUN_822c2620(iVar4,param_2[5],param_2[2]);
      param_2[2] = iVar5;
      if (0 < iVar5) {
        sVar1 = *local_70;
        param_2[3] = 1;
        param_2[1] = (int)sVar1;
        param_2[6] = 0;
        param_2[7] = 2;
        param_2[8] = 0;
        param_2[9] = 0;
        param_2[10] = 0;
        param_2[0xb] = 0;
        param_2[0xc] = 0;
        param_2[0xd] = 0;
        param_2[0xe] = 0xffffffff;
        param_2[6] = *(undefined4 *)(iVar4 + 0x1ac);
        param_2[7] = *(undefined4 *)(iVar4 + 0x15c);
        param_2[8] = *(undefined4 *)(iVar4 + 0xa8);
        param_2[10] = *(undefined4 *)(iVar4 + 0x164);
        param_2[0xb] = *(undefined4 *)(iVar4 + 0x160);
        param_2[0xc] = *(undefined4 *)(iVar4 + 0xe4);
        param_2[0xd] = *(undefined4 *)(iVar4 + 0xcc);
        param_2[0xe] = *(undefined4 *)(iVar4 + 0xf0);
        func_0x8279d358(uVar2);
        return 1;
      }
      if (param_2[5] != 0) {
        func_0x8279dfd0(param_2[5],2);
      }
      param_2[5] = 0;
    }
    func_0x8279d358(uVar2);
  }
  return 0;
}

