// rea decompile_all
// name: FUN_82ea1a08
// address: 0x82ea1a08
// body: available
// range: 0x82ea1a08-0x82ea1bc7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7525d0bfcebf58f46aaa85865c852f9b14a4ad94f245d355c3ab6a18b73a672b
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_octagon_math_probe/seeds.tsv (sha256 3247db60c20dee5c1f49b8edb8d7b6a98416c8cbb33a8bb76367bea5fde590b1: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ea1a08(void)

{
  int iVar4;
  int iVar5;
  undefined8 uVar1;
  int iVar6;
  longlong lVar2;
  undefined8 uVar3;
  int iVar7;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  
  iVar4 = FUN_82efc900();
  iVar5 = func_0x82ea1808(*(undefined4 *)(iVar4 + 4));
  iVar7 = 6;
  uVar1 = func_0x82dbc590(*(undefined4 *)(*(int *)(iVar4 + 4) + 0x5528),0);
  if ((*(uint *)(*(int *)(*(int *)(iVar4 + 4) + 0x426c) + 0x1b4) & 0x40000) == 0) {
    iVar6 = (int)uVar1;
    if ((((((iVar6 == 0x3eb) || (iVar6 == 0x3ec)) || (iVar6 == 0x3ff)) ||
         ((iVar6 == 0x400 || (iVar6 == 0x409)))) ||
        ((iVar6 == 0x40a || ((iVar6 == 0x413 || (iVar6 == 0x414)))))) ||
       ((iVar6 == 0x3f5 || (iVar6 == 0x3f6)))) {
      lVar2 = func_0x82c8be48(*(int *)(iVar4 + 4));
      uVar3 = func_0x82d72fa0(uVar1);
      func_0x82dcf280(lVar2,uVar3);
      local_88 = 0;
      local_90 = 0xffffffff;
      local_80 = 0;
      local_8c = 2;
      local_74 = 0;
      local_84 = 0xffffffff;
      local_7c = 0;
      local_78 = 0;
      local_70 = 8;
      local_6c = 1;
      local_68 = 0;
      local_64 = 0xffffffff;
      local_60 = 0;
      local_5c = 0;
      local_58 = 0;
      local_54 = 0xffffffff;
      local_50 = 0xffffffff;
      local_4c = 0xffffffff;
      local_48 = 0;
      local_44 = 0;
      func_0x82dd4388(lVar2,4,&local_90,0);
      func_0x82e61c40(lVar2 + 0x74,*(undefined4 *)(iVar4 + 4),uVar1);
      *(int *)(iVar4 + 100) = iVar6;
      *(undefined4 *)(iVar4 + 0x60) = 1;
    }
    else {
      iVar6 = func_0x82ea1910(iVar4);
      if (iVar6 == 0) {
        *(undefined4 *)(iVar4 + 0x5c) = 1;
      }
      else {
        iVar7 = 4;
      }
    }
  }
  else {
    iVar7 = 0;
  }
  if ((*(int *)(iVar4 + 0x5c) != 0) && (iVar7 != 6)) {
    iVar4 = func_0x82c8be68(*(undefined4 *)(iVar4 + 4));
    if (*(int *)(iVar4 + 0x130) == 0) {
      *(int *)(iVar5 + 0x244) = iVar7;
    }
    else {
      *(int *)(iVar5 + 0x240) = iVar7;
    }
  }
  return;
}

