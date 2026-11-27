// rea decompile_all
// name: FUN_82dc2cd0
// address: 0x82dc2cd0
// body: available
// range: 0x82dc2cd0-0x82dc2e1b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82dc2cd0(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  undefined4 *puVar4;
  int iVar5;
  double dVar6;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  
  puVar1 = (undefined4 *)FUN_82efc900();
  puVar1[2] = 0;
  dVar6 = 0.0;
  iVar5 = 1;
  puVar1[4] = 0;
  puVar1[7] = 0;
  *puVar1 = 0xffffffff;
  puVar1[1] = 2;
  puVar1[3] = 0xffffffff;
  puVar1[5] = 0;
  puVar1[6] = 0;
  puVar1[8] = 8;
  puVar1[9] = 1;
  puVar1[10] = 0;
  puVar1[0xb] = 0xffffffff;
  puVar1[0xc] = 0;
  puVar1[0xd] = 0;
  puVar1[0xe] = 0;
  puVar1[0xf] = 0xffffffff;
  puVar1[0x10] = 0xffffffff;
  puVar1[0x11] = 0xffffffff;
  puVar1[0x12] = 0;
  puVar1[0x13] = 0;
  iVar2 = func_0x822c2840(param_3);
  if ((iVar2 == 0) || (*(short *)(iVar2 + 2) != 7)) {
    iVar5 = 0;
  }
  uVar3 = (**(code **)(*(int *)param_3 + 0x180))(param_3);
  iVar2 = ((int *)param_3)[0x3dc];
  puVar1[6] = uVar3;
  puVar1[4] = (float)dVar6;
  puVar1[7] = (float)dVar6;
  local_48 = 0x25c;
  local_4c = 0x25f;
  local_44 = 0x25e;
  local_50 = 0x25d;
  puVar1[1] = 2;
  puVar1[2] = 0;
  puVar1[3] = 0xffffffff;
  puVar4 = &local_50;
  puVar1[10] = 0;
  puVar1[0xd] = 0;
  puVar1[0xb] = 0xffffffff;
  puVar1[0xc] = 0;
  puVar1[0xe] = 0;
  puVar1[0xf] = 0xffffffff;
  puVar1[0x10] = 0xffffffff;
  puVar1[0x11] = 0xffffffff;
  if ((uint)LZCOUNT(iVar2 + -1) >> 5 == uVar3) {
    puVar4 = &local_48;
  }
  *puVar1 = puVar4[iVar5];
  return puVar1;
}

