// rea decompile_all
// name: entry
// address: 0x82d83ad0
// body: available
// range: 0x82d83ad0-0x82d83c7b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 350d335f7103ffbedf14e6f3a6cfde9f96c65a21e992c809163c95f5696500be
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/grappling_cmd_probe/seeds.tsv (sha256 346865396e7ea6990ca2cfa40ae1ccf75a129a84f63a3c389f5bf9892a8c36c0: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,undefined8 param_2)

{
  int iVar1;
  int iVar3;
  undefined8 uVar2;
  int iVar4;
  undefined4 uVar5;
  undefined8 uVar6;
  undefined1 *puVar7;
  undefined4 *puVar8;
  longlong lVar9;
  undefined4 auStack_b4 [2];
  undefined4 uStack_ac;
  undefined1 auStack_a0 [4];
  undefined4 auStack_9c [3];
  undefined1 auStack_90 [4];
  int iStack_8c;
  
  iVar3 = FUN_82efc900();
  iVar1 = (int)param_2;
  iVar4 = *(int *)(iVar1 + 0x2a4);
  uVar6 = 8;
  FUN_82efcac0(auStack_90,(ulonglong)*(uint *)(iVar4 + 0x6ee4) + 0x330,0x50);
  if (iStack_8c == 3) {
    uVar2 = func_0x82b9c7e8(iVar4,auStack_90);
    iVar4 = func_0x82b97330(iVar4,uVar2);
  }
  else {
    uVar2 = func_0x82b994e8();
    iVar4 = func_0x82b99578(iVar4,uVar2);
  }
  if ((iVar4 != 0) && (*(short *)(iVar4 + 2) == 0xe)) {
    uVar6 = 4;
  }
  if (*(int *)(iVar1 + 0x2b8) == -1) {
    *(undefined4 *)(iVar3 + 0x14) = 0;
  }
  if (*(int *)(iVar1 + 0x2e0) == -1) {
    *(undefined4 *)(iVar3 + 0x18) = 0;
  }
  lVar9 = 0;
  puVar8 = auStack_9c;
  do {
    uVar5 = func_0x82d83358(iVar3,param_2,lVar9,0,uVar6);
    puVar8[-1] = uVar5;
    uVar5 = func_0x82d83358(iVar3,param_2,lVar9,1,uVar6);
    lVar9 = lVar9 + 1;
    puVar8 = puVar8 + 1;
    *puVar8 = uVar5;
  } while ((int)lVar9 < 2);
  lVar9 = 0;
  puVar8 = auStack_b4;
  puVar7 = auStack_a0;
  do {
    uVar5 = func_0x82d834e8(iVar3,param_2,lVar9,puVar7);
    lVar9 = lVar9 + 1;
    puVar8 = puVar8 + 1;
    *puVar8 = uVar5;
    puVar7 = puVar7 + 8;
  } while ((int)lVar9 < 2);
  uVar6 = func_0x82d721d8(uStack_ac,*(undefined4 *)(iVar1 + 0x2b4));
  *(int *)(iVar3 + 0x1c) = (int)uVar6;
  if (iRam8333a5a0 == 0) {
    uVar6 = func_0x82d72510(uVar6,*(undefined4 *)(iVar1 + 0x2e4),0xd80000);
    *(int *)(iVar3 + 0x1c) = (int)uVar6;
    uVar5 = func_0x82d73110(uVar6,*(undefined4 *)(iVar1 + 0x2b8),*(undefined4 *)(iVar1 + 0x2b8),
                            *(undefined4 *)(iVar1 + 0x2a4));
    *(undefined4 *)(iVar3 + 0x1c) = uVar5;
  }
  lVar9 = 0;
  puVar8 = auStack_b4;
  *(undefined4 *)(iVar3 + 0x20) = *(undefined4 *)(iVar3 + 0x1c);
  do {
    puVar8 = puVar8 + 1;
    func_0x82d83808(iVar3,lVar9,*puVar8);
    lVar9 = lVar9 + 1;
  } while ((int)lVar9 < 2);
  func_0x82d83948();
  return;
}

