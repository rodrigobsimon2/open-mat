// rea decompile_all
// name: FUN_822448b8
// address: 0x822448b8
// body: available
// range: 0x822448b8-0x82244c77 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2d308e1c7b56ac4cd27de0408ed53b2f7c84a133ae45e7aa769dbfd9dfac6433
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82244970 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x822449d0 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82244a4c to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82244a78 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82244b04 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82244b6c to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82244be4 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82244c10 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82244c74 to 0x82efc954 FUN_82efc954 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/yanm_flag2000_probe/seeds.tsv (sha256 0f90c465ee22712ed1375465c4efe5d4bab174a8d256d89a089395583f1abce3: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822448b8(undefined8 param_1,undefined8 param_2,short *param_3,undefined8 param_4,
                 ulonglong param_5)

{
  double dVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  undefined8 *puVar6;
  longlong lVar7;
  undefined8 uVar8;
  ulonglong uVar9;
  longlong lVar10;
  short sVar11;
  longlong lVar12;
  undefined8 *puVar13;
  longlong lVar14;
  ulonglong uVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  short sStack_4a;
  
  iVar5 = FUN_82efc904();
  uVar15 = 0;
  puVar3 = (uint *)param_4;
  uVar2 = puVar3[1];
  lVar12 = 0;
  dVar18 = (double)(longlong)param_3[1];
  uVar9 = (ulonglong)*param_3;
  if ((ulonglong)*(uint *)(iVar5 + 0x5c) == 0) {
    lVar12 = (ulonglong)*(uint *)(iVar5 + 100) + (param_5 & 0x7ffffff) * 0x20;
  }
  else {
    uVar15 = (param_5 & 0x3ffffff) * 0x40 + (ulonglong)*(uint *)(iVar5 + 0x5c);
  }
  dVar16 = (double)*(float *)(iVar5 + 0x30);
  lVar7 = (uVar9 & 0x3fffffff) * 4;
  puVar6 = (undefined8 *)param_2;
  iVar4 = (int)uVar15;
  puVar13 = (undefined8 *)lVar12;
  if (dVar16 < dVar18) {
    if (*param_3 != 0) {
      lVar14 = uVar9 - 1;
      lVar7 = lVar7 + (ulonglong)*puVar3;
      if (-1 < lVar14) {
        do {
          lVar10 = lVar7 + -4;
          dVar17 = (double)*(byte *)((int)lVar7 + 3);
          dVar1 = dVar18 - dVar17;
          dVar18 = (double)(float)dVar1;
          if (dVar18 <= dVar16) {
            dVar18 = (double)(float)((double)(float)(dVar16 - dVar18) / dVar17);
            if ((int)*param_3 != (int)lVar14) {
              *param_3 = (short)lVar14;
              sStack_4a = (short)(int)dVar1;
              param_3[1] = sStack_4a;
              if ((uVar15 & 0xffffffff) == 0) {
                FUN_82244258(iVar5,param_4,(short)lVar14,lVar12);
                goto LAB_82244bf0;
              }
              FUN_82243608();
            }
            if ((uVar15 & 0xffffffff) != 0) {
              func_0x827a44d0(dVar18,param_2,uVar15,uVar15 + 0x20,uVar15 + 0x30,uVar15 + 0x10);
              FUN_82efc954();
              return;
            }
LAB_82244bf0:
            func_0x827a4488(dVar18,param_2,lVar12,lVar12 + 0x10);
            FUN_82efc954();
            return;
          }
          if ((int)lVar14 == 0) {
            if (*param_3 == 0) goto LAB_8224494c;
            *param_3 = 0;
            sStack_4a = (short)(int)dVar1;
            param_3[1] = sStack_4a;
            if ((uVar15 & 0xffffffff) != 0) {
              func_0x8223edc8(uVar15 + 0x20,lVar10);
              goto LAB_8224494c;
            }
            func_0x8223edc8(lVar12,lVar10);
            goto LAB_82244c58;
          }
          lVar14 = lVar14 + -1;
          lVar7 = lVar10;
          if (lVar14 < 0) {
            FUN_82efc954();
            return;
          }
        } while( true );
      }
      goto LAB_82244c68;
    }
  }
  else {
    lVar14 = uVar9 + 1;
    lVar7 = lVar7 + (ulonglong)*puVar3;
    if ((uint)lVar14 != uVar2) {
      if ((int)(uint)lVar14 < (int)uVar2) {
        lVar10 = uVar9 + 2;
        do {
          lVar7 = lVar7 + 4;
          dVar17 = (double)*(byte *)((int)lVar7 + 3);
          dVar1 = dVar17 + dVar18;
          dVar19 = (double)(float)dVar1;
          if (dVar16 <= dVar19) {
            dVar16 = (double)(float)((double)(float)(dVar16 - dVar18) / dVar17);
            if ((int)*param_3 != (int)(lVar14 + -1)) {
              sVar11 = (short)(lVar14 + -1);
              *param_3 = sVar11;
              sStack_4a = (short)(int)dVar18;
              param_3[1] = sStack_4a;
              if ((uVar15 & 0xffffffff) == 0) {
                FUN_82244258(iVar5,param_4,sVar11,lVar12);
                goto LAB_82244a58;
              }
              FUN_82243608();
            }
            if ((uVar15 & 0xffffffff) != 0) {
              func_0x827a44d0(dVar16,param_2,uVar15,uVar15 + 0x20,uVar15 + 0x30,uVar15 + 0x10);
              FUN_82efc954();
              return;
            }
LAB_82244a58:
            func_0x827a4488(dVar16,param_2,lVar12,lVar12 + 0x10);
            FUN_82efc954();
            return;
          }
          if ((uint)lVar10 == uVar2) {
            if ((int)*param_3 == (int)lVar14) {
LAB_82244ab4:
              if ((uVar15 & 0xffffffff) != 0) {
                *puVar6 = *(undefined8 *)(iVar4 + 0x20);
                uVar8 = *(undefined8 *)(iVar4 + 0x28);
                goto LAB_82244ae0;
              }
            }
            else {
              sStack_4a = (short)(int)dVar1;
              *param_3 = (short)lVar14;
              param_3[1] = sStack_4a;
              if ((uVar15 & 0xffffffff) != 0) {
                func_0x8223edc8(uVar15 + 0x20,lVar7);
                goto LAB_82244ab4;
              }
              func_0x8223edc8(lVar12,lVar7);
            }
            *puVar6 = *puVar13;
            uVar8 = puVar13[1];
LAB_82244ae0:
            puVar6[1] = uVar8;
            *param_3 = (short)lVar14;
            sStack_4a = (short)(int)dVar19;
            param_3[1] = sStack_4a;
            FUN_82efc954();
            return;
          }
          lVar14 = lVar14 + 1;
          lVar10 = lVar10 + 1;
          dVar18 = dVar19;
          if ((int)uVar2 <= (int)lVar14) {
            FUN_82efc954();
            return;
          }
        } while( true );
      }
      goto LAB_82244c68;
    }
  }
LAB_8224494c:
  if ((uVar15 & 0xffffffff) != 0) {
    *puVar6 = *(undefined8 *)(iVar4 + 0x20);
    puVar6[1] = *(undefined8 *)(iVar4 + 0x28);
    FUN_82efc954();
    return;
  }
LAB_82244c58:
  *puVar6 = *puVar13;
  puVar6[1] = puVar13[1];
LAB_82244c68:
  FUN_82efc954();
  return;
}

