// rea decompile_all
// name: FUN_82e03ce0
// address: 0x82e03ce0
// body: available
// range: 0x82e03ce0-0x82e046c3 inclusive
// range: 0x82e046ec-0x82e04b17 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 232e1261e6283b4507afb924d72ce0628293b257ea37a7ad58578f3f1f3fef5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82e04b14 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_pose_mix_probe/seeds.tsv (sha256 e0b84cfdbfcbc15831360c6986e0703fbdf7ada3a1a1cc00cb1c618ca9a7301c: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e03ce0(void)

{
  char cVar1;
  float fVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar9;
  int iVar10;
  undefined8 uVar8;
  int iVar11;
  int iVar12;
  undefined4 uVar13;
  char *pcVar14;
  char *pcVar15;
  int iVar16;
  longlong lVar17;
  undefined4 uVar18;
  uint uVar19;
  undefined4 uVar20;
  double dVar21;
  undefined8 uVar22;
  undefined8 uVar23;
  undefined8 uVar24;
  undefined8 uVar25;
  undefined8 uVar26;
  undefined8 uVar27;
  undefined8 uVar28;
  undefined8 uVar29;
  double dVar30;
  undefined8 uVar31;
  double dVar32;
  undefined8 uVar33;
  undefined8 uVar34;
  undefined8 uVar35;
  uint local_aec;
  char *local_ac0;
  char *local_a84;
  char *local_a7c;
  char *local_a74;
  char *local_a64;
  undefined *local_a40;
  undefined4 local_a3c;
  undefined4 local_a38;
  undefined4 local_a34;
  char *local_a30 [5];
  undefined4 local_a1c;
  char *local_a18;
  undefined4 local_a14;
  char *local_a10;
  undefined4 local_a0c;
  char *local_a08;
  undefined4 local_a04;
  char *local_a00;
  undefined4 local_9fc;
  char *local_9f8;
  undefined4 local_9f4;
  char *local_9f0;
  undefined4 local_9ec;
  char *local_9e8;
  undefined4 local_9e4;
  char *local_9e0;
  undefined4 local_9dc;
  char *local_9d8;
  undefined4 local_9d4;
  char *local_9d0;
  undefined4 local_9cc;
  char *local_9c8;
  undefined4 local_9c4;
  char *local_9c0;
  undefined4 local_9bc;
  char *local_9b8;
  undefined4 local_9b4;
  char *local_9b0;
  undefined4 local_9ac;
  char *local_9a8;
  undefined4 local_9a4;
  undefined1 auStack_9a0 [128];
  undefined *local_920;
  undefined4 local_91c;
  undefined4 local_918;
  undefined4 local_914;
  undefined4 local_910;
  undefined4 local_90c;
  undefined1 auStack_908 [2312];
  
  FUN_82efc8d0();
  iVar9 = FUN_82efd194();
  iVar7 = DAT_83532b88;
  iVar12 = DAT_8344adc0;
  if ((((DAT_83532b88 == 0) || (DAT_8344adc0 == 0)) || (DAT_83574a08 == 0)) ||
     (((iVar3 = *(int *)(DAT_83574a08 + 0x17c), iVar3 == 0 ||
       (iVar4 = *(int *)(DAT_83574a08 + 0x180), iVar4 == 0)) ||
      ((iVar5 = *(int *)(iVar4 + 0x664), iVar5 < 0 ||
       ((1 < iVar5 || (iVar5 = *(int *)((iVar5 + 1) * 4 + DAT_83574a68), iVar5 == 0))))))))
  goto LAB_82e04b08;
  if (*(uint *)(DAT_833c80b4 + 0x18) < 0x38) {
    uVar13 = 0;
  }
  else {
    uVar13 = *(undefined4 *)(*(int *)(DAT_833c80b4 + 0x1c) + 0xdc);
  }
  (**(code **)(*DAT_83574980 + 0x10))(DAT_83574980,uVar13,0);
  local_aec = 0;
  local_a74 = "(P)";
  local_a7c = "(R)";
  local_a84 = "No Message";
  uVar25 = 0x4044000000000000;
  uVar22 = 0x4081d00000000000;
  uVar33 = 0x4051800000000000;
  uVar29 = 0x4059800000000000;
  uVar28 = 0x4060c00000000000;
  uVar27 = 0x4055800000000000;
  uVar23 = 0x4079a00000000000;
  dVar21 = 1.0;
  uVar35 = 0x4042000000000000;
  uVar34 = 0x4084500000000000;
  uVar31 = 0x4038000000000000;
  uVar24 = 0x407b800000000000;
  uVar26 = 0x4082c00000000000;
  local_a64 = "Rank: BEST";
  uVar20 = 0xff0000ff;
  do {
    pcVar14 = "Possible";
    iVar16 = local_aec * 0x14 + iVar9;
    if (*(int *)(iVar16 + 4) != 0) {
      if ((local_aec < 5) && (local_aec != 1)) {
        if (local_aec == 2) {
          iVar11 = *(int *)(iVar7 + 0x38);
          iVar10 = *(int *)(iVar7 + 0x40);
          if (iVar11 == 0) {
            if (iVar10 != 0) {
              func_0x827a0878(auStack_9a0,0x80,"Success %d",*(undefined4 *)(iVar7 + 0x48));
              func_0x822200f8(auStack_9a0);
              func_0x82e02cc0(uVar34,uVar29,uVar35,iVar9,uVar13);
              func_0x827a0878(auStack_9a0,0x80,0xffffffff82155ef8,iVar10);
              func_0x822200f8(auStack_9a0);
              func_0x82e02cc0(uVar34,uVar28,uVar35,iVar9,uVar13);
            }
          }
          else {
            local_a30[0] = "None";
            local_a18 = "CG failure";
            local_a30[2] = "ProhibitionAction";
            local_a30[4] = "Defense failure";
            local_a10 = "TD failure";
            local_a08 = "CG CatchToClince";
            local_a00 = "CG KickCatch";
            local_9e0 = "MajorCounterTD";
            local_9d8 = "TimeUp";
            local_9d0 = "Specified CG CatchToClince";
            local_9c8 = "Specified CG KickCatch";
            local_a30[1] = (char *)0xffffffff;
            local_a30[3] = (char *)0xffff0000;
            local_a1c = 0xffff0000;
            local_a14 = 0xffff0000;
            local_a0c = 0xffff0000;
            local_9f8 = "CG KickCatchToATK";
            local_9f0 = "CG KickCut";
            local_9e8 = "RotAttackCatch";
            local_9c0 = "Specified CG KickCatchToATK";
            local_9b8 = "Specified CG KickCut";
            local_9b0 = "Specified RotAttackCatch";
            local_9a8 = "Specified MajorCounterTD";
            uVar18 = *(undefined4 *)(iVar7 + 0x48);
            local_a04 = uVar20;
            local_9fc = uVar20;
            local_9f4 = uVar20;
            local_9ec = uVar20;
            local_9e4 = uVar20;
            local_9dc = uVar20;
            local_9d4 = uVar20;
            local_9cc = uVar20;
            local_9c4 = uVar20;
            local_9bc = uVar20;
            local_9b4 = uVar20;
            local_9ac = uVar20;
            local_9a4 = uVar20;
            func_0x827a0878(auStack_9a0,0x80,0xffffffff820010e0,
                            local_a30[*(int *)(iVar7 + 0x54) * 2]);
            func_0x822200f8(auStack_9a0);
            func_0x82e02cc0(uVar34,uVar33,uVar35,iVar9,uVar13);
            func_0x827a0878(auStack_9a0,0x80,0xffffffff82155fe4,uVar18,
                            (double)*(float *)(iVar7 + 0x50));
            func_0x822200f8(auStack_9a0);
            func_0x82e02cc0(uVar34,uVar29,uVar35,iVar9,uVar13);
            func_0x827a0878(auStack_9a0,0x80,0xffffffff82155ef8,iVar11);
            func_0x822200f8(auStack_9a0);
            func_0x82e02cc0(uVar34,uVar28,uVar35,iVar9,uVar13);
          }
        }
        else if (local_aec == 3) {
          iVar11 = *(int *)(iVar7 + 0x5c);
          if ((-1 < iVar11) && (iVar10 = func_0x82baf0b0(iVar5), 0 < iVar10)) {
            pcVar15 = "[----------------]";
            iVar11 = ((uint)*(ushort *)((iVar11 + 1) * 8 + *(int *)(*(int *)(iVar7 + 0x6c) + 8)) +
                     iVar10) * 8 + *(int *)(*(int *)(iVar7 + 0x6c) + 0xc);
            if ((*(char *)(iVar11 + -8) == '\0') || (*(char *)(iVar11 + -8) == '\x01')) {
              cVar1 = *(char *)(iVar11 + -7);
              if (cVar1 == '\0') {
                uVar18 = 4;
                pcVar14 = pcVar15;
                pcVar15 = "Impossibility";
              }
              else {
                if ((cVar1 == '\x01') || (cVar1 == '\x02')) goto LAB_82e044b4;
                if (cVar1 == '\x03') {
                  uVar18 = 3;
                }
                else {
                  uVar18 = 2;
                  pcVar14 = "Impossibility";
                }
              }
            }
            else {
              cVar1 = *(char *)(iVar11 + -7);
              if (cVar1 != '\0') {
                if ((cVar1 == '\x01') || (cVar1 == '\x02')) {
LAB_82e044b4:
                  uVar18 = 1;
                  goto LAB_82e044c0;
                }
                if (cVar1 == '\x03') {
                  uVar18 = 3;
                  goto LAB_82e044c0;
                }
              }
              uVar18 = 4;
              pcVar14 = pcVar15;
              pcVar15 = "Impossibility";
            }
LAB_82e044c0:
            func_0x822200f8(pcVar14);
            func_0x82e02cc0(uVar24,uVar33,uVar31,iVar9,uVar13);
            func_0x822200f8(pcVar15);
            func_0x82e02cc0(uVar24,uVar27,uVar31,iVar9,uVar13);
            local_a3c = 0;
            local_a38 = 0;
            local_a40 = &DAT_82134fbc;
            local_a34 = uVar18;
            (**(code **)(*DAT_83574a14 + 0xa4))(DAT_83574a14,0x5a,&local_a40);
            local_920 = &DAT_821466c0;
            FUN_82efca20(auStack_908,0,0x800);
            uVar18 = DAT_8344a8ac;
            local_914 = 0;
            local_91c = 0;
            local_918 = 0;
            local_910 = 2;
            local_90c = 0x6e772a59;
            func_0x82b29b88(DAT_8344a8ac,2);
            func_0x82b29c10(uVar18,0x6e772a59);
            uVar8 = func_0x82b29cb0(uVar18,*(undefined4 *)(iVar11 + -4),0);
            func_0x827a0a78(auStack_908,0x400,uVar8);
            (**(code **)(*DAT_83574a14 + 0xa4))(DAT_83574a14,8,&local_920);
            local_a40 = &DAT_82001168;
            local_920 = local_a40;
            goto LAB_82e045f8;
          }
        }
        else if (local_aec == 0) {
          func_0x827a0878(auStack_9a0,0x80,"%d / %d",(int)*(float *)(iVar12 + 0x10),1000);
          func_0x822200f8(auStack_9a0);
          func_0x82e02cc0(uVar26,uVar26,uVar25,iVar9,uVar13);
          fVar2 = *(float *)(iVar12 + 0x10);
          if (fVar2 < *(float *)(iVar12 + 0x1c)) {
            if (fVar2 < *(float *)(iVar12 + 0x18)) {
              iVar11 = 2;
              if (fVar2 < *(float *)(iVar12 + 0x14)) {
                iVar11 = 3;
              }
            }
            else {
              iVar11 = 1;
            }
          }
          else {
            iVar11 = 0;
          }
          if (iVar11 == 1) {
            pcVar14 = "Rank: GREAT";
          }
          else if (iVar11 == 2) {
            pcVar14 = "Rank: GOOD";
          }
          else {
            pcVar14 = local_a64;
            if (iVar11 != 0) {
              pcVar14 = "Rank: BAD";
            }
          }
          func_0x827a0878(auStack_9a0,0x80,pcVar14);
          func_0x822200f8(auStack_9a0);
          func_0x82e02cc0(uVar26,uVar22,uVar25,iVar9,uVar13);
        }
        else {
LAB_82e045f8:
          iVar11 = func_0x82bd8168(iVar12,0x25);
          if (iVar11 == 2) {
            local_ac0 = local_a7c;
            pcVar14 = local_a7c;
            if (*(int *)(iVar7 + 0x20) == 3) {
              if (*(int *)(*(int *)(iVar7 + 0x7c) + 0x1c) == 0) {
                local_ac0 = "(W)";
                pcVar14 = local_ac0;
              }
              else {
                pcVar14 = "(P)";
                pcVar15 = local_a74;
                if ((((DAT_83574a08 != 0) &&
                     (iVar11 = *(int *)(DAT_83574a08 + 0x180), pcVar15 = pcVar14, iVar11 != 0)) &&
                    (iVar11 = func_0x82b9c870(iVar11,(ulonglong)*(uint *)(iVar11 + 0x6ee4) + 0x330),
                    iVar11 != 0)) && ((*(uint *)(iVar11 + 0x78) & 0xff000) == 0xff000)) {
                  pcVar15 = "(I)";
                }
                local_ac0 = local_a84;
                pcVar14 = local_a84;
                switch(*(undefined4 *)(*(int *)(iVar7 + 0x7c) + 0x20)) {
                case 1:
                case 2:
                case 5:
                case 6:
                  local_ac0 = "(-)";
                  pcVar14 = pcVar15;
                  break;
                case 3:
                case 4:
                case 7:
                case 8:
                case 9:
                case 10:
                  local_ac0 = pcVar15;
                  pcVar14 = "(-)";
                }
              }
            }
            func_0x822200f8(pcVar14);
            func_0x82e02cc0(uVar23,uVar33,uVar31,iVar9,uVar13);
            func_0x822200f8(local_ac0);
            func_0x82e02cc0(uVar23,uVar27,uVar31,iVar9,uVar13);
          }
        }
      }
      if ((DAT_83574a08 != 0) && (iVar11 = func_0x82b444a0(DAT_83574a08), iVar11 == 0)) {
        *(float *)(iVar16 + 8) = (float)((double)*(float *)(iVar16 + 8) + dVar21);
      }
    }
    local_aec = local_aec + 1;
  } while ((int)local_aec < 5);
  iVar12 = func_0x82bd8168(iVar12,0x25);
  if (iVar12 != 0) {
    dVar21 = 220.0;
    uVar22 = 0x4059000000000000;
    uVar23 = 0x4041800000000000;
    if (0 < iVar12) {
      uVar24 = func_0x82e02588();
      func_0x827a0878(auStack_9a0,0x80,0xffffffff82155e44,uVar24);
      func_0x822200f8(auStack_9a0);
      func_0x82e02cc0(uVar22,dVar21,uVar23,iVar9,uVar13);
    }
    uVar19 = (uint)(0 < iVar12);
    dVar32 = 30.0;
    if (iVar12 == 1) {
      lVar17 = 0;
      iVar16 = 0;
      iVar11 = 0x17c;
      iVar12 = 1;
      do {
        iVar10 = iVar12;
        lVar17 = lVar17 + 1;
        iVar12 = iVar16 + *(int *)(iVar7 + 0x7c);
        func_0x827a0878(auStack_9a0,0x80,0xffffffff82155e08,lVar17,*(undefined4 *)(iVar12 + 4),
                        *(undefined4 *)(iVar12 + 8),*(undefined4 *)(iVar12 + 0xc),
                        *(undefined4 *)(iVar12 + 0x10));
        func_0x822200f8(auStack_9a0);
        func_0x82e02cc0(uVar22,(double)(float)((double)(longlong)iVar10 * dVar32 + dVar21),uVar23,
                        iVar9,uVar13);
        iVar11 = iVar11 + 4;
        iVar16 = iVar16 + 0x18;
        iVar12 = iVar10 + 1;
      } while (iVar11 < 0x184);
      iVar12 = *(int *)(iVar7 + 0x7c);
      func_0x827a0878(auStack_9a0,0x80,0xffffffff82155ddc,*(undefined4 *)(iVar12 + 0x38),
                      (double)*(float *)(iVar12 + 0x3c),(double)*(float *)(iVar12 + 0x40),
                      *(undefined4 *)(iVar12 + 0x48));
      func_0x822200f8(auStack_9a0);
      func_0x82e02cc0(uVar22,(double)(float)((double)(longlong)(iVar10 + 1) * dVar32 + dVar21),
                      uVar23,iVar9,uVar13);
      uVar19 = iVar10 + 2;
    }
    else if (iVar12 < 1) goto LAB_82e04aec;
    uVar25 = func_0x82c5ea88(iVar3,iVar4,0);
    uVar6 = *(uint *)(iVar7 + 0x5c);
    uVar24 = func_0x82baf0b0(iVar5);
    func_0x827a0878(uVar25,auStack_9a0,0x80,0xffffffff82155db8,(ulonglong)uVar6 + 1,uVar24,uVar25);
    func_0x822200f8(auStack_9a0);
    func_0x82e02cc0(uVar22,(double)(float)((double)(longlong)(int)uVar19 * dVar32 + dVar21),uVar23,
                    iVar9,uVar13);
    uVar20 = *(undefined4 *)(iVar7 + 0x60);
    dVar30 = (double)*(float *)(iVar7 + 100);
    lVar17 = func_0x82e02980(iVar7,0);
    func_0x827a0878(dVar30,auStack_9a0,0x80,0xffffffff82155d90,lVar17 + 1,dVar30,uVar20);
    func_0x822200f8(auStack_9a0);
    func_0x82e02cc0(uVar22,(double)(float)((double)(longlong)(int)(uVar19 + 1) * dVar32 + dVar21),
                    uVar23,iVar9,uVar13);
  }
LAB_82e04aec:
  (**(code **)(*DAT_83574980 + 0x14))(DAT_83574980,uVar13);
LAB_82e04b08:
  FUN_82efd1e0();
  FUN_82efc920();
  return;
}

