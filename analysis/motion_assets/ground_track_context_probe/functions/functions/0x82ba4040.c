// rea decompile_all
// name: FUN_82ba4040
// address: 0x82ba4040
// body: available
// range: 0x82ba4040-0x82ba4683 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 55b13a24a84821d22f5db527c11e05cd6f3d625450028d76530897ce56515bba
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82ba40f8 to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82ba4680 to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_track_context_probe/seeds.tsv (sha256 27ed2b4bac2d51cdeb7d3f7e745eb789b4cea4fba82b09f02b30b6027ec6fb7f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ba4040(undefined8 param_1,ulonglong param_2,undefined8 param_3)

{
  bool bVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  uint uVar6;
  int *piVar7;
  int iVar8;
  char cVar13;
  int iVar9;
  int iVar10;
  undefined2 uVar12;
  uint uVar11;
  ulonglong uVar14;
  int *piVar15;
  int *piVar16;
  uint local_120 [4];
  undefined1 auStack_110 [8];
  int local_108;
  undefined1 auStack_c0 [8];
  int local_b8;
  
  piVar7 = (int *)FUN_82efc8e8();
  uVar14 = (ulonglong)(uint)piVar7[0x1b18];
  if (((DAT_83574a08 == 0) || (iVar8 = (**(code **)(*piVar7 + 0xbc))(), iVar8 < 0)) || (9 < iVar8))
  {
    piVar15 = (int *)0x0;
  }
  else {
    piVar15 = *(int **)((iVar8 + 0x5f) * 4 + DAT_83574a08);
  }
  piVar16 = piVar7;
  if (piVar7[0x1b18] != -1) {
    piVar16 = piVar15;
  }
  FUN_82efcac0(auStack_110,(ulonglong)(uint)piVar7[0x1bb9] + 0x330,0x50);
  iVar8 = func_0x822c1278(piVar7,auStack_110);
  if (iVar8 == 0) {
    FUN_82efc938(0xffffffffffffffff);
    return;
  }
  FUN_82efcac0(auStack_c0,(ulonglong)(uint)piVar7[0x1bc5] + 0x330,0x50);
  iVar9 = 0;
  cVar13 = func_0x82904660(piVar7 + 0x1675);
  if (cVar13 != '\0') {
    iVar9 = func_0x822c1278(piVar7,auStack_c0);
  }
  local_120[0] = 0xffffffff;
  sVar2 = *(short *)(iVar8 + 6);
  uVar6 = (uint)(uVar14 + 1 != uVar14 + (uVar14 == 0xffffffffffffffff));
  if (((sVar2 == 0x452) || (sVar2 == 0x44f)) || (sVar2 == 0x44e)) goto LAB_82ba4194;
  if (sVar2 == 0x451) {
    sVar2 = *(short *)(iVar8 + 2);
LAB_82ba4184:
    local_120[0] = uVar6 + 0xd2;
    if ((sVar2 != 8) && (sVar2 != 9)) goto LAB_82ba419c;
    goto LAB_82ba4194;
  }
  sVar3 = *(short *)(iVar8 + 10);
  if (((sVar3 == 0x25f) || (sVar3 == 0x26b)) || (sVar4 = *(short *)(iVar8 + 8), sVar4 == 0x206)) {
    local_120[0] = uVar6 + 0xd2;
    if ((*(short *)(iVar8 + 2) == 8) || (*(short *)(iVar8 + 2) == 9)) {
      local_120[0] = uVar6 + 800;
    }
    if (((local_108 != 10) && (local_108 != 0xb)) && (local_108 != 0x14)) {
      if (local_108 == 0x1e) {
        local_120[0] = 0x198;
      }
      goto LAB_82ba419c;
    }
  }
  else {
    if ((iVar9 == 0) ||
       (((*(short *)(iVar9 + 10) != 0x25f && (*(short *)(iVar9 + 10) != 0x26b)) &&
        (*(short *)(iVar9 + 8) != 0x206)))) {
      sVar5 = *(short *)(iVar8 + 4);
      if ((sVar5 == 0x44c) || (sVar2 == 0x44d)) {
        local_120[0] = uVar6 + 0xd2;
        if (iVar9 == 0) goto LAB_82ba419c;
        sVar2 = *(short *)(iVar9 + 2);
        goto LAB_82ba4184;
      }
      iVar10 = func_0x82b95f50(iVar8);
      if (iVar10 != 0) {
        local_120[0] = uVar6 + 800;
        if ((*(short *)(iVar8 + 6) == 2) || (*(short *)(iVar8 + 6) == 1)) {
          local_120[0] = 0x198;
        }
        goto LAB_82ba419c;
      }
      iVar10 = func_0x82b95f50(iVar9);
      if (iVar10 != 0) {
        local_120[0] = uVar6 + 800;
        if ((iVar9 != 0) && ((*(short *)(iVar9 + 8) == 0x1fd || (*(short *)(iVar9 + 8) == 0x1fc))))
        {
          local_120[0] = 0x198;
        }
        goto LAB_82ba419c;
      }
      if ((((sVar5 == 0xd) || (sVar3 == 0x1fb)) || (sVar5 == 4)) ||
         ((sVar5 == 0x195 || (sVar5 == 0xe)))) {
        local_120[0] = uVar6 + 800;
        if (piVar16 == (int *)0x0) goto LAB_82ba419c;
        iVar10 = func_0x82c8be58(piVar16);
        if (*(int *)(iVar10 + 0x120) != 1) {
          bVar1 = *(int *)(iVar10 + 0x120) == 2;
LAB_82ba44bc:
          if (!bVar1) goto LAB_82ba419c;
        }
LAB_82ba44c0:
        local_120[0] = 0x198;
      }
      else {
        iVar10 = func_0x82b95fa0(iVar8);
        if ((((iVar10 == 0) && (sVar4 != 0x204)) &&
            ((sVar4 != 0x201 && ((sVar4 != 0x209 && (sVar4 != 0x202)))))) &&
           ((iVar9 == 0 ||
            (((sVar3 = *(short *)(iVar9 + 8), sVar3 != 0x201 && (sVar3 != 0x209)) &&
             (sVar3 != 0x202)))))) {
          if ((sVar4 != 0x203) &&
             ((iVar9 == 0 ||
              (((*(short *)(iVar9 + 8) != 0x203 && (*(short *)(iVar9 + 10) != 0x25e)) &&
               ((*(short *)(iVar9 + 10) != 0x26e && (*(short *)(iVar9 + 8) != 0x1fa)))))))) {
            if (((sVar5 == 8) || (sVar5 == 0x1a)) || (sVar5 == 0x21)) {
              local_120[0] = 700;
            }
            goto LAB_82ba419c;
          }
        }
        else if (piVar7[0x1b0e] == 0) {
          if ((sVar5 != 3) || (sVar2 == 0x12)) {
            bVar1 = sVar4 == 0x1fe;
            goto LAB_82ba44bc;
          }
          goto LAB_82ba44c0;
        }
LAB_82ba4194:
        local_120[0] = uVar6 + 800;
      }
      goto LAB_82ba419c;
    }
    local_120[0] = uVar6 + 0xd2;
    if ((*(short *)(iVar9 + 2) == 8) || (*(short *)(iVar9 + 2) == 9)) {
      local_120[0] = uVar6 + 800;
    }
    if ((((local_b8 != 10) && (local_b8 != 0xb)) && (local_b8 != 0x14)) && (local_b8 != 0x1e))
    goto LAB_82ba419c;
  }
  local_120[0] = 0x198;
LAB_82ba419c:
  iVar10 = func_0x82c634f0(piVar7);
  if ((iVar10 != 0) || (piVar7[0xc21] != -1)) {
    local_120[0] = 300;
  }
  if ((iVar9 == 0) || ((*(short *)(iVar9 + 8) != 0x20c && (*(short *)(iVar9 + 10) != 0x26d)))) {
    uVar11 = local_120[0];
    if (local_120[0] == 0xffffffff) {
      sVar2 = *(short *)(iVar8 + 2);
      if ((sVar2 == 8) || (sVar2 == 9)) {
        iVar8 = func_0x82b96030(iVar8);
        if (iVar8 == 0) {
          uVar12 = func_0x82c5d490(piVar7);
          iVar8 = func_0x82b95c00(uVar12);
          if (iVar8 == 0) {
            if ((piVar7[0xb23] == 0) || (piVar7[0x3f2] != 0)) {
              uVar12 = func_0x82c5d490(piVar7);
              iVar8 = func_0x82b95b70(uVar12);
              if (iVar8 == 0) {
                uVar11 = uVar6 + 0xce;
              }
              else {
                uVar11 = uVar6 + 0xd0;
              }
            }
            else {
              uVar12 = func_0x82c5d490(piVar7);
              iVar8 = func_0x82b95b70(uVar12);
              if (iVar8 == 0) {
                uVar11 = uVar6 + 0x68;
              }
              else {
                uVar11 = uVar6 + 0x6a;
              }
            }
          }
          else {
            uVar11 = uVar6 + 4;
          }
        }
        else {
          uVar11 = uVar6 + 900;
        }
      }
      else if ((((sVar2 == 6) || (sVar2 == 7)) || (sVar2 == 0x10)) || (sVar2 == 0x11)) {
        if ((piVar7[0xb25] == 0) && (piVar7[0xb26] == 0)) {
          if ((piVar7[0xb23] == 0) || (uVar11 = uVar6 + 0x66, piVar7[0x3f2] != 0)) {
            uVar11 = uVar6 + 0xcc;
          }
        }
        else {
          uVar11 = uVar6 + 2;
        }
      }
      else {
        uVar11 = func_0x82ecf7e8(9,0);
        uVar11 = uVar11 & 1;
        if ((piVar7[0xb25] == 0) && (piVar7[0xb26] == 0)) {
          if ((piVar7[0xb23] == 0) || (piVar7[0x3f2] != 0)) {
            if ((int)param_3 == 0) {
              uVar11 = uVar11 + 0xca;
            }
            else {
              func_0x82b571b0(piVar7,local_120,param_3);
              uVar11 = local_120[0];
            }
          }
          else {
            uVar11 = uVar11 + 100;
          }
        }
      }
    }
  }
  else {
    local_120[0] = 0x198;
    uVar11 = local_120[0];
  }
  local_120[0] = uVar11;
  iVar8 = func_0x82b55908(local_120[0]);
  if (((param_2 & 0xffffffff) != 0) && (-1 < iVar8)) {
    *(uint *)param_2 = local_120[0];
  }
  FUN_82efc938();
  return;
}

