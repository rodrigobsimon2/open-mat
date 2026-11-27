// rea decompile_all
// name: FUN_82c9a8c0
// address: 0x82c9a8c0
// body: available
// range: 0x82c9a8c0-0x82c9aa7f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c6023ff5a46cd675a683fd352498707fb03b636b9ce5aad8a4477587d5b9f948
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_blend_consumer_probe/seeds.tsv (sha256 7bd02bb7e0aaa661110bdd400dac6993111408b93c5b834a4c80f5be1644733a: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c9a8c0(undefined8 param_1,undefined4 *param_2,float *param_3)

{
  undefined4 uVar1;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined2 uVar7;
  longlong lVar2;
  undefined4 uVar6;
  undefined8 local_40;
  
  piVar3 = (int *)FUN_82efc900();
  uVar1 = DAT_83576fd8;
  local_40 = (ulonglong)local_40._4_4_;
  iVar4 = (**(code **)(*piVar3 + 0xbc))();
  if ((-1 < iVar4) && (iVar4 < 10)) {
    iVar4 = *(int *)((iVar4 + 0x5f) * 4 + DAT_83574a08);
    if (iVar4 != 0) {
      iVar5 = func_0x822c1278(piVar3,(ulonglong)(uint)piVar3[0x1bb9] + 0x330);
      iVar4 = func_0x822c1278(iVar4,(ulonglong)*(uint *)(iVar4 + 0x6ee4) + 0x330);
      uVar6 = DAT_83576fe8;
      if ((((iVar5 == 0) || ((*(short *)(iVar5 + 10) != 0x25f && (*(short *)(iVar5 + 10) != 0x26b)))
           ) && ((iVar4 == 0 ||
                 ((*(short *)(iVar4 + 10) != 0x25f && (*(short *)(iVar4 + 10) != 0x26b)))))) &&
         (((iVar5 == 0 || (*(short *)(iVar5 + 2) != 0xe)) &&
          ((iVar4 == 0 || (*(short *)(iVar4 + 2) != 0xe)))))) {
        uVar7 = func_0x82c5d490(*(undefined4 *)(piVar3[0x154a] + 0x10));
        func_0x82edafa0(uVar6,&local_40,uVar7);
      }
      else {
        uVar7 = func_0x82c5d490(*(undefined4 *)(piVar3[0x154a] + 0x10));
        func_0x82edb008(uVar6,&local_40,uVar7,piVar3,0);
      }
      lVar2 = func_0x82b9a478(piVar3,0);
      uVar6 = func_0x82edaa48(uVar1,6,0x2a,&local_40,lVar2 != 0,0);
      *param_2 = uVar6;
      lVar2 = func_0x82b9a478(piVar3,0);
      iVar4 = func_0x82edaa48(uVar1,6,0x2b,&local_40,lVar2 != 0,0);
      *param_3 = (float)(longlong)iVar4;
    }
  }
  return;
}

