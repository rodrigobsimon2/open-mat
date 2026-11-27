// rea decompile_all
// name: FUN_82efe5b0
// address: 0x82efe5b0
// body: available
// range: 0x82efe5b0-0x82efe71b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1101c03accdbea279499e8c938af76fe620799d631fd288bf2eb1beef717f63f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82efe718 to 0x82efc94c FUN_82efc94c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_commit_probe/seeds.tsv (sha256 eb9e12837f08baa51f333471d76252894714e3832a7f2e64be84881f17d36a8d: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82efe5b0(undefined8 param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4,
                 undefined8 param_5,undefined8 param_6)

{
  code *pcVar2;
  undefined4 *puVar3;
  longlong lVar1;
  int iVar4;
  ulonglong uVar5;
  undefined1 *puVar6;
  undefined1 *puStack_60;
  uint uStack_5c;
  undefined1 *puStack_58;
  undefined4 uStack_54;
  
  pcVar2 = (code *)FUN_82efc8fc();
  puStack_60 = (undefined1 *)0x0;
  FUN_82efca20(&uStack_5c,0,0x1c);
  if (((param_4 & 0xffffffff) == 0) ||
     (((param_3 & 0xffffffff) != 0 && ((param_2 & 0xffffffff) == 0)))) {
    puVar3 = (undefined4 *)func_0x82f03c60();
    *puVar3 = 0x16;
    FUN_82efe360();
    lVar1 = -1;
    goto LAB_82efe714;
  }
  puVar6 = (undefined1 *)param_2;
  uStack_54 = 0x42;
  if ((param_3 & 0xffffffff) < 0x40000000) {
    uStack_5c = (uint)((param_3 & 0xffffffff) << 1);
  }
  else {
    uStack_5c = 0x7fffffff;
  }
  puStack_60 = puVar6;
  puStack_58 = puVar6;
  lVar1 = (*pcVar2)(&puStack_60,param_4,param_5,param_6);
  if ((param_2 & 0xffffffff) == 0) goto LAB_82efe714;
  if (-1 < (int)lVar1) {
    uVar5 = (ulonglong)uStack_5c;
    uStack_5c = (uint)(uVar5 - 1);
    if ((longlong)(uVar5 - 1) < 0) {
      iVar4 = func_0x82f08228(0,&puStack_60);
      if (iVar4 == -1) goto LAB_82efe6f0;
    }
    else {
      *puStack_60 = 0;
      puStack_60 = puStack_60 + 1;
    }
    uVar5 = (ulonglong)uStack_5c;
    uStack_5c = (uint)(uVar5 - 1);
    if (-1 < (longlong)(uVar5 - 1)) {
      *puStack_60 = 0;
      goto LAB_82efe714;
    }
    iVar4 = func_0x82f08228(0,&puStack_60);
    if (iVar4 != -1) goto LAB_82efe714;
  }
LAB_82efe6f0:
  *(undefined2 *)(puVar6 + (int)((param_3 & 0xffffffff) << 1) + -2) = 0;
  lVar1 = ((ulonglong)((int)LZCOUNT(uStack_5c) == 0) ^ 1) - 2;
LAB_82efe714:
  FUN_82efc94c(lVar1);
  return;
}

