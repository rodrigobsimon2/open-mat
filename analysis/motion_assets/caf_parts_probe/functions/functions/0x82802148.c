// rea decompile_all
// name: FUN_82802148
// address: 0x82802148
// body: available
// range: 0x82802148-0x828022bf inclusive
// range: 0x828022f0-0x8280263f inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2021ddcb1ba7334a4c95735a2102f992ea40bd6731985c4c3614df5c415f1971
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x8280263c to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_parts_probe/seeds.tsv (sha256 bdf4c5a01afd0f0fc05821bc23537849a0aa81536a01066a1cfdb736fe8d7a76: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82802148(void)

{
  uint uVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  int iVar9;
  undefined8 uVar8;
  short sVar14;
  int iVar10;
  int iVar11;
  int *piVar12;
  int iVar13;
  ulonglong uVar15;
  int iVar16;
  ulonglong uVar17;
  longlong lVar18;
  longlong lVar19;
  ushort *puVar20;
  int local_100;
  int local_fc;
  undefined4 local_f8;
  uint local_f4;
  undefined1 auStack_f0 [32];
  undefined1 auStack_d0 [8];
  int local_c8;
  
  iVar9 = FUN_82efc8d0();
  iVar16 = 0;
  local_fc = 0;
  iVar3 = *(int *)(*(int *)(**(int **)(iVar9 + 4) + 4) + 0x34);
  if (0 < *(int *)(iVar9 + 0xc)) {
    local_100 = 0;
    do {
      FUN_82efcac0(auStack_d0,(ulonglong)*(uint *)(iVar9 + 4) + 0x28,0x2c);
      puVar20 = (ushort *)(iVar16 + local_c8);
      iVar13 = (int)(*(uint *)(puVar20 + 2) << 0x11 | *(uint *)(puVar20 + 2) >> 0xf) >> 0x11;
      *(ushort *)(iVar16 + local_c8) = *(ushort *)(iVar16 + local_c8) & 0xfff7;
      uVar15 = (longlong)iVar13 / 3 + ((longlong)iVar13 >> 0x3f);
      uVar1 = iVar13 / 3;
      lVar19 = (longlong)(int)uVar1;
      uVar15 = (uVar15 & 0xffffffff) + ((uVar15 & 0xffffffff) >> 0x1f);
      lVar18 = (longlong)iVar13 - (uVar15 + (uVar15 & 0x7fffffff) * 2);
      uVar4 = *(uint *)(&DAT_820f2340 + uVar1 * 4);
      uVar2 = *(ushort *)
               ((int)((lVar19 + ((ulonglong)uVar1 & 0x7fffffff) * 2 + lVar18 + 2 & 0xffffffff) << 2)
               + *(int *)(iVar3 + 0xe8));
      uVar15 = (ulonglong)uVar2;
      uVar8 = func_0x827f2558(lVar19,lVar18,uVar15);
      sVar14 = func_0x827f2640(lVar19,lVar18,uVar15);
      if (*(uint *)(puVar20 + 10) == uVar15) {
        *puVar20 = *puVar20 | 8;
        goto LAB_82802610;
      }
      uVar17 = 0;
      if (*(int *)((int)(((ulonglong)uVar4 + ((ulonglong)uVar4 & 0x1fffffff) * 8 + lVar18 &
                         0xffffffff) << 2) + DAT_83574a24) != 0) {
        iVar11 = *(int *)(**(int **)(iVar9 + 4) + 8);
        switch(iVar11) {
        case 1:
        case 9:
        case 0xb:
          break;
        default:
          sVar14 = func_0x827f2490(lVar19,lVar18,uVar8);
          uVar15 = (ulonglong)sVar14;
          goto LAB_82802394;
        case 0xc:
          uVar15 = func_0x827f23a0(uVar15,sVar14);
        }
        iVar10 = (int)uVar15;
        if (iVar10 < 20000) {
          if ((*(uint *)(puVar20 + 10) != 0) &&
             ((longlong)(int)(uVar2 / 1000) * 1000 ==
              (((ulonglong)*(uint *)(puVar20 + 10) / 1000) * 1000 & 0xffffffff))) {
            *puVar20 = *puVar20 | 8;
            goto LAB_82802610;
          }
          if (((iVar11 == 0xb) && (4000 < iVar10)) && (iVar10 < 9999)) {
            uVar15 = 1;
            lVar18 = 0;
          }
          else {
            uVar15 = (longlong)(iVar10 / 1000) * 1000 + 1;
            lVar18 = (longlong)((int)uVar15 / 1000);
          }
        }
        else {
          lVar18 = (longlong)((int)sVar14 / 1000);
        }
        uVar17 = lVar18 + 0x26ad;
      }
LAB_82802394:
      if ((int)uVar15 == 0) {
LAB_82802600:
        func_0x827fdcd8(puVar20);
LAB_82802608:
        func_0x827fdd58(puVar20);
      }
      else {
        *(uint *)(puVar20 + 10) = (uint)uVar2;
        uVar2 = *puVar20;
        iVar11 = (((int)(*(uint *)(puVar20 + 2) << 0x11 | *(uint *)(puVar20 + 2) >> 0xf) >> 0x11) +
                 1) * 4;
        uVar5 = (ushort)(((ulonglong)*(uint *)(*(int *)(DAT_83574a20 + 0x14) + iVar11) & 1) << 10);
        *puVar20 = uVar5 | uVar2 & 0xfbff;
        uVar6 = (ushort)(((ulonglong)(*(uint *)(*(int *)(DAT_83574a20 + 0x14) + iVar11) >> 1) & 1)
                        << 9);
        *puVar20 = uVar6 | uVar5 | uVar2 & 63999;
        uVar7 = (ushort)(((ulonglong)(*(uint *)(*(int *)(DAT_83574a20 + 0x14) + iVar11) >> 2) & 1)
                        << 8);
        *puVar20 = uVar7 | uVar6 | uVar5 | uVar2 & 0xf8ff;
        *puVar20 = ((ushort)(*(uint *)(*(int *)(DAT_83574a20 + 0x14) + iVar11) >> 3) & 1) << 7 |
                   uVar7 | uVar6 | uVar5 | uVar2 & 0xf83f | 0x40;
        func_0x827a0878(auStack_f0,0x20,0xffffffff820f3c48,(&PTR_DAT_833226a0)[iVar13],uVar15);
        iVar11 = func_0x827e2cf8(iVar3,auStack_f0,&local_f8);
        if (iVar11 == 0) goto LAB_82802600;
        if (*(int *)(*(int *)(**(int **)(iVar9 + 4) + 4) + 0x58) != 0) {
          iVar11 = 0;
          do {
            if (iVar11 == 0) {
              uVar2 = *puVar20 & 0x400;
joined_r0x828025d4:
              if (uVar2 != 0) goto LAB_828024c0;
            }
            else {
              if (iVar11 == 1) {
                if (((*puVar20 & 0x100) == 0) || ((*puVar20 & 0x10) != 0)) goto LAB_828024f0;
              }
              else if (iVar11 == 2) {
                uVar2 = *puVar20 & 0x80;
                goto joined_r0x828025d4;
              }
LAB_828024c0:
              piVar12 = (int *)func_0x82801fa8(*(undefined4 *)
                                                (*(int *)(*(int *)(iVar9 + 8) + local_100) +
                                                iVar11 * 4));
              if (piVar12 != (int *)0x0) {
                (**(code **)(*piVar12 + 8))();
              }
            }
LAB_828024f0:
            iVar11 = iVar11 + 1;
          } while (iVar11 < 3);
        }
        *(undefined4 *)(puVar20 + 4) = local_f8;
        *(uint *)(puVar20 + 2) = local_f4 << 0x1b | *(uint *)(puVar20 + 2) & 0x7ffffff;
        if (((uVar17 & 0xffffffff) != 0) &&
           ((ulonglong)*(uint *)(puVar20 + 0xe) != (uVar17 & 0xffffffff))) {
          *puVar20 = *puVar20 | 0x10;
          func_0x827a0878(auStack_f0,0x20,0xffffffff820f3c48,(&PTR_DAT_833226a0)[iVar13],uVar17);
          iVar13 = func_0x827e2cf8(iVar3,auStack_f0,&local_f8);
          if (iVar13 != 0) {
            piVar12 = (int *)func_0x82801fa8(*(undefined4 *)
                                              (*(int *)(*(int *)(iVar9 + 8) + local_100) + 4));
            if (piVar12 != (int *)0x0) {
              (**(code **)(*piVar12 + 8))();
            }
            *(undefined4 *)(puVar20 + 8) = local_f8;
            *(int *)(puVar20 + 0xe) = (int)uVar17;
            *puVar20 = *puVar20 & 0xfffd;
            *(uint *)(puVar20 + 2) = (local_f4 & 0x1f) << 0x11 | *(uint *)(puVar20 + 2) & 0xffc1ffff
            ;
            goto LAB_82802610;
          }
          goto LAB_82802608;
        }
        uVar2 = *puVar20;
        *puVar20 = uVar2 | 2;
        if ((uVar17 & 0xffffffff) == 0) {
          *puVar20 = uVar2 & 0xffef | 2;
        }
      }
LAB_82802610:
      iVar16 = iVar16 + 0x30;
      local_fc = local_fc + 1;
      local_100 = local_100 + 4;
    } while (local_fc < *(int *)(iVar9 + 0xc));
  }
  FUN_82efc920();
  return;
}

