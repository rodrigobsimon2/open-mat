// rea decompile_all
// name: FUN_82ef2718
// address: 0x82ef2718
// body: available
// range: 0x82ef2718-0x82ef282f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: dacfc6ee1495cbdaf89b904a2f3825f5a7299de0a46c8823bf648ee992a7d757
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_waza_descriptor_probe/seeds.tsv (sha256 4944f4d562097e3e8b0d235d22cba55ac9c84dd473f4688d36f2c33b942c5a0f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 *
FUN_82ef2718(undefined4 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
            undefined8 param_5)

{
  undefined4 uVar1;
  int iVar2;
  
  iVar2 = FUN_82ef25d8(param_2,param_3,param_4,param_5);
  if (iVar2 != 0) {
    if (*(int *)(iVar2 + 0x18) != 0) {
      uVar1 = *(undefined4 *)(*(int *)(iVar2 + 0x18) + 0x18);
      param_1[1] = 2;
      param_1[8] = 8;
      param_1[9] = 1;
      *param_1 = uVar1;
      goto LAB_82ef27cc;
    }
    if (*(undefined4 **)(iVar2 + 0x1c) != (undefined4 *)0x0) {
      uVar1 = **(undefined4 **)(iVar2 + 0x1c);
      param_1[1] = 3;
      param_1[8] = 8;
      param_1[9] = 1;
      *param_1 = uVar1;
      goto LAB_82ef27cc;
    }
  }
  *param_1 = 0;
  param_1[1] = 0;
  param_1[8] = 8;
  param_1[9] = 1;
LAB_82ef27cc:
  param_1[2] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[3] = 0xffffffff;
  param_1[10] = 0;
  param_1[0xb] = 0xffffffff;
  param_1[4] = 0;
  param_1[0xc] = 0;
  param_1[7] = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  param_1[0xf] = 0xffffffff;
  param_1[0x10] = 0xffffffff;
  param_1[0x11] = 0xffffffff;
  param_1[0x12] = 0;
  param_1[0x13] = 0;
  return param_1;
}

