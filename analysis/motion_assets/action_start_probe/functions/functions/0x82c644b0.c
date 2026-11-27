// rea decompile_all
// name: entry
// address: 0x82c644b0
// body: available
// range: 0x82c644b0-0x82c645df inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f9e449f45f1bf6a48c896e9ee782add0d5696af803c63becbc2ebd0dff84b838
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/action_start_probe/seeds.tsv (sha256 65ec5b98343352bc572fae4db2d2628c8aa18f1605fb9a2fc734f5bf25241171: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 entry(int param_1,undefined8 param_2)

{
  int iVar1;
  ulonglong uVar2;
  undefined8 uVar3;
  char cVar4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  undefined4 uStack_c8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  undefined4 uStack_b4;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined4 uStack_94;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined1 auStack_70 [88];
  
  uStack_d0 = 0;
  uStack_cc = 0;
  uStack_c8 = 0;
  uStack_ac = 1;
  uStack_c0 = 0;
  uStack_b4 = 0;
  uStack_c4 = 0xffffffff;
  uStack_bc = 0;
  uStack_b8 = 0;
  uStack_b0 = 8;
  uStack_a8 = 0;
  uStack_a4 = 0xffffffff;
  uStack_a0 = 0;
  uStack_9c = 0;
  uStack_98 = 0;
  uStack_94 = 0xffffffff;
  uStack_90 = 0xffffffff;
  uStack_8c = 0xffffffff;
  uStack_88 = 0;
  uStack_84 = 0;
  func_0x82c5f870(param_1,0x92,0,0,1);
  iVar1 = *(int *)(param_1 + 0x6ee4);
  uStack_7c = *(undefined4 *)(iVar1 + 0x28);
  uStack_78 = *(undefined4 *)(iVar1 + 0x2c);
  if ((*(int *)(iVar1 + 0x24) != 0) &&
     (uVar2 = func_0x8223a410(*(int *)(iVar1 + 0x24),0,0xdf), (uVar2 & 0xffffffff) != 0)) {
    uVar3 = func_0x82c63b10(auStack_70,param_1,uVar2);
    FUN_82efcac0(&uStack_d0,uVar3,0x50);
    cVar4 = func_0x82904660(&uStack_d0);
    if (cVar4 != '\0') {
      uVar3 = func_0x82c5f948(param_1,&uStack_d0,param_2);
      return uVar3;
    }
  }
  return 0;
}

