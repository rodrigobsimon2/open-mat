// rea decompile_all
// name: FUN_82c00b38
// address: 0x82c00b38
// body: available
// range: 0x82c00b38-0x82c00c5f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b665e2492bc3102890e22d4231c89e4f4126628f7f3fbb8439a143fc73e1a9a4
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_mix_caller_probe/seeds.tsv (sha256 b07477f9797e3211e489b578c8ac17c81cf23af459cc4be88b107afdafe39485: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c00b38(int param_1,int param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  
  *(undefined4 *)(param_1 + 0x274) = 0;
  *(undefined4 *)(param_1 + 0x260) = 0;
  *(undefined4 *)(param_1 + 0x264) = 0;
  *(undefined4 *)(param_1 + 0x268) = 0;
  *(undefined4 *)(param_1 + 0x26c) = 0;
  *(undefined4 *)(param_1 + 0x270) = 0;
  *(undefined4 *)(param_1 + 0x288) = 0;
  *(undefined4 *)(param_1 + 0x284) = 0;
  *(undefined4 *)(param_1 + 0x280) = 0;
  *(undefined4 *)(param_1 + 0x28c) = 0x3f800000;
  *(undefined4 *)(param_1 + 0x298) = 0;
  *(undefined4 *)(param_1 + 0x294) = 0;
  *(undefined4 *)(param_1 + 0x290) = 0;
  *(undefined4 *)(param_1 + 0x29c) = 0x3f800000;
  *(undefined4 *)(param_1 + 0x2b8) = 0;
  *(undefined4 *)(param_1 + 0x2b4) = 0;
  *(undefined4 *)(param_1 + 0x2b0) = 0;
  *(undefined4 *)(param_1 + 700) = 0x3f800000;
  *(undefined4 *)(param_1 + 0x2c0) = 0xbf800000;
  *(undefined4 *)(param_1 + 0x2d8) = 0;
  *(undefined4 *)(param_1 + 0x2d4) = 0;
  *(undefined4 *)(param_1 + 0x2d0) = 0;
  *(undefined4 *)(param_1 + 0x2dc) = 0x3f800000;
  if (param_2 != 0) {
    *(undefined4 *)(param_1 + 0x150) = 0;
    return;
  }
  if (*(int *)(param_1 + 0x150) != 1) {
    return;
  }
  fVar1 = *(float *)(param_1 + 0x160);
  fVar2 = *(float *)(param_1 + 0x170);
  *(undefined4 *)(param_1 + 0x150) = 2;
  if (fVar1 < fVar2) {
    fVar3 = *(float *)(param_1 + 0x164);
    if (fVar2 < fVar3) {
      *(undefined4 *)(param_1 + 0x24) = 0;
      *(float *)(param_1 + 0x170) =
           *(float *)(param_1 + 0x16c) -
           ((*(float *)(param_1 + 0x16c) - fVar3) * (fVar2 - fVar1)) / (fVar3 - fVar1);
    }
  }
  else {
    *(undefined4 *)(param_1 + 0x150) = 0;
  }
  fVar1 = *(float *)(param_1 + 0x16c) - *(float *)(param_1 + 0x170);
  if (60.0 < fVar1) {
    fVar2 = *(float *)(param_1 + 0x164);
    fVar1 = 60.0 / fVar1;
    *(float *)(param_1 + 0x170) = (*(float *)(param_1 + 0x170) - fVar2) * fVar1 + fVar2;
    *(float *)(param_1 + 0x16c) = (*(float *)(param_1 + 0x16c) - fVar2) * fVar1 + fVar2;
  }
  *(undefined4 *)(param_1 + 0x2fc) = 0;
  return;
}

