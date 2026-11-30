// rea decompile_all
// name: FUN_82c26120
// address: 0x82c26120
// body: available
// range: 0x82c26120-0x82c26513 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecaaa4e8694ea57a98206ed048a41dbccde00aaf02aadf105f92f0b2b1e4e7ef
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/announce_link_probe/seeds.tsv (sha256 ae3487d53ddb3222ecabfe65a6f3580085ae03a7d981c3a1663399067f810ab2: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c26120(undefined8 param_1,undefined8 param_2)

{
  byte bVar1;
  short sVar2;
  int *piVar3;
  code *pcVar4;
  int *piVar5;
  int *piVar6;
  int *piVar7;
  int iVar8;
  int iVar9;
  double dVar10;
  double dVar11;
  
  piVar7 = (int *)FUN_82efc904();
  if (piVar7[0x34] == 0) {
    return;
  }
  bVar1 = *(byte *)param_2;
  piVar3 = *(int **)(piVar7[8] + 0x130);
  if (bVar1 < 0xe8) {
    if (bVar1 == 0xe7) {
      piVar7[0x165] = 1;
      return;
    }
    if (bVar1 == 0x10) {
      (**(code **)(*piVar7 + 0x78))(piVar7,param_2);
      if (piVar3[0xc9e] != 1) {
        return;
      }
      piVar3[0xc9e] = 0;
      return;
    }
    if (bVar1 == 0x21) {
      if (piVar3 == (int *)0x0) {
        return;
      }
      if (piVar3[0xbb6] != 0) {
        return;
      }
      func_0x82c259b0(piVar7);
      piVar3[0xc8d] = 0;
      piVar3[0xc8e] = 0;
      piVar7[0x30b] = 0;
      *(undefined1 *)((int)piVar3 + 0x387a) = 0;
      piVar3[0xc98] = 1;
      if (piVar3[0xc14] == 0) {
        return;
      }
      piVar3[0xc14] = 0;
      func_0x82b7ee38(DAT_83574a08,piVar3[0x199],1);
      return;
    }
    if (bVar1 != 0x5c) {
      return;
    }
    pcVar4 = *(code **)(*piVar7 + 0x80);
  }
  else {
    if (bVar1 != 0xf3) {
      if (bVar1 != 0xf4) {
        return;
      }
      piVar5 = (int *)piVar3[0x1bb9];
      if (piVar5 != (int *)0x0) {
        dVar10 = (double)(**(code **)(*piVar5 + 0x34))(piVar5,0xdf);
        dVar11 = -1.0;
        if (dVar10 == -1.0) {
          if ((((piVar3[0x1b0e] != 0) && (iVar8 = (**(code **)(*piVar3 + 0xbc))(piVar3), -1 < iVar8)
               ) && (iVar8 < 10)) &&
             ((iVar8 = *(int *)((iVar8 + 0x5f) * 4 + DAT_83574a08), iVar8 != 0 &&
              (piVar6 = *(int **)(iVar8 + 0x6ee4), piVar6 != (int *)0x0)))) {
            dVar10 = (double)(**(code **)(*piVar6 + 0x34))(piVar6,0xdf);
          }
          if (dVar10 == dVar11) goto LAB_82c26310;
        }
        if (dVar10 <= (double)(float)piVar5[0xc]) {
          return;
        }
      }
LAB_82c26310:
      if (piVar7[0x2f1] == 0) {
        if ((piVar3[0xc90] == 0) ||
           (((piVar3[0xc95] == 0 && (piVar3[0x1b24] == 0)) && (piVar7[0xd9] == 0)))) {
          if (((((((piVar3[0x1b24] == 0) && (piVar7[0xd9] == 0)) &&
                 (iVar8 = (**(code **)(*piVar3 + 0xbc))(piVar3), -1 < iVar8)) &&
                ((iVar8 < 10 && (iVar8 = *(int *)((iVar8 + 0x5f) * 4 + DAT_83574a08), iVar8 != 0))))
               && (iVar9 = func_0x822c2840(iVar8), iVar9 != 0)) &&
              (((*(int *)(iVar8 + 0x3d04) == 0 || (sVar2 = *(short *)(iVar9 + 2), sVar2 == 8)) ||
               ((sVar2 == 9 || (sVar2 == 5)))))) &&
             (iVar8 = (**(code **)(*piVar7 + 0x88))(piVar7,param_2,piVar3), iVar8 != 0)) {
            piVar3[0xc9e] = 2;
          }
          else {
            (**(code **)(*piVar7 + 0x7c))(piVar7,param_2);
          }
          piVar3[0xe37] = 0;
          piVar3[0xe3c] = 0;
          piVar3[0xe3f] = 0;
          piVar3[0xe3d] = 0x3f800000;
          piVar3[0xe3e] = 0x3f800000;
        }
        else {
          iVar8 = (**(code **)(*piVar7 + 0x8c))(piVar7,param_2,piVar3);
          if (iVar8 == 0) {
            (**(code **)(*piVar7 + 0x7c))(piVar7,param_2);
            piVar7[0x2f1] = 1;
            return;
          }
        }
        piVar7[0x2f1] = 1;
        return;
      }
      (**(code **)(*piVar7 + 0x7c))(piVar7,param_2);
      if (piVar3[0xc9e] != 2) {
        return;
      }
      piVar3[0xc9e] = 0;
      return;
    }
    pcVar4 = *(code **)(*piVar7 + 0x84);
  }
  (*pcVar4)(piVar7,param_2);
  return;
}

