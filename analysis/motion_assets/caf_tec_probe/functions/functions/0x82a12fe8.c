// rea decompile_all
// name: FUN_82a12fe8
// address: 0x82a12fe8
// body: available
// range: 0x82a12fe8-0x82a13157 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a96dd742fea14ec12719f593355c3e8ce0c53eb8f6604db7b57c2c046421a4ee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_tec_probe/seeds.tsv (sha256 6349034c551bbdfa6bde9ee37bdb753d7fa07d6ffd2be5948f93ab41582b718a: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82a12fe8(undefined8 param_1,ulonglong param_2,int param_3)

{
  int *piVar1;
  undefined8 uVar2;
  undefined4 uVar3;
  ulonglong uVar4;
  undefined *puVar5;
  code *pcVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  char *local_50 [4];
  char *local_40;
  
  piVar1 = (int *)FUN_82efc90c();
  local_50[0] = "SelectCtrl_0001";
  local_50[1] = "InstanceCt_0000";
  local_50[2] = "InstanceCt_0001";
  local_50[3] = "InstanceCt_0002";
  local_40 = "InstanceCt_0003";
  if (param_3 < 0x4b) {
    uVar3 = *(undefined4 *)((int)((param_2 & 0xffffffff) << 2) + (int)local_50);
    uVar7 = 0;
    uVar8 = 0x3ff0000000000000;
    (**(code **)(*piVar1 + 0xa0))
              (0,0x3ff0000000000000,piVar1,0xffffffff82117ca8,0xffffffff82117cb4,uVar3,0,
               0xffffffff82180000,local_50,0);
    puVar5 = (undefined *)*piVar1;
    uVar2 = 0xffffffff82117c9c;
    pcVar6 = *(code **)(puVar5 + 0xa0);
    uVar4 = ZEXT48(pcVar6);
  }
  else {
    uVar4 = (param_2 & 0x3fffffff) << 2;
    if (param_3 < 0x50) {
      uVar2 = 0xffffffff82117c94;
    }
    else if (param_3 < 0x55) {
      uVar2 = 0xffffffff82117c8c;
    }
    else if (param_3 < 0x5a) {
      uVar2 = 0xffffffff82117c84;
    }
    else {
      uVar2 = 0xffffffff82117c7c;
    }
    puVar5 = &UNK_82140000;
    pcVar6 = *(code **)(*piVar1 + 0xa0);
    uVar3 = *(undefined4 *)((int)local_50 + (int)uVar4);
    uVar7 = 0;
    uVar8 = 0x3ff0000000000000;
  }
  (*pcVar6)(uVar7,uVar8,piVar1,uVar2,0xffffffff82117cb4,uVar3,0,uVar4,puVar5,0);
  return;
}

