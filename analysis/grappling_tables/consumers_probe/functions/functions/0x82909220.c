// rea decompile_all
// name: FUN_82909220
// address: 0x82909220
// body: available
// range: 0x82909220-0x8290936b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82909220(undefined8 param_1,longlong param_2,int param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  undefined8 uVar1;
  int iVar3;
  undefined8 uVar2;
  undefined1 *puVar4;
  undefined1 *puVar5;
  longlong lVar6;
  int *in_stack_00000054;
  undefined1 uStack_a1;
  char local_a0;
  char local_9f;
  char local_9e;
  char local_9d;
  char local_9c;
  char local_9b;
  undefined1 uStack_99;
  undefined1 local_98 [8];
  undefined4 local_90;
  undefined1 auStack_8c [140];
  
  uVar1 = FUN_82efc8f8();
  func_0x82ef1160(local_98);
  iVar3 = func_0x82ef11a8(&local_a0,param_2 + 6);
  puVar4 = &uStack_99;
  puVar5 = (undefined1 *)(iVar3 + -1);
  lVar6 = 6;
  do {
    puVar5 = puVar5 + 1;
    puVar4 = puVar4 + 1;
    *puVar4 = *puVar5;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  puVar5 = &uStack_99;
  puVar4 = &uStack_a1;
  lVar6 = 6;
  do {
    puVar5 = puVar5 + 1;
    puVar4 = puVar4 + 1;
    *puVar4 = *puVar5;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  local_90 = 0;
  FUN_82efca20(auStack_8c,0,0x3c);
  uVar2 = func_0x82c911b0(*(undefined4 *)(param_3 + 0x426c));
  uVar1 = FUN_829076f8(uVar1,param_4);
  FUN_82908b60(param_4,param_5,&local_90,0x10,&local_a0,uVar1,uVar2,param_8);
  func_0x82ef9a10(param_6,param_7,&local_90,0x10,0,0);
  if (in_stack_00000054 != (int *)0x0) {
    *in_stack_00000054 = (int)local_a0;
    in_stack_00000054[1] = (int)local_9f;
    in_stack_00000054[2] = (int)local_9e;
    in_stack_00000054[3] = (int)local_9d;
    in_stack_00000054[4] = (int)local_9c;
    in_stack_00000054[5] = (int)local_9b;
  }
  return;
}

