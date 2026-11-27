// rea decompile_all
// name: FUN_82c26ac8
// address: 0x82c26ac8
// body: available
// range: 0x82c26ac8-0x82c26bef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa7320c08b53265b7bce10a60dd17e23c6111c6e1d98b42663a6acc10dd901e0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_key_formats_probe/seeds.tsv (sha256 948c67639dd94e69231a35eb1fdde53769dfffc7ae29fa4951ea71f03bdaf496: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c26ac8(double param_1,int *param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8,
                 undefined8 param_9)

{
  uint uVar1;
  int iVar2;
  undefined8 uStack00000020;
  undefined8 uStack00000028;
  undefined8 uStack00000030;
  undefined8 uStack00000038;
  undefined8 uStack00000040;
  undefined8 uStack00000048;
  undefined8 uStack00000050;
  int in_stack_00000068;
  undefined4 in_stack_00000074;
  float fStack0000007c;
  int in_stack_00000084;
  undefined4 local_70;
  undefined4 local_6c [3];
  undefined1 auStack_60 [80];
  
  fStack0000007c = (float)param_1;
  uStack00000020 = param_3;
  uStack00000028 = param_4;
  uStack00000030 = param_5;
  uStack00000038 = param_6;
  uStack00000040 = param_7;
  uStack00000048 = param_8;
  uStack00000050 = param_9;
  (**(code **)(*param_2 + 0x74))(param_2,&stack0x00000020,&stack0x0000007c);
  FUN_82efcac0(param_2 + 0xe0,&stack0x00000020,0x50);
  FUN_82efcac0(param_2 + 0x108,&stack0x00000020,0x50);
  uVar1 = param_2[0x5b9];
  param_2[0x2e5] = in_stack_00000084;
  if (uVar1 != 0) {
    if (uVar1 == 1) {
      iVar2 = 1;
      goto LAB_82c26b68;
    }
    iVar2 = in_stack_00000068;
    if (uVar1 < 3) goto LAB_82c26b68;
  }
  iVar2 = 0;
LAB_82c26b68:
  param_2[0x5b8] = iVar2;
  if ((DAT_8335645c & 1) == 0) {
    DAT_8335645c = DAT_8335645c | 1;
    DAT_83356458 = 0xffffffff;
  }
  FUN_82efcac0(auStack_60,&stack0x00000020,0x50);
  func_0x82b9cb50(local_6c,*(undefined4 *)(param_2[8] + 0x130),auStack_60,&local_70,param_2 + 0x130)
  ;
  func_0x8223dde0((double)fStack0000007c,param_2,local_6c[0],local_70,in_stack_00000074);
  return;
}

