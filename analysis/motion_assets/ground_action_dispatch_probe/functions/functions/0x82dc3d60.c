// rea decompile_all
// name: FUN_82dc3d60
// address: 0x82dc3d60
// body: available
// range: 0x82dc3d60-0x82dc3f0b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 664c325d7d5728f5b5a884a7f867376f37603bc6075abf63684c8455aaf139b0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_action_dispatch_probe/seeds.tsv (sha256 b3ec1602aa97b661d71d62ed2ebfdee315c9fcc6b7aa8a768681afb6a413310d: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 *
FUN_82dc3d60(undefined8 param_1,int param_2,longlong param_3,undefined8 param_4,undefined8 param_5,
            undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  int iVar1;
  undefined4 *puVar3;
  char cVar5;
  int iVar4;
  ulonglong uVar2;
  undefined8 in_stack_00000030;
  undefined8 in_stack_00000038;
  undefined8 in_stack_00000040;
  undefined8 in_stack_00000048;
  undefined8 in_stack_00000050;
  undefined8 in_stack_00000058;
  undefined8 in_stack_00000060;
  undefined1 auStack_b8 [24];
  undefined1 auStack_a0 [160];
  
  puVar3 = (undefined4 *)FUN_82efc8f4();
  in_stack_00000030 = param_4;
  in_stack_00000038 = param_5;
  in_stack_00000040 = param_6;
  in_stack_00000048 = param_7;
  in_stack_00000050 = param_8;
  cVar5 = func_0x82904660(&stack0x00000030);
  if (cVar5 != '\0') {
    FUN_82efcac0(auStack_a0,&stack0x00000030,0x50);
    iVar4 = func_0x82b9d0a8(*(undefined4 *)(param_2 + 4),auStack_a0,0,0);
    iVar1 = (int)param_3;
    if (iVar4 == 0) {
      *(undefined1 *)(*(int *)(iVar1 + 0x6ee4) + 0x4d0) = 1;
      *(undefined1 *)(*(int *)(iVar1 + 0x6ee4) + 0x4d1) = 1;
      FUN_82efcac0(param_3 + 0x65a0,&stack0x00000030,0x50);
      uVar2 = func_0x82dbc6a8(*(undefined4 *)(iVar1 + 0x5528));
      if ((uVar2 & 0xffffffff) != 0) {
        FUN_82efcac0(uVar2 + 0x1f0,&stack0x00000030,0x50);
      }
    }
    else {
      iVar1 = *(int *)(iVar1 + 0x6ee4);
      FUN_82efcac0(auStack_b8,&stack0x00000068,0x18);
      cVar5 = func_0x82b7be60(iVar1 + 0x330,param_4,param_5,param_6,param_7,param_8,
                              in_stack_00000058,in_stack_00000060);
      if (cVar5 != '\0') {
        in_stack_00000040 =
             CONCAT44(*(float *)(iVar1 + 0x210) -
                      *(float *)(*(int *)(*(int *)(param_2 + 4) + 0x6ee4) + 0x210),
                      in_stack_00000040._4_4_);
        FUN_82efcac0(puVar3,&stack0x00000030,0x50);
        return puVar3;
      }
    }
  }
  puVar3[9] = 1;
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  puVar3[4] = 0;
  puVar3[3] = 0xffffffff;
  puVar3[7] = 0;
  puVar3[5] = 0;
  puVar3[6] = 0;
  puVar3[8] = 8;
  puVar3[10] = 0;
  puVar3[0xb] = 0xffffffff;
  puVar3[0xc] = 0;
  puVar3[0xd] = 0;
  puVar3[0xe] = 0;
  puVar3[0xf] = 0xffffffff;
  puVar3[0x10] = 0xffffffff;
  puVar3[0x11] = 0xffffffff;
  puVar3[0x12] = 0;
  puVar3[0x13] = 0;
  return puVar3;
}

