// rea decompile_all
// name: FUN_82802640
// address: 0x82802640
// body: available
// range: 0x82802640-0x828028c7 inclusive
// range: 0x828028fc-0x82802a97 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2021ddcb1ba7334a4c95735a2102f992ea40bd6731985c4c3614df5c415f1971
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x828029ac to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_parts_probe/seeds.tsv (sha256 bdf4c5a01afd0f0fc05821bc23537849a0aa81536a01066a1cfdb736fe8d7a76: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82802640(void)

{
  uint uVar1;
  ushort uVar2;
  ushort uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  int iVar8;
  int iVar9;
  int iVar11;
  int *piVar12;
  undefined8 uVar10;
  short sVar14;
  int iVar13;
  undefined2 uVar15;
  ulonglong uVar16;
  uint *puVar17;
  int iVar18;
  int iVar19;
  ushort *puVar20;
  longlong lVar21;
  longlong lVar22;
  bool bVar23;
  int local_110;
  undefined4 local_100;
  uint local_fc;
  undefined1 auStack_f0 [32];
  undefined1 auStack_d0 [8];
  int local_c8;
  
  iVar11 = FUN_82efc8d0();
  FUN_82802148();
  iVar19 = 0;
  local_110 = 0;
  iVar4 = *(int *)(*(int *)(**(int **)(iVar11 + 4) + 4) + 0x34);
  if (0 < *(int *)(iVar11 + 0xc)) {
    iVar18 = 0;
    do {
      FUN_82efcac0(auStack_d0,(ulonglong)*(uint *)(iVar11 + 4) + 0x28,0x2c);
      puVar20 = (ushort *)(iVar19 + local_c8);
      uVar2 = *(ushort *)(iVar19 + local_c8);
      uVar5 = *(uint *)(puVar20 + 0xc);
      iVar8 = (int)(*(uint *)(puVar20 + 2) << 0x11 | *(uint *)(puVar20 + 2) >> 0xf) >> 0x11;
      *(ushort *)(iVar19 + local_c8) = uVar2 & 0xfffb;
      uVar16 = (longlong)iVar8 / 3 + ((longlong)iVar8 >> 0x3f);
      uVar1 = iVar8 / 3;
      lVar22 = (longlong)(int)uVar1;
      uVar16 = (uVar16 & 0xffffffff) + ((uVar16 & 0xffffffff) >> 0x1f);
      iVar13 = *(int *)(iVar4 + 0xe8);
      lVar21 = (longlong)iVar8 - (uVar16 + (uVar16 & 0x7fffffff) * 2);
      uVar6 = *(uint *)(&DAT_820f2340 + uVar1 * 4);
      uVar3 = *(ushort *)
               ((int)((lVar22 + ((ulonglong)uVar1 & 0x7fffffff) * 2 + lVar21 + 2 & 0xffffffff) << 2)
               + iVar13);
      bVar23 = uVar3 != uVar5;
      if (iVar8 == 6) {
        bVar23 = ((*(byte *)(iVar13 + 3) & 3) != *(uint *)(iVar11 + 0x18) ||
                 (*(byte *)(iVar13 + 2) & 3) != *(uint *)(iVar11 + 0x14)) || bVar23;
      }
      if (bVar23) {
        if (iVar8 == 6) {
          *(uint *)(iVar11 + 0x14) = *(byte *)(iVar13 + 2) & 3;
          *(uint *)(iVar11 + 0x18) = *(byte *)(iVar13 + 3) & 3;
        }
        if (*(int *)(*(int *)(**(int **)(iVar11 + 4) + 4) + 0x58) != 0) {
          puVar7 = *(uint **)(*(int *)(iVar11 + 0x10) + iVar18);
          uVar1 = *puVar7;
          if (((uVar1 & 0xffff) <
               (uint)(*(int *)(DAT_833c82fc + 0x10) - *(int *)(DAT_833c82fc + 8) >> 3)) &&
             (puVar17 = (uint *)((uVar1 & 0xffff) * 8 + *(int *)(DAT_833c82fc + 8)),
             *puVar17 == uVar1)) {
            piVar12 = (int *)puVar17[1];
          }
          else {
            piVar12 = (int *)0x0;
          }
          puVar7[1] = (uint)piVar12;
          if (piVar12 != (int *)0x0) {
            (**(code **)(*piVar12 + 8))();
          }
        }
        *(uint *)(puVar20 + 0xc) = (uint)uVar3;
        if (*(int *)((int)(((ulonglong)uVar6 + ((ulonglong)uVar6 & 0x1fffffff) * 8 + lVar21 &
                           0xffffffff) << 2) + DAT_83574a24) != 0) {
          uVar10 = func_0x827f2558(lVar22,lVar21,(uint)uVar3);
          sVar14 = func_0x827f2490(lVar22,lVar21,uVar10);
          uVar16 = (ulonglong)sVar14;
          switch(*(undefined4 *)(**(int **)(iVar11 + 4) + 8)) {
          case 0:
            iVar9 = (*(int *)(puVar20 + 2) << 0x11) >> 0x11;
            if (iVar9 == 6) {
              func_0x827a0878(auStack_f0,0x20,"texture/tb3/%05d",
                              (*(byte *)(iVar13 + 3) & 3) * '\x04' + (*(byte *)(iVar13 + 2) & 3));
              goto switchD_828028c4_caseD_1;
            }
            if ((iVar9 != 0) ||
               (iVar13 = func_0x827ea670((*(int **)(iVar11 + 4))[1],local_110), iVar13 == 0)) {
              if ((*(uint *)(puVar20 + 2) & 0x7fff) == 9) break;
              goto LAB_82802980;
            }
            func_0x827a0878(auStack_f0,0x20,0xffffffff820f3c48,(&PTR_DAT_833226a0)[iVar8],9999);
            goto LAB_82802a00;
          default:
            goto switchD_828028c4_caseD_1;
          case 9:
          case 0xb:
            iVar13 = (int)sVar14;
            if ((19999 < iVar13) ||
               (uVar1 = iVar13 / 1000 + (iVar13 >> 0x1f),
               uVar16 + ((longlong)(int)uVar1 + (ulonglong)(uVar1 >> 0x1f)) * -1000 == 1)) {
LAB_828029d8:
              uVar16 = 0;
            }
            break;
          case 0xc:
            iVar13 = (int)sVar14;
            if (19999 < iVar13) goto LAB_828029d8;
            uVar1 = iVar13 / 1000 + (iVar13 >> 0x1f);
            uVar15 = func_0x827f2640(lVar22,lVar21,uVar10);
            uVar16 = func_0x827f23a0(-(ulonglong)
                                      (uVar16 + ((longlong)(int)uVar1 + (ulonglong)(uVar1 >> 0x1f))
                                                * -1000 != 1) & uVar16,uVar15);
          }
          func_0x827a0878(auStack_f0,0x20,0xffffffff820f3c48,(&PTR_DAT_833226a0)[iVar8],uVar16);
switchD_828028c4_caseD_1:
          if ((int)uVar16 != 0) {
LAB_82802a00:
            *puVar20 = *puVar20 | 0x20;
            iVar13 = func_0x827e2cf8(iVar4,auStack_f0,&local_100);
            if (iVar13 != 0) {
              *(undefined4 *)(puVar20 + 6) = local_100;
              *(uint *)(puVar20 + 2) =
                   (local_fc & 0x1f) << 0x16 | *(uint *)(puVar20 + 2) & 0xf83fffff;
              goto LAB_82802988;
            }
          }
        }
LAB_82802980:
        func_0x827fdd18(puVar20);
      }
      else {
        *puVar20 = uVar2 & 0xfffb | 4;
      }
LAB_82802988:
      iVar19 = iVar19 + 0x30;
      iVar18 = iVar18 + 4;
      local_110 = local_110 + 1;
    } while (local_110 < *(int *)(iVar11 + 0xc));
  }
  FUN_82efc920();
  return;
}

