// rea decompile_all
// name: FUN_82ba4040
// address: 0x82ba4040
// body: available
// range: 0x82ba4040-0x82ba4683 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: f13327ca2dc6b25a4fb22f7276f442414bffab0ef5e7cec43fcd676add040c80
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_link_collision_probe/seeds.tsv (sha256 c5210ccd423c60853aca553dfa26032a4bbcac1d299e963eb368078a606739ab: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ba4040(undefined8 param_1,ulonglong param_2,undefined8 param_3)

{
  bool bVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  uint uVar6;
  int *piVar8;
  int iVar9;
  char cVar14;
  int iVar10;
  int iVar11;
  undefined2 uVar13;
  uint uVar12;
  undefined8 uVar7;
  ulonglong uVar15;
  int *piVar16;
  int *piVar17;
  uint local_120 [4];
  undefined1 auStack_110 [8];
  int local_108;
  undefined1 auStack_c0 [8];
  int local_b8;
  
  piVar8 = (int *)FUN_82efc8e8();
  uVar15 = (ulonglong)(uint)piVar8[0x1b18];
  if (((DAT_83574a08 == 0) || (iVar9 = (**(code **)(*piVar8 + 0xbc))(), iVar9 < 0)) || (9 < iVar9))
  {
    piVar16 = (int *)0x0;
  }
  else {
    piVar16 = *(int **)((iVar9 + 0x5f) * 4 + DAT_83574a08);
  }
  piVar17 = piVar8;
  if (piVar8[0x1b18] != -1) {
    piVar17 = piVar16;
  }
  FUN_82efcac0(auStack_110,(ulonglong)(uint)piVar8[0x1bb9] + 0x330,0x50);
  iVar9 = func_0x822c1278(piVar8,auStack_110);
  if (iVar9 == 0) {
    return 0xffffffffffffffff;
  }
  FUN_82efcac0(auStack_c0,(ulonglong)(uint)piVar8[0x1bc5] + 0x330,0x50);
  iVar10 = 0;
  cVar14 = func_0x82904660(piVar8 + 0x1675);
  if (cVar14 != '\0') {
    iVar10 = func_0x822c1278(piVar8,auStack_c0);
  }
  local_120[0] = 0xffffffff;
  sVar2 = *(short *)(iVar9 + 6);
  uVar6 = (uint)(uVar15 + 1 != uVar15 + (uVar15 == 0xffffffffffffffff));
  if (((sVar2 == 0x452) || (sVar2 == 0x44f)) || (sVar2 == 0x44e)) goto LAB_82ba4194;
  if (sVar2 == 0x451) {
    sVar2 = *(short *)(iVar9 + 2);
LAB_82ba4184:
    local_120[0] = uVar6 + 0xd2;
    if ((sVar2 != 8) && (sVar2 != 9)) goto LAB_82ba419c;
    goto LAB_82ba4194;
  }
  sVar3 = *(short *)(iVar9 + 10);
  if (((sVar3 == 0x25f) || (sVar3 == 0x26b)) || (sVar4 = *(short *)(iVar9 + 8), sVar4 == 0x206)) {
    local_120[0] = uVar6 + 0xd2;
    if ((*(short *)(iVar9 + 2) == 8) || (*(short *)(iVar9 + 2) == 9)) {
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
    if ((iVar10 == 0) ||
       (((*(short *)(iVar10 + 10) != 0x25f && (*(short *)(iVar10 + 10) != 0x26b)) &&
        (*(short *)(iVar10 + 8) != 0x206)))) {
      sVar5 = *(short *)(iVar9 + 4);
      if ((sVar5 == 0x44c) || (sVar2 == 0x44d)) {
        local_120[0] = uVar6 + 0xd2;
        if (iVar10 == 0) goto LAB_82ba419c;
        sVar2 = *(short *)(iVar10 + 2);
        goto LAB_82ba4184;
      }
      iVar11 = func_0x82b95f50(iVar9);
      if (iVar11 != 0) {
        local_120[0] = uVar6 + 800;
        if ((*(short *)(iVar9 + 6) == 2) || (*(short *)(iVar9 + 6) == 1)) {
          local_120[0] = 0x198;
        }
        goto LAB_82ba419c;
      }
      iVar11 = func_0x82b95f50(iVar10);
      if (iVar11 != 0) {
        local_120[0] = uVar6 + 800;
        if ((iVar10 != 0) &&
           ((*(short *)(iVar10 + 8) == 0x1fd || (*(short *)(iVar10 + 8) == 0x1fc)))) {
          local_120[0] = 0x198;
        }
        goto LAB_82ba419c;
      }
      if ((((sVar5 == 0xd) || (sVar3 == 0x1fb)) || (sVar5 == 4)) ||
         ((sVar5 == 0x195 || (sVar5 == 0xe)))) {
        local_120[0] = uVar6 + 800;
        if (piVar17 == (int *)0x0) goto LAB_82ba419c;
        iVar11 = func_0x82c8be58(piVar17);
        if (*(int *)(iVar11 + 0x120) != 1) {
          bVar1 = *(int *)(iVar11 + 0x120) == 2;
LAB_82ba44bc:
          if (!bVar1) goto LAB_82ba419c;
        }
LAB_82ba44c0:
        local_120[0] = 0x198;
      }
      else {
        iVar11 = func_0x82b95fa0(iVar9);
        if ((((iVar11 == 0) && (sVar4 != 0x204)) &&
            ((sVar4 != 0x201 && ((sVar4 != 0x209 && (sVar4 != 0x202)))))) &&
           ((iVar10 == 0 ||
            (((sVar3 = *(short *)(iVar10 + 8), sVar3 != 0x201 && (sVar3 != 0x209)) &&
             (sVar3 != 0x202)))))) {
          if ((sVar4 != 0x203) &&
             ((iVar10 == 0 ||
              (((*(short *)(iVar10 + 8) != 0x203 && (*(short *)(iVar10 + 10) != 0x25e)) &&
               ((*(short *)(iVar10 + 10) != 0x26e && (*(short *)(iVar10 + 8) != 0x1fa)))))))) {
            if (((sVar5 == 8) || (sVar5 == 0x1a)) || (sVar5 == 0x21)) {
              local_120[0] = 700;
            }
            goto LAB_82ba419c;
          }
        }
        else if (piVar8[0x1b0e] == 0) {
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
    if ((*(short *)(iVar10 + 2) == 8) || (*(short *)(iVar10 + 2) == 9)) {
      local_120[0] = uVar6 + 800;
    }
    if ((((local_b8 != 10) && (local_b8 != 0xb)) && (local_b8 != 0x14)) && (local_b8 != 0x1e))
    goto LAB_82ba419c;
  }
  local_120[0] = 0x198;
LAB_82ba419c:
  iVar11 = func_0x82c634f0(piVar8);
  if ((iVar11 != 0) || (piVar8[0xc21] != -1)) {
    local_120[0] = 300;
  }
  if ((iVar10 == 0) || ((*(short *)(iVar10 + 8) != 0x20c && (*(short *)(iVar10 + 10) != 0x26d)))) {
    uVar12 = local_120[0];
    if (local_120[0] == 0xffffffff) {
      sVar2 = *(short *)(iVar9 + 2);
      if ((sVar2 == 8) || (sVar2 == 9)) {
        iVar9 = func_0x82b96030(iVar9);
        if (iVar9 == 0) {
          uVar13 = FUN_82c5d490(piVar8);
          iVar9 = func_0x82b95c00(uVar13);
          if (iVar9 == 0) {
            if ((piVar8[0xb23] == 0) || (piVar8[0x3f2] != 0)) {
              uVar13 = FUN_82c5d490(piVar8);
              iVar9 = func_0x82b95b70(uVar13);
              if (iVar9 == 0) {
                uVar12 = uVar6 + 0xce;
              }
              else {
                uVar12 = uVar6 + 0xd0;
              }
            }
            else {
              uVar13 = FUN_82c5d490(piVar8);
              iVar9 = func_0x82b95b70(uVar13);
              if (iVar9 == 0) {
                uVar12 = uVar6 + 0x68;
              }
              else {
                uVar12 = uVar6 + 0x6a;
              }
            }
          }
          else {
            uVar12 = uVar6 + 4;
          }
        }
        else {
          uVar12 = uVar6 + 900;
        }
      }
      else if ((((sVar2 == 6) || (sVar2 == 7)) || (sVar2 == 0x10)) || (sVar2 == 0x11)) {
        if ((piVar8[0xb25] == 0) && (piVar8[0xb26] == 0)) {
          if ((piVar8[0xb23] == 0) || (uVar12 = uVar6 + 0x66, piVar8[0x3f2] != 0)) {
            uVar12 = uVar6 + 0xcc;
          }
        }
        else {
          uVar12 = uVar6 + 2;
        }
      }
      else {
        uVar12 = func_0x82ecf7e8(9,0);
        uVar12 = uVar12 & 1;
        if ((piVar8[0xb25] == 0) && (piVar8[0xb26] == 0)) {
          if ((piVar8[0xb23] == 0) || (piVar8[0x3f2] != 0)) {
            if ((int)param_3 == 0) {
              uVar12 = uVar12 + 0xca;
            }
            else {
              func_0x82b571b0(piVar8,local_120,param_3);
              uVar12 = local_120[0];
            }
          }
          else {
            uVar12 = uVar12 + 100;
          }
        }
      }
    }
  }
  else {
    local_120[0] = 0x198;
    uVar12 = local_120[0];
  }
  local_120[0] = uVar12;
  uVar7 = func_0x82b55908(local_120[0]);
  if (((param_2 & 0xffffffff) != 0) && (-1 < (int)uVar7)) {
    *(uint *)param_2 = local_120[0];
  }
  return uVar7;
}

