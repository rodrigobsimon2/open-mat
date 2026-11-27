// rea decompile_all
// name: FUN_82bc2ec0
// address: 0x82bc2ec0
// body: available
// range: 0x82bc2ec0-0x82bc2f6f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ec69310e6fa54f0c629d939c01c86740299604b78cb81859b63ddde4379abd2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stadium_camera_followup_probe/seeds.tsv (sha256 753140768fe53c22a967a85b49f947dcbe682fad66fa2a87d325e0698b9c44cb: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bc2ec0(int *param_1)

{
  float fVar1;
  float fVar2;
  int iVar3;
  int iVar4;
  undefined4 uStack_20;
  undefined4 uStack_18;
  
  iVar4 = (**(code **)(*param_1 + 4))(param_1,0xffffffffffffffff);
  iVar3 = iRam833c88bc;
  uStack_20 = (float)((ulonglong)*(undefined8 *)(iVar4 + 0x30) >> 0x20);
  uStack_18 = (float)((ulonglong)*(undefined8 *)(iVar4 + 0x38) >> 0x20);
  fVar1 = SQRT(uStack_18 * uStack_18 + uStack_20 * uStack_20);
  fVar2 = 4000.0;
  if (4000.0 < fVar1) {
    fVar2 = fVar1;
  }
  *(float *)(iRam833c88bc + 0x80) = fVar2 + 2000.0;
  *(float *)(iVar3 + 0x8c) = fVar2 + 1000.0;
  *(float *)(iVar3 + 0x78) = fVar2;
  *(undefined4 *)(iVar3 + 0x88) = 0;
  *(undefined4 *)(iVar3 + 0x7c) = 0;
  return;
}

