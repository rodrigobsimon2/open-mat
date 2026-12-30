// rea decompile_all
// name: FUN_822beaf8
// address: 0x822beaf8
// body: available
// range: 0x822beaf8-0x822bed87 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822beaf8(int param_1,ulonglong param_2,uint *param_3,longlong param_4,int param_5)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  longlong lVar5;
  undefined *local_90 [3];
  undefined4 local_84;
  uint local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined *local_70 [3];
  undefined4 local_64;
  uint local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined *local_50 [3];
  undefined4 local_44;
  uint local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined *local_30 [3];
  undefined4 local_24;
  uint local_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  if (((param_3 != (uint *)0x0) && (0 < (int)param_4)) && ((param_2 & 0xffffffff) < 7)) {
    bVar1 = (int)param_2 != 0;
    if (param_2 == 1 && bVar1) {
      if ((int)*param_3 < 8) {
        *(uint *)(param_5 + 0x76c) =
             *(uint *)(param_5 + 0x76c) & 0xffff807f |
             ((1 << (*param_3 & 0x3f)) << 7 | *(uint *)(param_5 + 0x76c)) & 0x7f80;
        return;
      }
    }
    else if (param_2 == 2 && bVar1) {
      iVar3 = *(int *)(param_1 + 0x70);
      if (((499 < iVar3) && (iVar3 < 0x1fb)) || ((0x1fa < iVar3 && (iVar3 < 0x1fc)))) {
        if (0x1f5 < iVar3) {
          iVar3 = iVar3 + -1;
        }
        iVar4 = iVar3 + -500;
        if ((*(uint *)(param_5 + 0x770) & 0x20000000) != 0) {
          iVar4 = iVar3 + -0x1ed;
        }
        *(uint *)(param_5 + 0x8f0) = param_3[iVar4];
        return;
      }
    }
    else {
      if (param_2 == 3 && bVar1) {
        local_80 = *param_3;
        local_78 = 0;
        local_90[0] = &DAT_8200ef08;
        local_84 = 2;
        local_7c = 1;
        func_0x822a59a8(param_5,local_90,param_3 + 1);
        func_0x822a5490(local_90);
        return;
      }
      if (param_2 == 4 && bVar1) {
        local_60 = *param_3;
        local_64 = 3;
        local_70[0] = &DAT_8200ef08;
        local_58 = 0;
        local_5c = 0;
        func_0x822a59a8(param_5,local_70,0);
        func_0x822a5490(local_70);
        return;
      }
      if (param_2 == 5 && bVar1) {
        local_40 = *param_3;
        local_38 = 0;
        local_50[0] = &DAT_8200ef08;
        local_44 = 4;
        local_3c = 2;
        func_0x822a59a8(param_5,local_50,param_3 + 1);
        func_0x822a5490(local_50);
        return;
      }
      if (bVar1) {
        local_20 = *param_3;
        local_18 = 0;
        local_30[0] = &DAT_8200ef08;
        local_24 = 5;
        local_1c = 2;
        func_0x822a59a8(param_5,local_30,param_3 + 1);
        func_0x822a5490(local_30);
      }
      else if (0 < (int)param_4) {
        do {
          uVar2 = *param_3;
          if (((int)uVar2 < 0) || (0x17 < (int)uVar2)) {
            if (uVar2 == 0xff) {
              iVar3 = 0;
              lVar5 = 0x18;
              do {
                *(undefined1 *)(param_5 + 0x8a0 + iVar3) = 1;
                iVar3 = iVar3 + 1;
                lVar5 = lVar5 + -1;
              } while (lVar5 != 0);
            }
          }
          else {
            *(undefined1 *)(uVar2 + param_5 + 0x8a0) = 1;
          }
          param_4 = param_4 + -1;
          param_3 = param_3 + 1;
        } while (param_4 != 0);
        return;
      }
    }
  }
  return;
}

