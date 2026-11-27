// rea decompile_all
// name: FUN_82dbebf0
// address: 0x82dbebf0
// body: available
// range: 0x82dbebf0-0x82dbee27 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82dbebf0(undefined8 param_1,ulonglong param_2)

{
  bool bVar1;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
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
  
  iVar4 = FUN_82efc908();
  iVar7 = *(int *)(iVar4 + 0x1c);
  iVar5 = (**(code **)(**(int **)(iVar4 + 0x10) + 0xb8))();
  if ((iVar5 != 0) && ((param_2 & 0xffffffff) < 8)) {
    bVar1 = (int)param_2 != 0;
    if (param_2 == 1 && bVar1) {
      param_2 = 0x259;
    }
    else if (param_2 == 2 && bVar1) {
      param_2 = 0x25a;
    }
    else if (((param_2 != 3 || !bVar1) && (param_2 != 4 || !bVar1)) && (param_2 != 5 || !bVar1)) {
      if (param_2 == 6 && bVar1) {
        param_2 = 0x25b;
      }
      else if (bVar1) {
        param_2 = 0x25c;
      }
      else {
        param_2 = 600;
      }
    }
  }
  iVar5 = (int)param_2;
  *(undefined4 *)(iVar4 + 0x608) = *(undefined4 *)(iVar4 + 0x604);
  if ((iVar5 == -1) || (0x3e9 < iVar5)) {
    *(undefined4 *)(iVar4 + 0x604) = 0xffffffff;
    *(undefined4 *)(iVar4 + 0x1c) = *(undefined4 *)(iVar4 + 0x18);
  }
  else {
    uVar3 = *(undefined4 *)((int)((param_2 & 0xffffffff) << 2) + *(int *)(iVar4 + 0x14));
    *(int *)(iVar4 + 0x604) = iVar5;
    *(undefined4 *)(iVar4 + 0x1c) = uVar3;
  }
  iVar6 = (**(code **)(**(int **)(iVar4 + 0x10) + 0x180))();
  piVar2 = *(int **)(iVar4 + 0x10);
  iVar5 = piVar2[0x1077];
  if (iVar5 < 0) {
    iVar5 = (**(code **)(*piVar2 + 0x17c))(piVar2);
  }
  if ((iVar7 != *(int *)(iVar4 + 0x1c)) || (iVar5 != iVar6)) {
    local_80 = 0xffffffff;
    local_74 = 0xffffffff;
    local_54 = 0xffffffff;
    local_78 = 0;
    local_7c = 2;
    local_6c = 0;
    local_70 = 0;
    local_68 = 0;
    local_64 = 0;
    local_60 = 8;
    local_5c = 1;
    local_58 = 0;
    local_50 = 0;
    local_4c = 0;
    local_48 = 0;
    local_44 = 0xffffffff;
    local_40 = 0xffffffff;
    local_3c = 0xffffffff;
    local_38 = 0;
    local_34 = 0;
    if (iVar7 != 0) {
      func_0x82e98460(iVar7,&local_80);
      func_0x82e99c70(iVar7,0);
      func_0x82e97ec0(iVar7,0);
    }
    if (*(int *)(iVar4 + 0x1c) != 0) {
      iVar7 = (**(code **)(**(int **)(iVar4 + 0x10) + 0xb8))();
      if (iVar7 == 0) {
        if ((((0xdb < *(int *)(iVar4 + 0x604)) && (*(int *)(iVar4 + 0x604) < 0xe2)) &&
            ((*(int *)(iVar4 + 0x608) < 0xdc || (0xe1 < *(int *)(iVar4 + 0x608))))) &&
           (DAT_8344ac98 != 0)) {
          func_0x82b944a0(DAT_8344ac98,*(undefined4 *)(*(int *)(iVar4 + 0x10) + 0x664));
        }
      }
      func_0x82e99c70(*(undefined4 *)(iVar4 + 0x1c),&local_80);
      func_0x82e97ec0(*(undefined4 *)(iVar4 + 0x1c),1);
    }
  }
  return;
}

