// rea decompile_all
// name: FUN_82c23f28
// address: 0x82c23f28
// body: available
// range: 0x82c23f28-0x82c240d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e2dd6f3e49ae16428677f2ed2c42e4f62a080cbdbce60c2d804a18993a964b44
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/link_mode_probe/seeds.tsv (sha256 e8750bfefb913a7f31912d669d46b99995e98fff0d85c51f22c6ba0a47f9c709: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c23f28(int *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  int *piVar1;
  int iVar3;
  undefined8 uVar2;
  undefined8 uStack00000020;
  undefined8 uStack00000028;
  undefined8 uStack00000030;
  undefined8 uStack00000038;
  undefined8 uStack00000040;
  undefined8 uStack00000048;
  undefined8 uStack00000050;
  undefined4 in_stack_00000074;
  undefined4 in_stack_0000007c;
  int in_stack_00000084;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78 [2];
  undefined1 auStack_70 [88];
  
  piVar1 = *(int **)(param_1[8] + 0x130);
  local_80 = 0;
  uStack00000020 = param_2;
  uStack00000028 = param_3;
  uStack00000030 = param_4;
  uStack00000038 = param_5;
  uStack00000040 = param_6;
  uStack00000048 = param_7;
  uStack00000050 = param_8;
  if (param_1[0x15b] != 0) {
    iVar3 = (**(code **)(*piVar1 + 0x17c))(piVar1);
    piVar1[0xf6d] = (uint)(iVar3 == 0);
    param_1[0x84] = (int)-(float)param_1[0x84];
    param_1[0x89] = (int)((float)param_1[0x89] * -1.0);
    param_1[0x8a] = (int)((float)param_1[0x8a] * -1.0);
    param_1[0x8b] = (int)((float)param_1[0x8b] * -1.0);
  }
  (**(code **)(*param_1 + 0x74))(param_1,&stack0x00000020,&local_80);
  FUN_82efcac0(param_1 + 0xe0,&stack0x00000020,0x50);
  FUN_82efcac0(param_1 + 0x108,&stack0x00000020,0x50);
  param_1[0x2e5] = in_stack_00000084;
  if ((DAT_8335645c & 1) == 0) {
    DAT_8335645c = DAT_8335645c | 1;
    DAT_83356458 = 0xffffffff;
  }
  FUN_82efcac0(auStack_70,&stack0x00000020,0x50);
  func_0x82b9cb50(&local_7c,*(undefined4 *)(param_1[8] + 0x130),auStack_70,local_78,param_1 + 0x130)
  ;
  uVar2 = (**(code **)(*piVar1 + 0x17c))(piVar1);
  iVar3 = func_0x8223df28(param_1,local_7c,local_78[0],in_stack_00000074,in_stack_0000007c,uVar2);
  if (iVar3 != 0) {
    param_1[0xac] = 0;
    param_1[0xab] = 4;
  }
  return;
}

