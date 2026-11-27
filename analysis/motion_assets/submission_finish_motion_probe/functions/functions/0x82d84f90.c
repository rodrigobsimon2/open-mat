// rea decompile_all
// name: FUN_82d84f90
// address: 0x82d84f90
// body: available
// range: 0x82d84f90-0x82d85217 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7fa5978f264c8877b98de232f812fc1a9b3a971ec0f7c81c35087bb97f07b987
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d8511c to 0x82efc934 FUN_82efc934 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_finish_motion_probe/seeds.tsv (sha256 e83328d9cee993d8a308ef8e74c93d9e10e1fe177e7eec21b314d27f5472a248: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x82d8518c) */
/* WARNING: Removing unreachable block (ram,0x82d85190) */
/* WARNING: Removing unreachable block (ram,0x82d8519c) */

void FUN_82d84f90(undefined8 param_1,undefined8 param_2,undefined8 param_3,ulonglong param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7)

{
  int iVar3;
  int iVar4;
  undefined8 uVar1;
  char cVar5;
  undefined8 uVar2;
  undefined1 *puVar6;
  undefined1 *puVar7;
  longlong lVar8;
  undefined1 uStack_1b1;
  undefined1 auStack_1b0 [8];
  undefined4 auStack_1a8 [2];
  undefined4 uStack_1a0;
  undefined4 uStack_19c;
  undefined4 uStack_198;
  undefined4 uStack_194;
  undefined4 uStack_190;
  undefined4 uStack_18c;
  undefined4 uStack_188;
  undefined4 uStack_184;
  undefined4 uStack_180;
  undefined4 uStack_17c;
  undefined4 uStack_178;
  undefined4 uStack_174;
  undefined4 uStack_170;
  undefined4 uStack_16c;
  undefined4 uStack_168;
  undefined4 uStack_164;
  undefined4 uStack_160;
  undefined4 uStack_15c;
  undefined4 uStack_158;
  undefined4 uStack_154;
  undefined1 auStack_150 [16];
  int iStack_140;
  undefined4 uStack_13c;
  undefined4 uStack_138;
  undefined4 uStack_134;
  undefined1 auStack_130 [16];
  undefined1 auStack_120 [288];
  
  iVar3 = FUN_82efc8e4();
  iVar4 = func_0x82d70ff0(param_3);
  if ((iVar4 != 0) || (iVar4 = FUN_82d84a70(param_2,param_3,param_6), iVar4 != 0)) {
    *(undefined4 *)(iVar3 + 0x10) = 0;
    *(undefined4 *)(iVar3 + 0x1c) = 0;
    *(undefined4 *)(iVar3 + 0x20) = 8;
    *(undefined4 *)(iVar3 + 0x24) = 1;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  auStack_1a8[0] = 0;
  uStack_190 = 0;
  uStack_1a0 = 0;
  uStack_184 = 0;
  uStack_19c = 0;
  uStack_198 = 0;
  uStack_194 = 0xffffffff;
  uStack_18c = 0;
  uStack_188 = 0;
  uStack_180 = 8;
  uStack_17c = 1;
  uStack_178 = 0;
  uStack_174 = 0xffffffff;
  uStack_170 = 0;
  uStack_16c = 0;
  uStack_168 = 0;
  uStack_164 = 0xffffffff;
  uStack_160 = 0xffffffff;
  uStack_15c = 0xffffffff;
  uStack_158 = 0;
  uStack_154 = 0;
  FUN_82d847a8(*(undefined4 *)param_2,auStack_150);
  func_0x82d83d48(auStack_1b0,param_2,param_3,param_5);
  iVar4 = func_0x82ef1220(auStack_1b0);
  if (iVar4 == 0) {
    uVar1 = FUN_82d84de8(auStack_120,param_2,auStack_1b0,auStack_150,param_4,param_7,auStack_1a8);
    FUN_82efcac0(&uStack_1a0,uVar1,0x50);
  }
  cVar5 = func_0x82904660(&uStack_1a0);
  if (cVar5 == '\0') {
    if ((int)param_6 == 2) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
    uVar1 = func_0x82d71788(param_3);
    uVar2 = func_0x82d72a08(param_3);
    func_0x82d721d8(uVar2,uVar1);
    uStack_13c = func_0x82d72308(param_3);
    uStack_138 = func_0x82d72278(param_3);
    uStack_134 = func_0x82d72a08(param_3);
    if (iStack_140 != (int)param_3) {
      iVar3 = func_0x82d83d48(auStack_130,param_2,iStack_140,param_5);
      puVar7 = &uStack_1b1;
      puVar6 = (undefined1 *)(iVar3 + -1);
      lVar8 = 6;
      do {
        puVar6 = puVar6 + 1;
        puVar7 = puVar7 + 1;
        *puVar7 = *puVar6;
        lVar8 = lVar8 + -1;
      } while (lVar8 != 0);
      iVar3 = func_0x82ef1220(auStack_1b0);
      if (iVar3 == 0) {
        uVar1 = FUN_82d84de8(auStack_120,param_2,auStack_1b0,auStack_150,param_4,param_7,0);
        FUN_82efcac0(&uStack_1a0,uVar1,0x50);
      }
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if ((param_4 & 0xffffffff) != 0) {
    *(undefined4 *)param_4 = (int)param_5;
  }
  FUN_82efcac0(iVar3,&uStack_1a0,0x50);
  FUN_82efc934(iVar3);
  return;
}

