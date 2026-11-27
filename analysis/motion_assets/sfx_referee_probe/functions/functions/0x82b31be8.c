// rea decompile_all
// name: FUN_82b31be8
// address: 0x82b31be8
// body: available
// range: 0x82b31be8-0x82b31e07 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b31be8(undefined8 param_1,ulonglong param_2)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  undefined8 uVar4;
  ulonglong uVar5;
  undefined4 local_d0 [52];
  
  FUN_82efc8f0();
  if ((int)param_2 == 0xd) {
    iVar3 = func_0x822363f8(0xffffffff83576f48);
    if (iVar3 == 0) {
      return;
    }
  }
  else if (((int)param_2 == 2) && (iVar3 = FUN_827d6650(0x600cc396), iVar3 != 0)) {
    return;
  }
  uVar5 = param_2 - 9;
  if ((uVar5 & 0xffffffff) < 4) {
    bVar1 = (int)uVar5 != 0;
    if (param_2 == 10 && bVar1) {
      uVar4 = 0x3b7751c1;
    }
    else if (uVar5 == 2 && bVar1) {
      uVar4 = 0x47661b1b;
    }
    else if (bVar1) {
      uVar4 = 0x51b74d4d;
    }
    else {
      uVar4 = 0x6b772515;
    }
    func_0x827d5d38(*(undefined4 *)(DAT_833dfa84 + 0x48),0x52f776b2,uVar4);
  }
  local_d0[10] = 0x24df3138;
  local_d0[0xb] = 0x24df3138;
  local_d0[1] = 0x9b439284;
  local_d0[9] = 0x24df3138;
  local_d0[0xc] = 0x24df3138;
  local_d0[2] = 0x84ceee2b;
  local_d0[3] = 0x138e8fb3;
  local_d0[4] = 0xa6e90f60;
  local_d0[0] = 0xeb2f5a01;
  local_d0[5] = 0xdb192b4;
  local_d0[6] = 0x1bfea6d6;
  local_d0[7] = 0x9f300389;
  local_d0[8] = 0x9741d351;
  local_d0[0xd] = 0xd51f3a76;
  local_d0[0xe] = 0x52704664;
  local_d0[0xf] = 0x8df567a;
  local_d0[0x10] = 0x9ab37a8;
  local_d0[0x11] = 0x29f6dab7;
  local_d0[0x12] = 0x9838d0a6;
  local_d0[0x13] = 0xb259fcf0;
  local_d0[0x14] = 0xf9807364;
  local_d0[0x15] = 0x9757e022;
  local_d0[0x16] = 0x841af33;
  local_d0[0x17] = 0x957b5e95;
  local_d0[0x18] = 0x65693c4b;
  local_d0[0x19] = 0x7bae2ef8;
  local_d0[0x1a] = 0xe7357d8c;
  local_d0[0x1b] = 0xe40a12cc;
  uVar2 = *(undefined4 *)((int)local_d0 + (int)((param_2 & 0xffffffff) << 2));
  iVar3 = FUN_827d6650(uVar2);
  if (iVar3 == 0) {
    FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),uVar2,3);
  }
  return;
}

