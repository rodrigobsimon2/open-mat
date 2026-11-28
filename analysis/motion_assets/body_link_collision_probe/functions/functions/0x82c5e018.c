// rea decompile_all
// name: FUN_82c5e018
// address: 0x82c5e018
// body: available
// range: 0x82c5e018-0x82c5e403 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c5e018(undefined8 param_1,longlong param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int *piVar6;
  int iVar7;
  longlong lVar4;
  longlong lVar5;
  double dVar8;
  undefined1 auStack_c8 [28];
  int local_ac;
  undefined4 local_a4;
  undefined4 local_9c;
  int local_90;
  int iStack_8c;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined1 auStack_58 [88];
  
  piVar6 = (int *)FUN_82efc904();
  iVar7 = piVar6[0x1b18];
  if ((((iVar7 != -1) && (-1 < iVar7)) && (iVar7 < 10)) &&
     (piVar1 = *(int **)((iVar7 + 0x5f) * 4 + DAT_83574a08), piVar1 != (int *)0x0)) {
    iVar3 = (int)((param_2 + 0x1bbbU & 0x3fffffff) << 2);
    iVar7 = *(int *)(iVar3 + (int)piVar1);
    if (*(int *)(iVar7 + 0x27c) == -1) {
      if ((*(uint *)(iVar7 + 0x7c) & 2) != 0) {
        (**(code **)(**(int **)(iVar3 + (int)piVar6) + 0x1c))((double)*(float *)(iVar7 + 0x30));
      }
    }
    else {
      FUN_82efcac0(&local_90,iVar7 + 0x380,0x50);
      iVar7 = func_0x82b9d0a8(piVar6,&local_90,0,0);
      if (iVar7 != 0) {
        iVar7 = *(int *)(iVar3 + (int)piVar6);
        lVar4 = (**(code **)(*piVar1 + 0x17c))(piVar1);
        lVar5 = (**(code **)(*piVar6 + 0x17c))(piVar6);
        *(uint *)(iVar7 + 0x56c) = (uint)(lVar4 != lVar5);
        iVar7 = *(int *)(iVar3 + (int)piVar1);
        if (*(int *)(iVar7 + 0x28c) == 0) {
          iVar2 = *(int *)(iVar7 + 0x2ac);
          if (iVar2 == 0) {
            local_ac = piVar6[0x1b19];
            dVar8 = (double)*(float *)(iVar7 + 0x284);
            local_9c = 0;
            FUN_82efcac0(auStack_c8,auStack_58,0x18);
            func_0x82c26ac8(dVar8,*(undefined4 *)(iVar3 + (int)piVar6),CONCAT44(local_90,iStack_8c),
                            local_88,local_80,local_78,local_70,local_68,local_60);
          }
          else if (iVar2 == 6) {
            local_ac = piVar6[0x1b19];
            dVar8 = (double)*(float *)(iVar7 + 0x284);
            local_9c = 0;
            FUN_82efcac0(auStack_c8,auStack_58,0x18);
            func_0x82c27250(dVar8,*(undefined4 *)(iVar3 + (int)piVar6),CONCAT44(local_90,iStack_8c),
                            local_88,local_80,local_78,local_70,local_68,local_60);
          }
          else {
            local_a4 = *(undefined4 *)(iVar7 + 0x288);
            local_ac = piVar6[0x1b19];
            if (iVar2 == 2) {
              local_9c = 0;
              FUN_82efcac0(auStack_c8,auStack_58,0x18);
              func_0x82c26d20(*(undefined4 *)(iVar3 + (int)piVar6),CONCAT44(local_90,iStack_8c),
                              local_88,local_80,local_78,local_70,local_68,local_60);
            }
            else if (iVar2 == 3) {
              local_9c = 0;
              FUN_82efcac0(auStack_c8,auStack_58,0x18);
              func_0x82c26e60(*(undefined4 *)(iVar3 + (int)piVar6),CONCAT44(local_90,iStack_8c),
                              local_88,local_80,local_78,local_70,local_68,local_60);
            }
            else if (iVar2 == 4) {
              local_9c = 0;
              FUN_82efcac0(auStack_c8,auStack_58,0x18);
              func_0x82c26fb8(*(undefined4 *)(iVar3 + (int)piVar6),CONCAT44(local_90,iStack_8c),
                              local_88,local_80,local_78,local_70,local_68,local_60);
            }
            else if (iVar2 == 5) {
              local_9c = 0;
              FUN_82efcac0(auStack_c8,auStack_58,0x18);
              func_0x82c27110(*(undefined4 *)(iVar3 + (int)piVar6),CONCAT44(local_90,iStack_8c),
                              local_88,local_80,local_78,local_70,local_68,local_60);
            }
            else {
              local_9c = 0;
              FUN_82efcac0(auStack_c8,auStack_58,0x18);
              func_0x82c26bf0(*(undefined4 *)(iVar3 + (int)piVar6),CONCAT44(local_90,iStack_8c),
                              local_88,local_80,local_78,local_70,local_68,local_60);
            }
          }
        }
        else {
          local_ac = piVar6[0x1b19];
          local_9c = 0;
          FUN_82efcac0(auStack_c8,auStack_58,0x18);
          func_0x82c26ac8(0,*(undefined4 *)(iVar3 + (int)piVar6),CONCAT44(local_90,iStack_8c),
                          local_88,local_80,local_78,local_70,local_68,local_60);
          *(undefined4 *)(*(int *)(iVar3 + (int)piVar6) + 0x290) =
               *(undefined4 *)(iVar3 + (int)piVar1);
        }
        iVar7 = *(int *)(iVar3 + (int)piVar1);
        if ((((*(int *)(iVar7 + 0x334) != 2) || (*(int *)(iVar7 + 0x330) != 0)) &&
            ((iStack_8c != 2 || (local_90 != 0)))) && (0 < *(int *)(iVar7 + 0x2b0))) {
          iVar2 = *(int *)(iVar3 + (int)piVar6);
          *(undefined4 *)(iVar2 + 0x1c8) = *(undefined4 *)(iVar7 + 0x1c8);
          *(undefined4 *)(iVar2 + 0x218) = *(undefined4 *)(iVar7 + 0x218);
          *(undefined4 *)(*(int *)(iVar3 + (int)piVar6) + 0x2b0) =
               *(undefined4 *)(*(int *)(iVar3 + (int)piVar1) + 0x2b0);
        }
      }
    }
  }
  return;
}

