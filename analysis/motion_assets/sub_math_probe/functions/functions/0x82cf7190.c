// rea decompile_all
// name: FUN_82cf7190
// address: 0x82cf7190
// body: available
// range: 0x82cf7190-0x82cf72bf inclusive
// range: 0x82cf7308-0x82cf7347 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1e1512da50c5e3c7ab7cc7846841073b0b9ff1cdc502b62ffab8f7775239c6bb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_math_probe/seeds.tsv (sha256 55a1701f1fca6397296ec1efd3a9cb334889f4f4ca819cdb9d52affdd8d011ef: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf7190(int param_1)

{
  undefined2 uVar1;
  int iVar2;
  
  if (((((DAT_8333b798 != 0) && (*(int *)(param_1 + 0x1f8) != 5)) &&
       (iVar2 = func_0x82b44780(DAT_83574a08), iVar2 == 0)) &&
      ((iVar2 = func_0x82b446c0(DAT_83574a08), iVar2 == 0 &&
       (*(int *)(*(int *)(param_1 + 0x128) + 0x39ec) == 0)))) && (*(int *)(param_1 + 0x22c) == 0)) {
    *(undefined4 *)(param_1 + 0x22c) = 1;
    (**(code **)(*DAT_83574a08 + 0x60))(DAT_83574a08,0x3b,0xffffffffffffffff,0xffffffffffffffff);
    *(undefined4 *)(param_1 + 0x228) = 0x42480000;
    if ((DAT_83574964 == 0) ||
       ((DAT_8344ac98 != 0 && (iVar2 = func_0x82b87dc8(DAT_8344ac98,9), iVar2 != 0)))) {
      func_0x82c6e7b8(0x1e);
    }
    uVar1 = DAT_83574900;
    func_0x82b4e170(DAT_83574a14);
    switch(uVar1) {
    case 4:
    case 6:
      func_0x82b4e270(DAT_83574a14);
      break;
    case 5:
      func_0x82b4e380(DAT_83574a14);
      break;
    case 0xd:
    case 0x15:
      func_0x82b4e550(DAT_83574a14);
    }
    func_0x82b33760();
    func_0x82b38998();
  }
  return;
}

