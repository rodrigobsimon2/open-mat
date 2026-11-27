// rea decompile_all
// name: FUN_82ea2120
// address: 0x82ea2120
// body: available
// range: 0x82ea2120-0x82ea22d7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7525d0bfcebf58f46aaa85865c852f9b14a4ad94f245d355c3ab6a18b73a672b
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_octagon_math_probe/seeds.tsv (sha256 3247db60c20dee5c1f49b8edb8d7b6a98416c8cbb33a8bb76367bea5fde590b1: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ea2120(undefined8 param_1,int param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined2 uVar8;
  undefined8 uVar3;
  longlong lVar4;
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
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  
  iVar5 = FUN_82efc904();
  iVar6 = func_0x82ea1808(*(undefined4 *)(iVar5 + 4));
  if (param_2 == 0) {
    *(undefined4 *)(iVar6 + 0x240) = 6;
    *(undefined4 *)(iVar6 + 0x244) = 6;
  }
  else {
    piVar1 = *(int **)(iVar5 + 4);
    iVar7 = piVar1[0x1077];
    if (iVar7 < 0) {
      iVar7 = (**(code **)(*piVar1 + 0x17c))(piVar1);
    }
    *(int *)(*(int *)(iVar5 + 4) + 0x41d8) = iVar7;
    *(undefined4 *)(*(int *)(iVar5 + 4) + 0x41dc) = 0xffffffff;
    local_80 = func_0x82d861b0(*(undefined4 *)(*(int *)(iVar5 + 4) + 0x552c));
    local_74 = 0xffffffff;
    local_54 = 0xffffffff;
    local_78 = 0;
    local_6c = 0;
    local_7c = 2;
    local_70 = 0;
    local_68 = 0;
    local_64 = 0;
    local_60 = 8;
    local_5c = 1;
    local_58 = 0;
    local_50 = 0;
    local_4c = 0;
    local_48 = 0;
    local_44 = 0xffffffff;
    local_40 = 0xffffffff;
    local_3c = 0xffffffff;
    local_38 = 0;
    local_34 = 0;
    local_68 = (**(code **)(**(int **)(iVar5 + 4) + 0x180))();
    (**(code **)(**(int **)(iVar5 + 4) + 0x1fc))(*(int **)(iVar5 + 4),&local_80);
    uVar2 = DAT_83576fd8;
    uVar8 = func_0x82c5d490(*(undefined4 *)(iVar5 + 4));
    iVar7 = func_0x82eddc18(uVar2,4,0x26,uVar8,0,*(undefined4 *)(iVar5 + 4),0);
    *(undefined4 *)(iVar6 + 0x240) = 6;
    *(float *)(iVar6 + 0x23c) = (float)(longlong)iVar7;
    *(undefined4 *)(iVar6 + 0x244) = 6;
    uVar3 = func_0x82c8be48(*(undefined4 *)(iVar5 + 4));
    func_0x82dd2d48(uVar3,5);
    func_0x82c8be48(*(undefined4 *)(iVar5 + 4));
    func_0x82dd09e0();
    func_0x82c8be48(*(undefined4 *)(iVar5 + 4));
    func_0x82dd4800();
    lVar4 = func_0x82c8be48(*(undefined4 *)(iVar5 + 4));
    func_0x82e62bb8(lVar4 + 0xc0,0);
    *(undefined4 *)(iVar5 + 0x5c) = 1;
    *(undefined4 *)(iVar5 + 0x60) = 0;
  }
  return;
}

