// rea decompile_all
// name: FUN_82ba7fa0
// address: 0x82ba7fa0
// body: available
// range: 0x82ba7fa0-0x82ba846f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cb09a7b6ca18cab77f522e465fb84b8fff331e64d64777d91c399f0ab4b2901d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82ba8458 to 0x82efc95c FUN_82efc95c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ba846c to 0x82efc95c FUN_82efc95c (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_player_transform_probe/seeds.tsv (sha256 e1e569c5f61999cd45e2776c351f24417eb5fa2e00834272af8ecd92f1817e27: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ba7fa0(void)

{
  short sVar1;
  short sVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  uint uVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  int local_a0 [2];
  undefined1 local_98 [4];
  undefined4 local_94;
  undefined1 auStack_90 [144];
  
  FUN_82efc90c();
  piVar3 = (int *)FUN_82efd1b8();
  iVar4 = func_0x82ba5340();
  dVar8 = 1.0;
  dVar9 = 0.0;
  if (iVar4 != 0) {
    func_0x82b9cb50(&stack0x00000000 + -0x94,piVar3,iVar4 + 0x330,&stack0x00000000 + -0x98,0);
    if (*(uint *)(iVar4 + 0xb64) < 3) {
      uVar7 = 0;
      dVar11 = dVar9;
      iVar6 = func_0x82b9c7e8(piVar3,iVar4 + 0x330);
      if (iVar6 != 0) {
        if (*(int *)(iVar6 + 8) == 1) {
          if (*(byte *)(iVar6 + 0x8b) != 0) {
            dVar11 = (double)((float)*(byte *)(iVar6 + 0x8b) * 0.01);
          }
          uVar7 = *(uint *)(iVar6 + 0x90) & 0x1f;
        }
        else if ((*(int *)(iVar6 + 8) == 2) && (*(byte *)(iVar6 + 0x5f) != 0)) {
          dVar11 = (double)((float)*(byte *)(iVar6 + 0x5f) * 0.01);
        }
      }
      dVar10 = dVar8;
      if (dVar9 < dVar11) {
        if (piVar3[0xe74] == 1) {
          func_0x82ee5d48(9);
          uVar7 = 0;
          piVar5 = (int *)(&stack0x00000000 + -0xa0);
        }
        else {
          piVar5 = piVar3 + 0x36c;
        }
        dVar10 = (double)func_0x82ede038(piVar5,piVar3,uVar7);
        dVar10 = (double)(float)(dVar10 * dVar11);
      }
      if (iVar4 == piVar3[0x1bb9]) {
        iVar4 = (**(code **)(**(int **)(iVar4 + 0x278) + 0x18))(*(int **)(iVar4 + 0x278),local_94,0)
        ;
        if (iVar4 < 2) {
          piVar3[0x1a3a] = (int)(float)dVar10;
        }
        else {
          iVar4 = (**(code **)(*piVar3 + 0xbc))(piVar3);
          if ((iVar4 < 0) || (9 < iVar4)) {
            piVar3[0x1a3a] = (int)(float)dVar8;
            fRam000068e8 = (float)dVar8;
          }
          else {
            iVar4 = *(int *)((iVar4 + 0x5f) * 4 + DAT_83574a08);
            piVar3[0x1a3a] = (int)(float)dVar8;
            *(float *)(iVar4 + 0x68e8) = (float)dVar8;
          }
        }
      }
      else if (iVar4 == piVar3[0x1bc5]) {
        piVar3[0x1ab3] = (int)(float)dVar10;
      }
    }
    else {
      piVar3[0x1a3a] = (int)(float)dVar8;
      piVar3[0x1ab3] = (int)(float)dVar8;
    }
  }
  dVar11 = dVar9;
  if (dVar9 < (double)(float)piVar3[0x3c4]) {
    dVar11 = (double)(float)((double)(float)piVar3[0x3c8] / (double)(float)piVar3[0x3c4]);
  }
  dVar12 = 0.20000000298023224;
  dVar10 = 0.800000011920929;
  if ((((piVar3[0x3f2] != 0) ||
       (((piVar3[0xb23] == 0 && (piVar3[0xb24] == 0)) && (0.20000000298023224 <= dVar11)))) ||
      (((((iVar4 = func_0x822c1278(piVar3,(ulonglong)(uint)piVar3[0x1bb9] + 0x330),
          piVar3[0xb23] != 0 && (piVar3[0x3f2] == 0)) || (piVar3[0xb24] != 0)) && (iVar4 != 0)) &&
       (((sVar1 = *(short *)(iVar4 + 2), sVar1 == 1 &&
         (((sVar2 = *(short *)(iVar4 + 4), sVar2 == 1 || (sVar2 == 6)) ||
          ((sVar2 == 0xb || ((sVar2 == 0x10 || (sVar2 == 0x16)))))))) ||
        ((sVar1 == 2 ||
         ((((sVar1 == 6 || (sVar1 == 7)) || (sVar1 == 8)) || ((sVar1 == 9 || (sVar1 == 0xe))))))))))
      )) || (((piVar3[0x1b0e] != 0 || (*(int *)(piVar3[0x1bb9] + 0xbc8) != 0)) ||
             ((iVar6 = func_0x82b6dfa8(iVar4), iVar6 == 0 &&
              (((iVar4 == 0 ||
                ((((sVar1 = *(short *)(iVar4 + 4), sVar1 != 0x17 && (sVar1 != 0x22)) &&
                  (((sVar2 = *(short *)(iVar4 + 10), sVar2 != 0x25f &&
                    (((sVar2 != 0x26b && (sVar1 != 0xd)) && (sVar2 != 0x1fb)))) &&
                   ((sVar1 != 4 && (sVar1 != 0x195)))))) &&
                 (((sVar1 != 3 || (*(short *)(iVar4 + 6) == 0x12)) &&
                  (*(short *)(iVar4 + 8) != 0x1fe)))))) &&
               (((iVar6 = func_0x82b95fa0(iVar4), iVar6 == 0 &&
                 (iVar6 = func_0x82b95fa0(iVar4), iVar6 == 0)) &&
                (iVar4 = func_0x82b95f50(iVar4), iVar4 == 0)))))))))) {
    piVar3[0x1a38] = (int)(float)dVar8;
  }
  else {
    piVar3[0x1a38] = (int)(float)dVar10;
  }
  if (((piVar3[0x3f2] == 0) &&
      (iVar4 = func_0x822c1278(piVar3,(ulonglong)(uint)piVar3[0x1bb9] + 0x330), iVar4 != 0)) &&
     (((sVar1 = *(short *)(iVar4 + 2), sVar1 == 6 ||
       (((sVar1 == 7 || (sVar1 == 8)) || (sVar1 == 9)))) || (sVar1 == 0xe)))) {
    FUN_82efcac0(&stack0x00000000 + -0x90,(ulonglong)(uint)piVar3[0x1bc5] + 0x330,0x50);
    func_0x822c1278(piVar3,&stack0x00000000 + -0x90);
    iVar4 = func_0x82b6dfa8();
    if (iVar4 != 0) {
      if (dVar9 < (double)(float)piVar3[0x3c4]) {
        dVar9 = (double)(float)((double)(float)piVar3[0x3c8] / (double)(float)piVar3[0x3c4]);
      }
      if (((piVar3[0xb23] != 0) && (piVar3[0x3f2] == 0)) ||
         ((piVar3[0xb24] != 0 || (dVar9 < dVar12)))) {
        piVar3[0x1ab1] = (int)(float)dVar10;
        FUN_82efd204();
        FUN_82efc95c();
        return;
      }
    }
  }
  piVar3[0x1ab1] = (int)(float)dVar8;
  FUN_82efd204();
  FUN_82efc95c();
  return;
}

