// rea decompile_all
// name: FUN_82dc3758
// address: 0x82dc3758
// body: available
// range: 0x82dc3758-0x82dc3883 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 8ebd6aa937fdd359da0966df0e2d0501091cae76db3549f63e4702db59174561
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_partner_action_probe/seeds.tsv (sha256 6468b79e381d3e8d1365d1d5d5818579435c92401bec75ced0799f671d36bae5: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82dc3758(undefined8 param_1,undefined8 param_2,ulonglong param_3)

{
  undefined8 uVar1;
  longlong lVar2;
  int iVar3;
  undefined4 uVar4;
  ulonglong uVar5;
  double dVar6;
  int iStack00000024;
  undefined4 *in_stack_00000074;
  undefined4 *in_stack_0000007c;
  
  uVar1 = FUN_82efc8fc();
  lVar2 = func_0x82dbfc60();
  iVar3 = func_0x82dbfc60(uVar1,param_2);
  iStack00000024 = (int)param_3;
  param_3 = param_3 >> 0x20;
  uVar5 = param_3;
  if (iStack00000024 != 2) {
    uVar5 = 0xffffffffffffffff;
  }
  uVar4 = func_0x82dbff70(param_2,lVar2 != 0,uVar5);
  dVar6 = 0.0;
  in_stack_00000074[4] = 0;
  *in_stack_00000074 = uVar4;
  in_stack_00000074[7] = 0;
  in_stack_00000074[1] = 2;
  in_stack_00000074[2] = 0;
  in_stack_00000074[3] = 0xffffffff;
  in_stack_00000074[10] = 0;
  in_stack_00000074[0xd] = 0;
  in_stack_00000074[0xb] = 0xffffffff;
  in_stack_00000074[0xc] = 0;
  in_stack_00000074[0xe] = 0;
  in_stack_00000074[0xf] = 0xffffffff;
  in_stack_00000074[0x10] = 0xffffffff;
  in_stack_00000074[0x11] = 0xffffffff;
  if (iStack00000024 != 2) {
    param_3 = 0xffffffffffffffff;
  }
  uVar4 = func_0x82dbff70(param_2,iVar3 == 0,param_3);
  in_stack_0000007c[4] = (float)dVar6;
  in_stack_0000007c[1] = 2;
  in_stack_0000007c[7] = (float)dVar6;
  in_stack_0000007c[2] = 0;
  in_stack_0000007c[3] = 0xffffffff;
  in_stack_0000007c[10] = 0;
  in_stack_0000007c[0xd] = 0;
  in_stack_0000007c[0xb] = 0xffffffff;
  in_stack_0000007c[0xc] = 0;
  in_stack_0000007c[0xe] = 0;
  in_stack_0000007c[0xf] = 0xffffffff;
  in_stack_0000007c[0x10] = 0xffffffff;
  in_stack_0000007c[0x11] = 0xffffffff;
  *in_stack_0000007c = uVar4;
  return;
}

