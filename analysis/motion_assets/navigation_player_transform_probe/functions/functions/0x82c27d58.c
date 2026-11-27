// rea decompile_all
// name: FUN_82c27d58
// address: 0x82c27d58
// body: available
// range: 0x82c27d58-0x82c27f63 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cb09a7b6ca18cab77f522e465fb84b8fff331e64d64777d91c399f0ab4b2901d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_player_transform_probe/seeds.tsv (sha256 e1e569c5f61999cd45e2776c351f24417eb5fa2e00834272af8ecd92f1817e27: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c27d58(int param_1)

{
  int iVar1;
  uint uVar2;
  double dVar3;
  undefined1 auStack_60 [72];
  
  iVar1 = *(int *)(*(int *)(param_1 + 0x20) + 0x130);
  func_0x82c1dfe0();
  if ((*(int *)(iVar1 + 0x2ed8) == 0) && ((*(uint *)(param_1 + 0x7c) & 4) != 0)) {
    dVar3 = (double)func_0x82c258d0(param_1);
    uVar2 = *(uint *)(iVar1 + 0x668c);
    if ((uVar2 < 8) && ((uVar2 != 1 && (uVar2 != 2)))) {
      if ((uVar2 == 3) || (((uVar2 != 4 && (uVar2 != 5)) && (uVar2 != 6)))) {
        func_0x827a3bb8(*(undefined4 *)(param_1 + 0x100),auStack_60);
        func_0x8279e778(-dVar3,auStack_60,auStack_60);
        func_0x827a3f78(*(undefined4 *)(param_1 + 0x100),auStack_60);
        *(float *)(param_1 + 0xb60) = (float)((double)*(float *)(param_1 + 0xb60) + dVar3);
      }
      else {
        dVar3 = (double)func_0x827a47f8((double)(*(float *)(iVar1 + 0x66c0) -
                                                (*(float *)(iVar1 + 0x3dbc) +
                                                *(float *)(param_1 + 0xb60))));
        func_0x827a3bb8(*(undefined4 *)(param_1 + 0x100),auStack_60);
        func_0x8279e778(-dVar3,auStack_60,auStack_60);
        func_0x827a3f78(*(undefined4 *)(param_1 + 0x100),auStack_60);
        *(float *)(param_1 + 0xb60) = (float)((double)*(float *)(param_1 + 0xb60) + dVar3);
      }
    }
    dVar3 = (double)func_0x827a47f8((double)*(float *)(param_1 + 0xb60));
    *(float *)(param_1 + 0xb60) = (float)dVar3;
    dVar3 = (double)func_0x827a47f8((double)(float)((double)*(float *)(iVar1 + 0x3dbc) + dVar3));
    *(float *)(iVar1 + 0x6830) = (float)dVar3;
  }
  func_0x82c255d8(param_1);
  if (*(int *)(param_1 + 0x88) != 0) {
    *(undefined4 *)(param_1 + 0x1610) = 0;
    *(undefined4 *)(param_1 + 0x1614) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x1608) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x1618) = 0;
    *(undefined4 *)(param_1 + 0x160c) = 2;
    *(undefined4 *)(param_1 + 0x1624) = 0;
    *(undefined4 *)(param_1 + 0x1630) = 0;
    *(undefined4 *)(param_1 + 0x1664) = 0;
    *(undefined4 *)(param_1 + 0x163c) = 0;
    *(undefined4 *)(param_1 + 0x1668) = 0;
    *(undefined4 *)(param_1 + 0x1634) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x1638) = 0;
    *(undefined4 *)(param_1 + 0x1640) = 0;
    *(undefined4 *)(param_1 + 0x1644) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x1648) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x164c) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x1658) = 0;
    *(undefined4 *)(param_1 + 0x165c) = 0;
    *(undefined4 *)(param_1 + 0x1660) = 0;
    *(undefined4 *)(param_1 + 0x167c) = 0;
    *(undefined4 *)(param_1 + 0x1688) = 0;
    *(undefined4 *)(param_1 + 0x166c) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x16c8) = 0;
    *(undefined4 *)(param_1 + 0x1670) = 2;
    *(undefined4 *)(param_1 + 0x16cc) = 0;
    *(undefined4 *)(param_1 + 0x1674) = 0;
    *(undefined4 *)(param_1 + 0x1678) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x1694) = 0;
    *(undefined4 *)(param_1 + 0x16a0) = 0;
    *(undefined4 *)(param_1 + 0x1698) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x169c) = 0;
    *(undefined4 *)(param_1 + 0x16a4) = 0;
    *(undefined4 *)(param_1 + 0x16a8) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x16ac) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x16b0) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x16bc) = 0;
    *(undefined4 *)(param_1 + 0x16c0) = 0;
    *(undefined4 *)(param_1 + 0x16c4) = 0;
    *(undefined4 *)(param_1 + 0x16d0) = 0xffffffff;
    *(undefined4 *)(param_1 + 0x16d4) = 0xffffffff;
  }
  return;
}

