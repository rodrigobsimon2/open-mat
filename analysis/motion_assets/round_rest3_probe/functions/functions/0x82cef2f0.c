// rea decompile_all
// name: FUN_82cef2f0
// address: 0x82cef2f0
// body: available
// range: 0x82cef2f0-0x82cef3ff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cef2f0(undefined8 param_1,int param_2)

{
  undefined8 *puVar1;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined8 uVar2;
  undefined8 *puVar7;
  longlong lVar8;
  undefined8 uStack_2478;
  undefined1 auStack_2470 [104];
  int iStack_2408;
  undefined4 uStack_2404;
  undefined4 uStack_23fc;
  undefined4 uStack_23f8;
  undefined *apuStack_23f0 [6];
  undefined1 auStack_23d8 [9176];
  
  iVar3 = FUN_82efc904();
  iVar6 = 0;
  iVar4 = func_0x82342da0();
  iVar5 = func_0x82342da0();
  if ((iVar5 == 0) ||
     ((iVar6 = func_0x82342e38(iVar4), iVar6 != 0 && (iVar6 = *(int *)(iVar4 + 0x1c), iVar6 != 0))))
  {
    func_0x8234e5f0(apuStack_23f0);
    lVar8 = 0xd;
    puVar1 = &uStack_2478;
    do {
      puVar7 = puVar1;
      puVar1 = puVar7 + 1;
      *puVar1 = 0;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
    *(undefined4 *)(puVar7 + 2) = 0;
    uStack_23f8 = 0;
    uStack_2404 = 7;
    uStack_23fc = 0;
    iStack_2408 = iVar6;
    func_0x82258500(apuStack_23f0);
    func_0x82281f60(auStack_23d8,auStack_2470);
    func_0x82258568(apuStack_23f0);
    func_0x822ea8c8(apuStack_23f0);
    func_0x82ee9128(DAT_83574a00,1,apuStack_23f0);
    if ((*(int *)(iVar3 + 4) != 0) && (param_2 != 0)) {
      func_0x82cf1f20(*(int *)(iVar3 + 4),0);
    }
    apuStack_23f0[0] = &UNK_82011b1c;
    func_0x82259088(apuStack_23f0);
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

