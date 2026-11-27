// rea decompile_all
// name: FUN_82c883f8
// address: 0x82c883f8
// body: available
// range: 0x82c883f8-0x82c884cb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c883f8(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  int *piVar2;
  int iVar3;
  ulonglong uVar1;
  int iVar4;
  undefined8 in_stack_00000020;
  undefined8 in_stack_00000028;
  undefined8 in_stack_00000030;
  undefined8 in_stack_00000038;
  undefined8 in_stack_00000040;
  undefined8 in_stack_00000048;
  undefined8 in_stack_00000050;
  
  piVar2 = (int *)FUN_82efc90c();
  in_stack_00000020 = param_2;
  in_stack_00000028 = param_3;
  in_stack_00000030 = param_4;
  in_stack_00000038 = param_5;
  in_stack_00000040 = param_6;
  in_stack_00000048 = param_7;
  in_stack_00000050 = param_8;
  iVar3 = (**(code **)(*piVar2 + 0xbc))();
  if ((iVar3 < 0) || (9 < iVar3)) {
    iVar3 = 0;
  }
  else {
    iVar3 = *(int *)((iVar3 + 0x5f) * 4 + DAT_83574a08);
  }
  uVar1 = func_0x82b9c8a8(piVar2,&stack0x00000020);
  if ((uVar1 & 0xffffffff) != 0) {
    iVar4 = func_0x82c8be58(piVar2);
    if ((longlong)((ulonglong)*(uint *)(iVar4 + 4) - (ulonglong)*(uint *)(iVar4 + 8)) < 0) {
      func_0x82b99098(iVar3,*(undefined4 *)(iVar3 + 0x664),0x1a,uVar1,&stack0x00000070,0x10);
    }
    else {
      func_0x82b99098(piVar2,piVar2[0x199],0x19,uVar1,&stack0x00000070,0x10);
    }
  }
  return;
}

