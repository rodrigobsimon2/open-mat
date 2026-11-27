// rea decompile_all
// name: FUN_82ef48a0
// address: 0x82ef48a0
// body: available
// range: 0x82ef48a0-0x82ef4c27 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5bddfc65c9c829554d0f454a7476fdf6990794f1cf807269ce391dd526303e42
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_core_probe/seeds.tsv (sha256 7ab18741b8e8c57afdd364d5e2dd4530d63483067789b8238eb6dc15af09ef3d: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ef48a0(undefined8 param_1,ulonglong param_2,ulonglong param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  short sVar1;
  int iVar2;
  char cVar5;
  int iVar4;
  undefined8 uVar3;
  undefined4 *puVar6;
  undefined8 in_stack_00000030;
  undefined8 in_stack_00000038;
  undefined8 in_stack_00000040;
  undefined8 in_stack_00000048;
  undefined4 *in_stack_00000084;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined1 auStack_70 [112];
  
  FUN_82efc90c();
  in_stack_00000030 = param_5;
  in_stack_00000038 = param_6;
  in_stack_00000040 = param_7;
  in_stack_00000048 = param_8;
  cVar5 = func_0x82904660(&stack0x00000030);
  iVar2 = (int)param_2;
  puVar6 = (undefined4 *)param_4;
  if ((cVar5 == '\0') || (iVar4 = func_0x82b9d0a8(param_2,&stack0x00000030,0,0), iVar4 == 0)) {
    cVar5 = func_0x82904660(&stack0x00000090);
    if ((cVar5 == '\0') || (iVar4 = func_0x82b9d0a8(param_3,&stack0x00000090,0,0), iVar4 == 0)) {
      if (((param_2 & 0xffffffff) != 0) &&
         (cVar5 = func_0x82904660(&stack0x00000030), cVar5 != '\0')) {
        func_0x82e02d60(param_2);
        uVar3 = func_0x82b9a478(param_2,0);
        func_0x82ef4648(param_2,param_4,uVar3);
        FUN_82efcac0(param_2 + 0x2dd4,&stack0x00000030,0x50);
        *(undefined4 *)(iVar2 + 0x2dec) = puVar6[1];
      }
      if (((param_3 & 0xffffffff) != 0) &&
         (cVar5 = func_0x82904660(&stack0x00000090), cVar5 != '\0')) {
        func_0x82e02d60(param_3);
        uVar3 = func_0x82b9a478(param_3,0);
        puVar6 = in_stack_00000084;
        func_0x82ef4648(param_3,in_stack_00000084,uVar3);
        FUN_82efcac0(param_3 + 0x2dd4,&stack0x00000090,0x50);
        *(undefined4 *)((int)param_3 + 0x2dec) = puVar6[1];
      }
    }
    else {
      if ((param_2 & 0xffffffff) == 0) {
        return;
      }
      if ((param_3 & 0xffffffff) != 0) {
        func_0x82e02d60(param_2);
        func_0x82e02d60(param_3);
        uVar3 = func_0x82b9a478(param_2,0);
        func_0x82ef4648(param_2,param_4,uVar3);
        uVar3 = func_0x82b9a478(param_3,0);
        puVar6 = in_stack_00000084;
        func_0x82ef4648(param_3,in_stack_00000084,uVar3);
        func_0x82b7fe00(auStack_70,param_3 + 0x2dd4,*puVar6);
        *(undefined4 *)((int)param_3 + 0x2dec) = puVar6[1];
        iVar4 = func_0x822c1278(param_3,&stack0x00000090);
        if (iVar4 != 0) {
          sVar1 = *(short *)(iVar4 + 2);
          if (sVar1 == 0xe) {
            func_0x82ef4728(param_3,param_2,&stack0x00000090);
          }
          else if ((sVar1 == 6) || (sVar1 == 7)) {
            func_0x82c5ffc0(0x47efffffe0000000,param_3,0,0);
          }
        }
      }
    }
  }
  else {
    if ((param_2 & 0xffffffff) == 0) {
      return;
    }
    if ((param_3 & 0xffffffff) != 0) {
      func_0x82e02d60(param_2);
      func_0x82e02d60(param_3);
      uVar3 = func_0x82b9a478(param_2,0);
      func_0x82ef4648(param_2,param_4,uVar3);
      uVar3 = func_0x82b9a478(param_3,0);
      func_0x82ef4648(param_3,in_stack_00000084,uVar3);
      func_0x82b7fe00(auStack_70,param_2 + 0x2dd4,*puVar6);
      *(undefined4 *)(iVar2 + 0x2dec) = puVar6[1];
      iVar4 = func_0x822c1278(param_2,&stack0x00000030);
      if (iVar4 != 0) {
        sVar1 = *(short *)(iVar4 + 2);
        if (sVar1 == 0xe) {
          func_0x82ef4728(param_2,param_3,&stack0x00000030);
        }
        else if ((sVar1 == 6) || (sVar1 == 7)) {
          func_0x82c5ffc0(0x47efffffe0000000,param_2,0,0);
        }
      }
    }
  }
  if (((param_2 & 0xffffffff) != 0) && ((param_3 & 0xffffffff) != 0)) {
    if (*(int *)(iVar2 + 0x6c60) != -1) {
      param_2 = param_3;
    }
    local_c0 = 0;
    local_bc = 0;
    local_b8 = 0;
    local_b0 = 0;
    local_b4 = 0xffffffff;
    local_a4 = 0;
    local_ac = 0;
    local_a8 = 0;
    local_a0 = 8;
    local_9c = 1;
    local_98 = 0;
    local_94 = 0xffffffff;
    local_90 = 0;
    local_8c = 0;
    local_88 = 0;
    local_84 = 0xffffffff;
    local_80 = 0xffffffff;
    local_7c = 0xffffffff;
    local_78 = 0;
    local_74 = 0;
    func_0x82c64728(param_2,1,&local_c0);
  }
  return;
}

