// rea decompile_all
// name: FUN_82e8fa28
// address: 0x82e8fa28
// body: available
// range: 0x82e8fa28-0x82e8fbdb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ccf8853d90cae5ebd958ffe6c3463930b1e15c02fff87796222b68db1cc9680
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_gesture_probe/seeds.tsv (sha256 dbd0ce61646c9d40f719b9bc303ca92ea289161b9161aad27ac56e4ec6bb279e: 34 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 33 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82e8fa28(undefined4 *param_1,int param_2)

{
  short sVar1;
  int iVar2;
  
  iVar2 = func_0x822c2840(*(undefined4 *)(param_2 + 0x5c));
  if (((iVar2 == 0) || ((*(short *)(iVar2 + 10) != 3 && (*(short *)(iVar2 + 10) != 4)))) &&
     (iVar2 = func_0x822c2840(*(undefined4 *)(param_2 + 0x5c)), iVar2 != 0)) {
    sVar1 = *(short *)(iVar2 + 8);
    if (sVar1 == 0x19) {
      param_1[1] = 2;
      *param_1 = 0x7a12e;
      param_1[8] = 8;
      param_1[9] = 1;
      goto LAB_82e8fb74;
    }
    if (sVar1 == 0x1a) {
      param_1[1] = 2;
      *param_1 = 0x7a12f;
      param_1[8] = 8;
      param_1[9] = 1;
      goto LAB_82e8fb74;
    }
    if (sVar1 == 0x1b) {
      param_1[1] = 2;
      *param_1 = 0x7a130;
      param_1[8] = 8;
      param_1[9] = 1;
      goto LAB_82e8fb74;
    }
    if (sVar1 == 0x1c) {
      param_1[1] = 2;
      *param_1 = 0x7a131;
      param_1[8] = 8;
      param_1[9] = 1;
      goto LAB_82e8fb74;
    }
  }
  *param_1 = 0xffffffff;
  param_1[9] = 1;
  param_1[8] = 8;
  param_1[1] = 2;
LAB_82e8fb74:
  param_1[0x11] = 0xffffffff;
  param_1[0x10] = 0xffffffff;
  param_1[0xf] = 0xffffffff;
  param_1[0x13] = 0;
  param_1[0x12] = 0;
  param_1[0xe] = 0;
  param_1[7] = 0;
  param_1[0xd] = 0;
  param_1[4] = 0;
  param_1[0xc] = 0;
  param_1[0xb] = 0xffffffff;
  param_1[10] = 0;
  param_1[6] = 0;
  param_1[5] = 0;
  param_1[3] = 0xffffffff;
  param_1[2] = 0;
  return param_1;
}

