// rea decompile_all
// name: FUN_82c5f948
// address: 0x82c5f948
// body: available
// range: 0x82c5f948-0x82c5fa63 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 9415767a20e9e73bb6e4e09125494ea92571c60cad617515901528904eec86bb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/position_consumer_probe/seeds.tsv (sha256 5faa5871d3c778d89d0bd42238f3e09d6e13a061cebe4a10963603d1dbcfefdb: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82c5f948(undefined8 param_1,undefined8 param_2,int param_3)

{
  short sVar1;
  undefined4 uVar2;
  int iVar4;
  undefined8 uVar3;
  undefined2 *puVar5;
  undefined2 uVar7;
  int iVar6;
  longlong lVar8;
  
  iVar4 = FUN_82efc908();
  if (*(int *)((int)param_2 + 4) == 3) {
    uVar3 = func_0x82b9c7e8();
    puVar5 = (undefined2 *)func_0x82b97330(iVar4,uVar3);
  }
  else {
    uVar3 = func_0x82b994e8();
    puVar5 = (undefined2 *)func_0x82b99578(iVar4,uVar3);
  }
  uVar7 = entry(iVar4);
  *(undefined2 *)(iVar4 + 0x6640) = uVar7;
  uVar7 = *puVar5;
  *(undefined2 *)(iVar4 + 0x563c) = uVar7;
  *(undefined2 *)(iVar4 + 0x563e) = uVar7;
  uVar2 = DAT_83576fe8;
  uVar7 = func_0x82c5d490(iVar4);
  FUN_82edafa0(uVar2,iVar4 + 0x5638,uVar7);
  if (*(int *)(iVar4 + 0x5528) != 0) {
    sVar1 = *(short *)(iVar4 + 0x563e);
    lVar8 = (longlong)sVar1;
    iVar6 = *(int *)(*(int *)(iVar4 + 0x6ee4) + 0x4dc);
    if ((iVar6 == 2) || (iVar6 == 3)) {
      lVar8 = (ulonglong)(*(int *)(*(int *)(iVar4 + 0x6ee4) + 0x29c) == 0) + lVar8;
    }
    else if (((param_3 != 0) && (iVar6 = func_0x82b9a478(iVar4,1), iVar6 != 0)) && (99 < sVar1)) {
      lVar8 = lVar8 + 1;
    }
    *(undefined4 *)(iVar4 + 0x41dc) = *(undefined4 *)((int)param_2 + 0x18);
    FUN_82efcac0(iVar4 + 0x6180,param_2,0x50);
    func_0x82dbebf0(*(undefined4 *)(iVar4 + 0x5528),lVar8);
  }
  return 1;
}

