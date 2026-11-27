// rea decompile_all
// name: FUN_82db1918
// address: 0x82db1918
// body: available
// range: 0x82db1918-0x82db1ae7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: dacfc6ee1495cbdaf89b904a2f3825f5a7299de0a46c8823bf648ee992a7d757
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82db1ac8 to 0x82efc950 FUN_82efc950 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82db1ae4 to 0x82efc950 FUN_82efc950 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_waza_descriptor_probe/seeds.tsv (sha256 4944f4d562097e3e8b0d235d22cba55ac9c84dd473f4688d36f2c33b942c5a0f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82db1918(undefined8 param_1,ulonglong param_2,undefined8 param_3)

{
  short sVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar5;
  undefined8 uVar4;
  int iVar6;
  int iVar7;
  undefined4 local_a0 [4];
  undefined1 auStack_90 [4];
  int local_8c;
  
  puVar5 = (undefined4 *)FUN_82efc900();
  if ((param_2 & 0xffffffff) == 0) {
    *puVar5 = 0;
    puVar5[1] = 0;
    puVar5[8] = 8;
    puVar5[9] = 1;
  }
  else {
    iVar3 = (int)param_2;
    iVar2 = *(int *)(iVar3 + 0x3c7c);
    local_a0[0] = 0xf;
    local_a0[1] = 0x11;
    local_a0[2] = 0x10;
    local_a0[3] = 0x12;
    if (*(int *)(iVar3 + 0x3cbc) != 0) {
      iVar7 = 0;
      do {
        func_0x82d87218(auStack_90,*(undefined4 *)(iVar3 + 0x552c),param_2,param_3,
                        local_a0[(uint)(iVar2 == 1) * 2 + iVar7],0);
        if (local_8c == 3) {
          uVar4 = func_0x82b9c7e8(param_2,auStack_90);
          iVar6 = func_0x82b97330(param_2,uVar4);
        }
        else {
          uVar4 = func_0x82b994e8();
          iVar6 = func_0x82b99578(param_2,uVar4);
        }
        if (((iVar6 != 0) &&
            ((((sVar1 = *(short *)(iVar6 + 10), sVar1 == 0x25e || (sVar1 == 0x26e)) ||
              (sVar1 == 0x25f)) || (sVar1 == 0x26b)))) &&
           (iVar6 = func_0x82d6a8a0(param_2,auStack_90,0), iVar6 != 0)) {
          FUN_82efcac0(puVar5,auStack_90,0x50);
          FUN_82efc950(puVar5);
          return;
        }
        iVar7 = iVar7 + 1;
      } while (iVar7 < 2);
    }
    *puVar5 = 0xffffffff;
    puVar5[1] = 2;
    puVar5[8] = 8;
    puVar5[9] = 1;
  }
  puVar5[0x13] = 0;
  puVar5[0x12] = 0;
  puVar5[0x11] = 0xffffffff;
  puVar5[0x10] = 0xffffffff;
  puVar5[0xf] = 0xffffffff;
  puVar5[0xe] = 0;
  puVar5[7] = 0;
  puVar5[0xd] = 0;
  puVar5[4] = 0;
  puVar5[0xc] = 0;
  puVar5[0xb] = 0xffffffff;
  puVar5[10] = 0;
  puVar5[3] = 0xffffffff;
  puVar5[6] = 0;
  puVar5[5] = 0;
  puVar5[2] = 0;
  FUN_82efc950(puVar5);
  return;
}

