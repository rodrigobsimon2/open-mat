// rea decompile_all
// name: FUN_822c3220
// address: 0x822c3220
// body: available
// range: 0x822c3220-0x822c3273 inclusive
// range: 0x822c329c-0x822c34ff inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_822c3220(undefined8 param_1,undefined4 param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined4 local_130 [12];
  undefined4 local_100 [12];
  undefined4 local_d0 [12];
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_70 [12];
  undefined4 local_40 [10];
  
  if ((int)param_3 < 0) {
    return 0x20;
  }
  uVar3 = 0x20;
  switch(param_2) {
  case 1:
    local_130[3] = 0x12;
    local_130[4] = 0x20;
    local_130[5] = 0x20;
    local_130[6] = 0x20;
    local_130[7] = 0x20;
    local_130[8] = 0x20;
    goto LAB_822c34c0;
  case 2:
    local_130[3] = 0x12;
    break;
  default:
    goto switchD_822c3270_caseD_3;
  case 9:
    local_130[0] = 0x20;
    local_130[1] = 0x20;
    local_130[5] = 4;
    local_100[5] = 4;
    local_130[2] = 0x20;
    local_130[4] = 3;
    local_130[6] = 6;
    local_130[3] = 5;
    local_130[7] = 7;
    local_130[8] = 10;
    local_130[9] = 0x20;
    local_a0 = 0x20;
    local_9c = 0x20;
    local_98 = 0x20;
    local_94 = 0x20;
    local_90 = 0x20;
    local_8c = 0x20;
    local_88 = 0x20;
    local_84 = 0x20;
    local_80 = 0x20;
    local_7c = 0x20;
    local_100[0] = 0x20;
    local_100[1] = 0x20;
    local_100[2] = 0x20;
    local_100[3] = 9;
    local_100[4] = 3;
    local_100[6] = 6;
    local_100[7] = 7;
    local_100[8] = 0x20;
    local_100[9] = 10;
    local_d0[0] = 0x20;
    local_d0[1] = 0x20;
    local_d0[2] = 0x20;
    local_d0[3] = 0x20;
    local_d0[4] = 0x20;
    local_d0[5] = 0x20;
    local_d0[6] = 6;
    local_d0[7] = 7;
    local_d0[8] = 0x20;
    local_d0[9] = 10;
    local_70[0] = 0x20;
    local_70[1] = 0x20;
    local_70[2] = 0x20;
    local_70[3] = 9;
    local_70[4] = 3;
    local_70[5] = 5;
    local_70[6] = 6;
    local_70[7] = 8;
    local_70[8] = 10;
    local_70[9] = 0x20;
    local_40[0] = 0x20;
    local_40[1] = 0x20;
    local_40[2] = 0x20;
    local_40[3] = 9;
    local_40[4] = 3;
    local_40[5] = 5;
    local_40[6] = 6;
    local_40[7] = 8;
    local_40[8] = 10;
    local_40[9] = 0x20;
    if (9 < (int)param_3) {
      return 0x20;
    }
    iVar1 = func_0x82ecf7c0(0x20);
    if (iVar1 != 0) {
      iVar2 = 0;
      iVar1 = func_0x82322688();
      if (iVar1 != 0) {
        func_0x82322688();
        iVar2 = func_0x823247d8();
      }
      if ((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) {
        if (iVar2 == 0) {
          return local_100[param_3];
        }
        return local_d0[param_3];
      }
      if (iVar2 == 0) {
        return local_70[param_3];
      }
      return local_40[param_3];
    }
    iVar1 = func_0x82b44c08();
    puVar4 = &local_a0;
    if (iVar1 != 0) {
      puVar4 = local_130;
    }
    return puVar4[param_3];
  case 10:
    local_130[3] = 0xc;
  }
  local_130[8] = 0xb;
  local_130[7] = 7;
  local_130[6] = 6;
  local_130[5] = 4;
  local_130[4] = 3;
LAB_822c34c0:
  local_130[0] = 0x20;
  local_130[1] = 0x20;
  local_130[2] = 0x20;
  local_130[9] = 0x20;
  if (param_3 < 10) {
    uVar3 = local_130[param_3];
  }
switchD_822c3270_caseD_3:
  return uVar3;
}

