// rea decompile_all
// name: FUN_82240908
// address: 0x82240908
// body: available
// range: 0x82240908-0x82240da3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cb09a7b6ca18cab77f522e465fb84b8fff331e64d64777d91c399f0ab4b2901d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_player_transform_probe/seeds.tsv (sha256 e1e569c5f61999cd45e2776c351f24417eb5fa2e00834272af8ecd92f1817e27: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined8
FUN_82240908(undefined8 param_1,undefined8 param_2,undefined8 param_3,int param_4,int param_5)

{
  uint uVar1;
  undefined4 *puVar2;
  uint uVar3;
  int *piVar5;
  undefined8 uVar4;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  ulonglong uVar10;
  longlong lVar11;
  int iVar13;
  longlong lVar12;
  double extraout_f1;
  double dVar14;
  undefined8 uStack_60;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined1 auStack_50 [4];
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  
  piVar5 = (int *)FUN_82efc900();
  if ((piVar5[8] == 0) || (*(int *)(piVar5[8] + 0xbc) != 0)) {
    piVar5[0xc] = (int)(float)extraout_f1;
    piVar5[0x11] = (int)param_2;
    piVar5[0x1f] = piVar5[0x1f] | 1;
    piVar5[9] = param_4;
    func_0x82235e70(piVar5 + 9);
    piVar5[0x13] = param_5;
    func_0x8223f468(&uStack_60,piVar5,param_2);
    iVar13 = 0;
    uVar6 = (uint)uStack_60._2_2_;
    if ((piVar5[0x1e] == 1) && (uVar6 == 1)) {
      *(int *)piVar5[0x10] = uStack_60._4_4_;
    }
    else {
      iVar7 = 0;
      if (piVar5[8] == 0) {
        *(undefined4 *)piVar5[0x10] = 0;
        if (uStack_60._2_2_ != 0) {
          iVar8 = uStack_60._4_4_;
          do {
            if (*(int *)(iVar8 + 4) == piVar5[0x25]) {
              *(int *)piVar5[0x10] = iVar8;
              break;
            }
            iVar7 = iVar7 + 1;
            iVar8 = (uint)*(ushort *)(iVar8 + 2) + iVar8;
          } while (iVar7 < (int)uVar6);
        }
      }
      else {
        if (0 < piVar5[0x1e]) {
          iVar8 = 0;
          do {
            iVar7 = iVar7 + 1;
            *(undefined4 *)(iVar8 + piVar5[0x10]) = 0;
            iVar8 = iVar8 + 4;
          } while (iVar7 < piVar5[0x1e]);
        }
        iVar7 = uStack_60._4_4_;
        if (piVar5[0x24] == 1) {
          uVar6 = uVar6 - 1;
          *(int *)piVar5[0x10] = uStack_60._4_4_;
          iVar7 = (uint)*(ushort *)(uStack_60._4_4_ + 2) + uStack_60._4_4_;
        }
        while (0 < (int)uVar6) {
          uVar6 = uVar6 - 1;
          uVar1 = ((uint *)piVar5[0xf])[1];
          if (uVar1 != 0) {
            lVar11 = 0;
            lVar12 = (ulonglong)*(uint *)piVar5[0xf] - 1;
            if (-1 < lVar12) {
              do {
                iVar8 = (int)lVar12 + (int)lVar11 >> 1;
                uVar3 = *(uint *)(iVar8 * 8 + uVar1);
                if (uVar3 == *(uint *)(iVar7 + 4)) {
                  iVar8 = *(int *)(iVar8 * 8 + uVar1 + 4);
                  if ((iVar8 != -1) && (*(char *)(piVar5[0x15] + iVar8) == '\0')) {
                    *(int *)(iVar8 * 4 + piVar5[0x10]) = iVar7;
                  }
                  break;
                }
                if (uVar3 < *(uint *)(iVar7 + 4)) {
                  lVar11 = (longlong)iVar8 + 1;
                }
                else {
                  lVar12 = (longlong)iVar8 + -1;
                }
              } while ((int)lVar11 <= (int)lVar12);
            }
          }
          iVar7 = (uint)*(ushort *)(iVar7 + 2) + iVar7;
        }
      }
    }
    if ((piVar5[0x14] != 0) && (piVar5[0x11] != 0)) {
      FUN_82efca20(piVar5[0x16],0xff,
                   ((ulonglong)(uint)piVar5[0x1e] + ((ulonglong)(uint)piVar5[0x1e] & 0x7fffffff) * 2
                   & 0x3fffffff) << 2);
    }
    (**(code **)(*piVar5 + 4))(piVar5);
    iVar7 = piVar5[8];
    if (iVar7 == 0) {
      iVar13 = piVar5[0x14];
      *(undefined4 *)(iVar13 + 0x10) = 0;
      *(undefined4 *)(iVar13 + 0x14) = 0;
      *(undefined4 *)(iVar13 + 0x1c) = 0x3f800000;
      *(undefined4 *)(iVar13 + 0x18) = 0;
      puVar2 = (undefined4 *)piVar5[0x14];
      puVar2[1] = 0;
      puVar2[3] = 0x3f800000;
      puVar2[2] = 0;
      *puVar2 = 0;
      iVar13 = piVar5[0x14];
      *(undefined4 *)(iVar13 + 0x20) = 0x3f800000;
      *(undefined4 *)(iVar13 + 0x24) = 0x3f800000;
      *(undefined4 *)(iVar13 + 0x28) = 0x3f800000;
      *(undefined4 *)(iVar13 + 0x2c) = 0x3f800000;
    }
    else {
      if (*(int *)(iVar7 + 0xbc) < 1) {
        iVar7 = 0;
      }
      else {
        iVar7 = *(int *)(iVar7 + 0xb8);
      }
      uVar10 = 0;
      dVar14 = 1.0;
      if (0 < piVar5[0x1c]) {
        iVar8 = 0;
        do {
          if (*(int *)(iVar8 + piVar5[0x10]) == 0) {
            iVar9 = iVar13 + iVar7 + 0x10;
            uStack_4c = *(undefined4 *)(iVar9 + 0x14);
            uStack_48 = *(undefined4 *)(iVar9 + 0x18);
            uStack_44 = *(undefined4 *)(iVar9 + 0x1c);
            uStack_58 = *(undefined4 *)(iVar9 + 8);
            uStack_54 = *(undefined4 *)(iVar9 + 0xc);
            func_0x827a47e8(iVar13 + piVar5[0x14],auStack_50);
            iVar9 = piVar5[0x14];
            *(undefined8 *)(iVar13 + iVar9 + 0x10) = uStack_60;
            *(ulonglong *)(iVar13 + iVar9 + 0x18) = CONCAT44(uStack_58,uStack_54);
            *(float *)(iVar13 + piVar5[0x14] + 0x20) = (float)dVar14;
            *(float *)(iVar13 + piVar5[0x14] + 0x24) = (float)dVar14;
            *(float *)(iVar13 + piVar5[0x14] + 0x28) = (float)dVar14;
          }
          uVar10 = uVar10 + 1;
          iVar8 = iVar8 + 4;
          iVar13 = iVar13 + 0x50;
        } while ((int)uVar10 < piVar5[0x1c]);
      }
      if ((int)uVar10 < piVar5[0x1e]) {
        lVar11 = (uVar10 & 0x3fffffff) << 2;
        lVar12 = (uVar10 + (uVar10 & 0x3fffffff) * 4 & 0xfffffff) << 4;
        do {
          if (*(int *)((int)lVar11 + piVar5[0x10]) == 0) {
            uStack_4c = *(undefined4 *)(iVar7 + 0x24);
            uStack_48 = *(undefined4 *)(iVar7 + 0x28);
            uStack_44 = *(undefined4 *)(iVar7 + 0x2c);
            uStack_54 = *(undefined4 *)(iVar7 + 0x1c);
            uStack_58 = *(undefined4 *)(iVar7 + 0x18);
            func_0x827a47e8(lVar12 + (ulonglong)(uint)piVar5[0x14],auStack_50);
            iVar13 = piVar5[0x14];
            iVar8 = (int)lVar12;
            *(undefined8 *)(iVar8 + iVar13 + 0x10) = uStack_60;
            *(ulonglong *)(iVar8 + iVar13 + 0x18) = CONCAT44(uStack_58,uStack_54);
            *(float *)(iVar8 + piVar5[0x14] + 0x20) = (float)dVar14;
            *(float *)(iVar8 + piVar5[0x14] + 0x24) = (float)dVar14;
            *(float *)(iVar8 + piVar5[0x14] + 0x28) = (float)dVar14;
          }
          uVar10 = uVar10 + 1;
          lVar11 = lVar11 + 4;
          lVar12 = lVar12 + 0x50;
        } while ((int)uVar10 < piVar5[0x1e]);
        return 1;
      }
    }
    uVar4 = 1;
  }
  else {
    uVar4 = 0;
  }
  return uVar4;
}

