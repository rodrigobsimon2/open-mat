// rea decompile_all
// name: entry
// address: 0x82236dc0
// body: available
// range: 0x82236dc0-0x82236e77 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7c39c59cc794f8a0d41ad210fe056ea3a064b8cf1cdb375098497684eec376ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_cycle_bounds_probe/seeds.tsv (sha256 c0c5c5315d6792b136f45e59a901260155861b33287eae03c7f507f747428688: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(int param_1,undefined8 param_2,undefined8 param_3,undefined4 param_4,undefined8 param_5,
          int param_6,undefined8 param_7,int param_8)

{
  uint uVar1;
  undefined2 uVar2;
  undefined2 *puVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined1 *puVar6;
  undefined4 in_r11;
  longlong lVar7;
  double in_f0;
  
  uVar2 = (undefined2)param_4;
  *(undefined4 *)(param_1 + 0x2d0) = in_r11;
  *(undefined4 *)(param_1 + 0x2d4) = in_r11;
  *(undefined4 *)(param_1 + 0x2d8) = in_r11;
  *(undefined4 *)(param_1 + 0x2dc) = in_r11;
  *(undefined4 *)(param_1 + 0x2e0) = in_r11;
  uVar1 = *(uint *)(param_8 + 0x645c);
  if ((uVar1 & 1) == 0) {
    *(undefined4 *)(param_6 + 0x6458) = param_4;
    *(uint *)(param_8 + 0x645c) = uVar1 | 1;
    uVar4 = param_4;
  }
  else {
    uVar4 = *(undefined4 *)(param_6 + 0x6458);
  }
  *(undefined4 *)(param_1 + 0x2ec) = uVar4;
  *(undefined4 *)(param_1 + 0x2f0) = in_r11;
  *(undefined4 *)(param_1 + 0x2f4) = in_r11;
  uVar1 = *(uint *)(param_8 + 0x645c);
  if ((uVar1 & 1) == 0) {
    *(undefined4 *)(param_6 + 0x6458) = param_4;
    *(uint *)(param_8 + 0x645c) = uVar1 | 1;
  }
  else {
    param_4 = *(undefined4 *)(param_6 + 0x6458);
  }
  *(undefined4 *)(param_1 + 0x2ec) = param_4;
  *(float *)(param_1 + 0x2e4) = (float)in_f0;
  puVar6 = (undefined1 *)(param_1 + -1);
  *(float *)(param_1 + 0x2e8) = (float)in_f0;
  puVar3 = (undefined2 *)(param_1 + 0x1f2);
  puVar5 = (undefined4 *)(param_1 + 0x60);
  lVar7 = 0x32;
  do {
    puVar6[1] = (char)in_r11;
    puVar6 = puVar6 + 2;
    *puVar6 = (char)in_r11;
    puVar5[1] = in_r11;
    puVar5 = puVar5 + 2;
    *puVar5 = in_r11;
    puVar3[1] = uVar2;
    puVar3 = puVar3 + 2;
    *puVar3 = uVar2;
    lVar7 = lVar7 + -1;
  } while (lVar7 != 0);
  *(undefined4 *)(param_1 + 0x2cc) = in_r11;
  *(undefined4 *)(param_1 + 0x2f8) = in_r11;
  return;
}

