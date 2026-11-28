// rea decompile_all
// name: FUN_827a6bd8
// address: 0x827a6bd8
// body: available
// range: 0x827a6bd8-0x827a6f2f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_827a6bd8(void)

{
  int iVar2;
  undefined4 uVar3;
  undefined8 uVar1;
  int iVar4;
  undefined4 *puVar5;
  longlong lVar6;
  undefined1 auStack_180 [32];
  undefined **local_160;
  undefined1 local_15c;
  
  iVar2 = FUN_82efc8f4();
  iVar4 = iVar2 + 0x98;
  *(undefined4 *)(iVar2 + 0xb4) = 0;
  *(undefined4 *)(iVar2 + 0xb8) = 0;
  func_0x8224b0d0(iVar4);
  lVar6 = 0;
  puVar5 = (undefined4 *)(iVar2 + 0x24);
  DAT_833df0c0 = iVar2;
  do {
    func_0x827a0878(auStack_180,0x20,0xffffffff820ec1f0,lVar6);
    uVar3 = func_0x823c3018(0,1,0,auStack_180);
    puVar5[-9] = uVar3;
    func_0x827a0878(auStack_180,0x20,0xffffffff820ec1fc,lVar6);
    uVar3 = func_0x823c3018(0,1,0,auStack_180);
    puVar5[-4] = uVar3;
    func_0x827a0878(auStack_180,0x20,0xffffffff820ec1e4,lVar6);
    uVar3 = func_0x823c3018(0,1,0,auStack_180);
    lVar6 = lVar6 + 1;
    puVar5 = puVar5 + 1;
    *puVar5 = uVar3;
  } while ((int)lVar6 < 5);
  uVar3 = func_0x823c3018(0,1,0,0xffffffff820ec1d8);
  *(undefined4 *)(iVar2 + 0x3c) = uVar3;
  uVar3 = func_0x823c3018(0,1,0,0xffffffff820ec1c4);
  *(undefined4 *)(iVar2 + 0x40) = uVar3;
  uVar3 = func_0x823c3018(0,1,0,0xffffffff820ec1b4);
  *(undefined4 *)(iVar2 + 0x44) = uVar3;
  uVar3 = func_0x823c3018(0,1,0,0xffffffff820ec1a0);
  *(undefined4 *)(iVar2 + 0x84) = uVar3;
  *(undefined4 *)(iVar2 + 0x48) = 0;
  uVar3 = func_0x823c3018(0,1,0,0xffffffff820ec194);
  *(undefined4 *)(iVar2 + 0x4c) = uVar3;
  uVar3 = func_0x823c3018(0,1,0,0xffffffff820ec188);
  *(undefined4 *)(iVar2 + 0x50) = uVar3;
  lVar6 = 0;
  puVar5 = (undefined4 *)(iVar2 + 0x60);
  do {
    local_160 = (undefined **)&DAT_82003d9c;
    local_15c = 0;
    func_0x827a37a0(&local_160,0xffffffff820ec164,lVar6);
    uVar1 = func_0x82822f48(&local_160);
    uVar3 = func_0x823c3018(0,1,0,uVar1);
    puVar5[-3] = uVar3;
    func_0x827a37a0(&local_160,0xffffffff820ec178,lVar6);
    uVar1 = func_0x82822f48(&local_160);
    uVar3 = func_0x823c3018(0,1,0,uVar1);
    lVar6 = lVar6 + 1;
    puVar5 = puVar5 + 1;
    *puVar5 = uVar3;
    local_160 = &PTR_FUN_820012a0;
  } while ((int)lVar6 < 4);
  uVar3 = func_0x823c3018(0,1,0,0xffffffff820ec154);
  *(undefined4 *)(iVar2 + 0x74) = uVar3;
  uVar3 = func_0x823c3018(0,1,0,0xffffffff820ec144);
  *(undefined4 *)(iVar2 + 0x78) = uVar3;
  uVar3 = func_0x823c3018(0,1,0,0xffffffff820ec134);
  *(undefined4 *)(iVar2 + 0x7c) = uVar3;
  uVar3 = func_0x823c3018(0,1,0,0xffffffff820ec120);
  *(undefined4 *)(iVar2 + 0x80) = uVar3;
  uVar3 = func_0x823c3018(0,1,0,0xffffffff820ec118);
  *(undefined4 *)(iVar2 + 0x88) = uVar3;
  uVar3 = func_0x823c3018(0,1,0,0xffffffff820ec110);
  *(undefined4 *)(iVar2 + 0x8c) = uVar3;
  uVar3 = func_0x823c3018(0,1,0,0xffffffff820ec104);
  *(undefined4 *)(iVar2 + 0x90) = uVar3;
  uVar3 = func_0x823c3018(0,1,0,0xffffffff820ec0fc);
  *(undefined4 *)(iVar2 + 0x94) = uVar3;
  if (*(int *)(iVar2 + 0xb4) != 0) {
    *(undefined4 *)(iVar2 + 0xb4) = 0;
    func_0x8324bdb4(iVar4);
  }
  if (*(int *)(iVar2 + 0xb8) != 0) {
    *(undefined4 *)(iVar2 + 0xb8) = 0;
  }
  func_0x8324bdc4(iVar4,0x400);
  *(undefined4 *)(iVar2 + 0xb4) = 0;
  *(undefined4 *)(iVar2 + 0xb8) = 1;
  return iVar2;
}

