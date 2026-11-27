// rea decompile_all
// name: entry
// address: 0x82d84950
// body: available
// range: 0x82d84950-0x82d84a6b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00e21812aa2f2f3c7a884ae498d2b912f951267892eeec4837b38d7b6d683272
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d849b8 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82d84a68 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_finish_lookup_probe/seeds.tsv (sha256 669a3ccc6019cce7e0c2574f9d56acf312e05e69e576c01e38d6f029ad13d407: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

{
  undefined4 *puVar3;
  undefined8 uVar1;
  int iVar4;
  undefined8 uVar2;
  undefined8 in_r6;
  undefined8 in_r7;
  undefined4 uStack_e0;
  undefined4 auStack_dc [3];
  int aiStack_d0 [20];
  undefined1 auStack_80 [128];
  
  puVar3 = (undefined4 *)FUN_82efc904();
  uVar1 = func_0x82d84140(puVar3,in_r6);
  func_0x82d84218(puVar3,uVar1,in_r6,in_r7);
  uVar1 = func_0x82e96a20(DAT_83541e0c);
  aiStack_d0[0] = (int)uVar1;
  if (aiStack_d0[0] == -1) {
    FUN_82efc954();
    return;
  }
  aiStack_d0[2] = 0;
  aiStack_d0[3] = 0xffffffff;
  aiStack_d0[4] = 0;
  aiStack_d0[1] = 2;
  aiStack_d0[7] = 0;
  aiStack_d0[5] = 0;
  aiStack_d0[6] = 0;
  aiStack_d0[8] = 8;
  aiStack_d0[9] = 1;
  aiStack_d0[10] = 0;
  aiStack_d0[0xb] = 0xffffffff;
  aiStack_d0[0xc] = 0;
  aiStack_d0[0xd] = 0;
  aiStack_d0[0xe] = 0;
  aiStack_d0[0xf] = 0xffffffff;
  aiStack_d0[0x10] = 0xffffffff;
  aiStack_d0[0x11] = 0xffffffff;
  aiStack_d0[0x12] = 0;
  aiStack_d0[0x13] = 0;
  FUN_82efcac0(auStack_80,aiStack_d0,0x50);
  uStack_e0 = 0;
  auStack_dc[0] = 0;
  iVar4 = func_0x82b9d0f0(*puVar3,auStack_80,&uStack_e0,auStack_dc);
  uVar2 = 0xffffffffffffffff;
  if (iVar4 != 0) {
    uVar2 = uVar1;
  }
  FUN_82efc954(uVar2);
  return;
}

