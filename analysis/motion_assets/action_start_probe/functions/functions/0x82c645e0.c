// rea decompile_all
// name: FUN_82c645e0
// address: 0x82c645e0
// body: available
// range: 0x82c645e0-0x82c64723 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f9e449f45f1bf6a48c896e9ee782add0d5696af803c63becbc2ebd0dff84b838
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/action_start_probe/seeds.tsv (sha256 65ec5b98343352bc572fae4db2d2628c8aa18f1605fb9a2fc734f5bf25241171: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82c645e0(int param_1)

{
  ulonglong uVar1;
  undefined8 uVar2;
  char cVar4;
  int iVar3;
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
  undefined4 local_6c;
  undefined4 local_68;
  undefined1 auStack_60 [80];
  
  iVar3 = *(int *)(param_1 + 0x6ee4);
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
  local_6c = *(undefined4 *)(iVar3 + 0x28);
  local_68 = *(undefined4 *)(iVar3 + 0x2c);
  if (*(int *)(iVar3 + 0x24) == 0) {
    return 0;
  }
  uVar1 = func_0x8223a410(*(int *)(iVar3 + 0x24),0,0xdf);
  if ((uVar1 & 0xffffffff) == 0) {
    return 0;
  }
  uVar2 = func_0x82c63b10(auStack_60,param_1,uVar1);
  FUN_82efcac0(&local_c0,uVar2,0x50);
  cVar4 = func_0x82904660(&local_c0);
  if (cVar4 == '\0') {
    return 0;
  }
  cVar4 = func_0x82904660(&local_c0);
  if ((cVar4 != '\0') && (iVar3 = func_0x82c5f948(param_1,&local_c0,1), iVar3 == 0)) {
    return 0;
  }
  return 1;
}

