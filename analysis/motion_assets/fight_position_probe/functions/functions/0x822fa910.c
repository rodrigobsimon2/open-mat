// rea decompile_all
// name: FUN_822fa910
// address: 0x822fa910
// body: available
// range: 0x822fa910-0x822faa0f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4bbb710228889f5c6cea28279916814737b49cc99b0d03131d8e949d580e339
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/fight_position_probe/seeds.tsv (sha256 3edb0201b9b5e376394c2c0441cf53cc272655285706b35b329bcec189122064: 13 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined2 FUN_822fa910(int param_1,int param_2)

{
  int iVar2;
  undefined8 uVar1;
  undefined2 *puVar3;
  undefined4 uVar4;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  iVar2 = func_0x82ef47e0(DAT_83577bb0,*(undefined4 *)(param_1 + 0x2c));
  if (param_2 == 0) {
    local_60 = *(undefined4 *)(iVar2 + 4);
  }
  else {
    local_60 = *(undefined4 *)(iVar2 + 0x1c);
  }
  local_58 = 0;
  local_54 = 0xffffffff;
  local_50 = 0;
  local_5c = 2;
  local_44 = 0;
  local_4c = 0;
  local_48 = 0;
  local_40 = 8;
  local_3c = 1;
  local_38 = 0;
  local_34 = 0xffffffff;
  local_30 = 0;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0xffffffff;
  local_20 = 0xffffffff;
  local_1c = 0xffffffff;
  local_18 = 0;
  local_14 = 0;
  if ((param_2 < 0) || (9 < param_2)) {
    uVar4 = 0;
  }
  else {
    uVar4 = *(undefined4 *)((param_2 + 0x5f) * 4 + DAT_83574a08);
  }
  uVar1 = func_0x82b994e8(uVar4,&local_60);
  puVar3 = (undefined2 *)func_0x82b99578(uVar4,uVar1);
  return *puVar3;
}

