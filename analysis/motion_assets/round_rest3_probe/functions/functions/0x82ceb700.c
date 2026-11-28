// rea decompile_all
// name: FUN_82ceb700
// address: 0x82ceb700
// body: available
// range: 0x82ceb700-0x82ceb7df inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ceb700(undefined8 param_1,ulonglong param_2,ulonglong param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined8 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined8 *puVar4;
  longlong lVar5;
  undefined8 uStack_c8;
  undefined1 auStack_c0 [12];
  undefined4 uStack_b4;
  undefined4 uStack_54;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  
  iVar2 = FUN_82efc900();
  func_0x82258500();
  uVar3 = 0xffffffff;
  if ((param_2 & 0xffffffff) != 0) {
    uVar3 = func_0x82eef090(param_2,1);
  }
  if ((param_3 & 0xffffffff) != 0) {
    *(short *)((int)param_3 + 0x40) = (short)uVar3;
  }
  lVar5 = 0xd;
  puVar1 = &uStack_c8;
  do {
    puVar4 = puVar1;
    puVar1 = puVar4 + 1;
    *puVar1 = 0;
    lVar5 = lVar5 + -1;
  } while (lVar5 != 0);
  *(undefined4 *)(puVar4 + 2) = 0;
  uStack_b4 = (undefined4)param_2;
  uStack_48 = 0;
  uStack_54 = 7;
  uStack_4c = 0;
  func_0x82281f60(iVar2 + 0x18,auStack_c0);
  func_0x82264100(param_3);
  *(int *)(iVar2 + 0x27ec) = (int)param_3;
  *(undefined4 *)(iVar2 + 0x26e8) = 3;
  *(undefined4 *)(iVar2 + 0x27f0) = 0x2330;
  *(undefined4 *)(iVar2 + 0x26e4) = 0x1f;
  *(undefined4 *)(iVar2 + 0x291c) = param_4;
  *(undefined4 *)(iVar2 + 0x2920) = param_5;
  *(undefined4 *)(iVar2 + 0x2814) = 0x20;
  *(undefined4 *)(iVar2 + 0x2818) = 3;
  *(undefined4 *)(iVar2 + 0x23c8) = uVar3;
  func_0x822ea8c8(iVar2);
  func_0x82258568(iVar2);
  return;
}

