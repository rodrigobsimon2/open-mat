// rea decompile_all
// name: FUN_82d82b58
// address: 0x82d82b58
// body: available
// range: 0x82d82b58-0x82d82c03 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d82b58(undefined8 param_1,undefined4 param_2,int param_3)

{
  uint uVar1;
  undefined4 *puVar2;
  int iVar3;
  int in_r0;
  longlong lVar4;
  undefined1 in_vs32 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs40 [16];
  undefined4 in_register_000103e0;
  undefined4 in_register_000103e4;
  undefined4 in_register_000103e8;
  undefined4 in_vr62;
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  uint uStack_70;
  uint uStack_6c;
  uint uStack_68;
  uint uStack_64;
  undefined4 uStack_60;
  undefined1 auStack_50 [16];
  undefined1 auStack_40 [16];
  int iStack_30;
  int iStack_2c;
  
  FUN_82efc90c();
  iVar3 = DAT_83574a64;
  if (DAT_83574a64 != 0) {
    uVar1 = *(uint *)(param_3 + 0x20);
    altv207_13(in_vs32,in_vs37);
    puVar2 = (undefined4 *)((uint)(auStack_50 + in_r0) & 0xfffffff0);
    *puVar2 = in_register_000103f0;
    puVar2[1] = in_register_000103f4;
    puVar2[2] = in_register_000103f8;
    puVar2[3] = in_vr63;
    altv207_13(in_vs37,in_vs40);
    uStack_6c = uVar1 >> 0x1e & 1;
    uStack_70 = uVar1 >> 0x1f;
    iStack_30 = (int)(uVar1 << 4 | uVar1 >> 0x1c) >> 0x14;
    iStack_2c = (int)(uVar1 << 0x10 | uVar1 >> 0x10) >> 0x1c;
    uStack_64 = uVar1 >> 0x1c & 1;
    puVar2 = (undefined4 *)((uint)(auStack_40 + in_r0) & 0xfffffff0);
    *puVar2 = in_register_000103e0;
    puVar2[1] = in_register_000103e4;
    puVar2[2] = in_register_000103e8;
    puVar2[3] = in_vr62;
    uStack_68 = uVar1 >> 0x1d & 1;
    lVar4 = ((ulonglong)uVar1 & 0xf00) - 0x500;
    uStack_60 = param_2;
    func_0x82c0e740(iVar3,lVar4 - ((((ulonglong)uVar1 & 0xf00) - 0x501) + (ulonglong)(lVar4 == 0)));
    func_0x82c14928(DAT_83574a64,&uStack_70,1,1);
  }
  return;
}

