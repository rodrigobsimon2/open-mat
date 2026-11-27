// rea decompile_all
// name: FUN_82ef7cd0
// address: 0x82ef7cd0
// body: available
// range: 0x82ef7cd0-0x82ef7d0b inclusive
// range: 0x82ef7d4c-0x82ef7ff3 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: dddc5ce4ca8f964318d624b406208110f4f8e3b7c290a2809aa2005dad07db68
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_motion_probe/seeds.tsv (sha256 3873f7bbb40af25ae26284a44b1671d7a517c79e8a52821fcfb1038f5c8348cc: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ef7cd0(undefined4 *param_1)

{
  int iVar1;
  
  switch(param_1[3]) {
  case 0:
    if (param_1[0x17] == 0) {
      param_1[3] = 1;
      param_1[0x16] = 3;
    }
    else {
      iVar1 = func_0x82283b00();
      if (iVar1 == -1) {
        param_1[0x16] = 1;
        param_1[3] = 1;
      }
      else {
        param_1[3] = 1;
        param_1[0x16] = 0;
      }
    }
    break;
  case 1:
    func_0x82ef78e8(param_1);
    param_1[3] = 2;
    break;
  case 2:
    param_1[3] = 3;
    break;
  case 3:
    if ((DAT_835749c8 != 0) &&
       (iVar1 = func_0x8224cf78(DAT_835749c8,0xffffffff82161ff8,0,1,9,0), iVar1 != -1)) {
      param_1[3] = 4;
    }
    break;
  case 4:
    if ((DAT_835749cc != 0) &&
       (iVar1 = func_0x8224cf78(DAT_835749cc,0xffffffff82162008,0,1,9,0), iVar1 != -1)) {
      param_1[3] = 5;
    }
    break;
  case 5:
    iVar1 = func_0x82ef70d0(param_1);
    if (iVar1 != -1) {
      param_1[3] = 6;
    }
    break;
  case 6:
    if ((DAT_835749e4 != 0) &&
       (iVar1 = func_0x8224cf78(DAT_835749d4,0xffffffff82162038,0,1,9,0), iVar1 != -1)) {
      param_1[3] = 7;
    }
    break;
  case 7:
    param_1[3] = 8;
    break;
  case 8:
    if ((DAT_835749dc != 0) &&
       (iVar1 = func_0x8224cf78(DAT_835749dc,0xffffffff8216204c,0,1,9,0), iVar1 != -1)) {
      param_1[3] = 9;
    }
    break;
  case 9:
    if ((DAT_835749e0 != 0) &&
       (iVar1 = func_0x8224cf78(DAT_835749e0,0xffffffff82162064,0,1,9,0), iVar1 != -1)) {
      param_1[3] = 10;
    }
    break;
  case 10:
    param_1[3] = 0xb;
    break;
  case 0xb:
    if ((DAT_835749ec != 0) &&
       (iVar1 = func_0x8224cf78(DAT_835749ec,0xffffffff82162078,0,1,9,0), iVar1 != -1)) {
      param_1[3] = 0xc;
    }
    break;
  case 0xc:
    iVar1 = func_0x82ef71b8(param_1);
    if (iVar1 != -1) {
      param_1[3] = 0xd;
    }
    break;
  case 0xd:
    param_1[0x18] = 1;
    param_1[3] = 0xe;
    break;
  case 0xe:
    if (param_1[0x16] == 3) {
      func_0x82ed7eb0();
      param_1[3] = 0xf;
    }
    break;
  case 0xf:
    func_0x82ef7058(param_1);
    (**(code **)*param_1)(param_1,1);
  }
  return;
}

