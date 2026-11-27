// rea decompile_all
// name: FUN_822fb968
// address: 0x822fb968
// body: available
// range: 0x822fb968-0x822fba47 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4bbb710228889f5c6cea28279916814737b49cc99b0d03131d8e949d580e339
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/fight_position_probe/seeds.tsv (sha256 3edb0201b9b5e376394c2c0441cf53cc272655285706b35b329bcec189122064: 13 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822fb968(undefined8 param_1,longlong param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int local_40;
  int local_3c [15];
  undefined2 uVar5;
  
  iVar3 = FUN_82efc900();
  iVar1 = (int)((param_2 + 0x11fU & 0xffffffff) << 2);
  iVar2 = (int)((param_2 + 0x121U & 0xffffffff) << 2);
  uVar4 = 0;
  *(undefined4 *)(iVar1 + iVar3) = 0;
  *(undefined4 *)(iVar2 + iVar3) = 0;
  if ((-1 < (int)param_2) && ((int)param_2 < 10)) {
    uVar4 = *(undefined4 *)((int)((param_2 + 0x5fU & 0xffffffff) << 2) + DAT_83574a08);
  }
  uVar5 = func_0x82c5d3e8(uVar4);
  func_0x82edafa0(DAT_83576fe8,&local_40,uVar5);
  uVar5 = FUN_822fa910(iVar3,param_2);
  func_0x82edafa0(DAT_83576fe8,local_3c,uVar5);
  if (local_40 == local_3c[0]) {
    *(undefined4 *)(iVar1 + iVar3) = 1;
  }
  uVar5 = FUN_822faa10(iVar3,param_2);
  func_0x82edafa0(DAT_83576fe8,local_3c,uVar5);
  if (local_40 == local_3c[0]) {
    *(undefined4 *)(iVar2 + iVar3) = 1;
  }
  return;
}

