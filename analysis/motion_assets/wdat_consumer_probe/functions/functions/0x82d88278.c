// rea decompile_all
// name: FUN_82d88278
// address: 0x82d88278
// body: available
// range: 0x82d88278-0x82d88553 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c2d9e0c0715e5deb072589a6ea52a63b3d1ce3264de0d0c915464dda454055d7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d88550 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/wdat_consumer_probe/seeds.tsv (sha256 16c75595c6bfaf4c3723f130c38ee5b7b8dd8901010318a03453ca921b74d457: 20 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 19 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d88278(undefined8 param_1,ulonglong param_2,undefined8 param_3)

{
  char cVar1;
  undefined4 uVar2;
  int *piVar3;
  ulonglong uVar4;
  undefined4 *puVar5;
  bool bVar6;
  undefined4 *puVar13;
  undefined4 uVar14;
  ulonglong uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  longlong lVar12;
  int iVar15;
  uint *puVar16;
  ulonglong uVar17;
  undefined1 *puVar18;
  ulonglong uVar19;
  ulonglong uVar20;
  int iVar21;
  longlong lVar22;
  undefined1 auStack_bc [4];
  undefined1 auStack_b8 [4];
  undefined4 local_b4;
  undefined2 local_b0;
  undefined1 uStack_a9;
  undefined1 local_a8 [5];
  undefined1 uStack_a3;
  undefined1 local_a2 [162];
  
  puVar13 = (undefined4 *)FUN_82efc8d0();
  if ((param_2 & 0xffffffff) != 0) {
    uVar14 = func_0x8279c6c8();
    func_0x8279d358(param_3);
    uVar7 = func_0x82e96fe8();
    uVar19 = 0;
    if ((uVar7 & 0xffffffff) != 0) {
      do {
        uVar8 = func_0x82e97040(uVar19);
        uVar9 = func_0x82e970c0();
        uVar20 = 0;
        if ((uVar9 & 0xffffffff) != 0) {
          do {
            uVar10 = func_0x82e97160(uVar8,uVar20);
            if ((uVar10 & 0xffffffff) != 0) {
              iVar21 = 0;
              uVar4 = param_2;
              if (0 < *(int *)param_2) {
                do {
                  puVar16 = (uint *)*(int *)(uVar4 + 0x20);
                  if (puVar16 == (uint *)0x0) {
                    uVar17 = func_0x82ef1268(auStack_bc,uVar4 + 0xc,0);
                  }
                  else {
                    uVar17 = (ulonglong)*puVar16;
                    uVar17 = uVar17 - ((uVar17 / 0x2400000) * 0x2400000 & 0xffc00000);
                  }
                  if ((uVar17 & 0xffffffff) == (uVar10 & 0xffffffff)) {
                    cVar1 = *(char *)((int)uVar4 + 0x1a);
                    bVar6 = false;
                    uVar17 = uVar4 + 4;
                    while( true ) {
                      if ((cVar1 == '?') ||
                         (puVar5 = (undefined4 *)uVar17,
                         *(short *)(puVar5 + 1) == *(short *)((int)puVar5 + 0x16)))
                      goto LAB_82d88410;
                      local_b4 = *puVar5;
                      local_b0 = *(undefined2 *)((int)puVar5 + 0x16);
                      uVar11 = FUN_82ef1738(DAT_83577768,&local_b4,param_2);
                      if ((uVar11 & 0xffffffff) == 0) goto LAB_82d88410;
                      puVar16 = *(uint **)((int)uVar11 + 0x1c);
                      if (puVar16 == (uint *)0x0) {
                        lVar12 = func_0x82ef1268(auStack_b8,uVar11 + 8,0);
                      }
                      else {
                        uVar17 = (ulonglong)*puVar16;
                        lVar12 = uVar17 - ((uVar17 / 0x2400000) * 0x2400000 & 0xffc00000);
                      }
                      iVar15 = func_0x82e97220(lVar12);
                      uVar17 = uVar11;
                      if (iVar15 == 0) break;
                      cVar1 = *(char *)((int)uVar11 + 0x16);
                    }
                    bVar6 = true;
LAB_82d88410:
                    uVar2 = *(undefined4 *)uVar17;
                    func_0x82ef1160(local_a8);
                    func_0x82ef1160(local_a2);
                    puVar18 = &uStack_a9;
                    lVar12 = uVar4 + 0x13;
                    lVar22 = 6;
                    do {
                      lVar12 = lVar12 + 1;
                      puVar18 = puVar18 + 1;
                      *puVar18 = *(undefined1 *)lVar12;
                      lVar22 = lVar22 + -1;
                    } while (lVar22 != 0);
                    if (bVar6) {
                      puVar18 = &uStack_a3;
                      lVar12 = uVar17 + 0xf;
                      lVar22 = 6;
                      do {
                        lVar12 = lVar12 + 1;
                        puVar18 = puVar18 + 1;
                        *puVar18 = *(undefined1 *)lVar12;
                        lVar22 = lVar22 + -1;
                      } while (lVar22 != 0);
                    }
                    piVar3 = *(int **)*puVar13;
                    if (piVar3 != (int *)0x0) {
                      for (puVar16 = (uint *)*piVar3; puVar16 != (uint *)0x0;
                          puVar16 = (uint *)puVar16[2]) {
                        if ((ulonglong)*puVar16 == (uVar8 & 0xffffffff)) goto LAB_82d8850c;
                      }
                      if (*piVar3 == 0) {
                        iVar15 = func_0x8279d3b0();
                        if (iVar15 == 0) {
                          puVar16 = (uint *)func_0x8279dd90(1,1);
                        }
                        else {
                          puVar16 = (uint *)func_0x8279cf88(0xc);
                        }
                        if (puVar16 == (uint *)0x0) {
                          puVar16 = (uint *)0x0;
                          *piVar3 = 0;
                        }
                        else {
                          func_0x82d84c60();
                          puVar16[2] = 0;
                          *piVar3 = (int)puVar16;
                        }
                      }
                      else {
                        puVar16 = (uint *)func_0x82d87f98(piVar3[1]);
                      }
                      if (puVar16 != (uint *)0x0) {
                        piVar3[1] = (int)puVar16;
                      }
                      *puVar16 = (uint)uVar8;
LAB_82d8850c:
                      func_0x82d881f0(puVar16,uVar2,local_a8);
                    }
                  }
                  iVar21 = iVar21 + 1;
                  uVar4 = uVar4 + 0x20;
                } while (iVar21 < *(int *)param_2);
              }
            }
            uVar20 = uVar20 + 1;
          } while ((uVar20 & 0xffffffff) < (uVar9 & 0xffffffff));
        }
        uVar19 = uVar19 + 1;
      } while ((uVar19 & 0xffffffff) < (uVar7 & 0xffffffff));
    }
    func_0x8279d358(uVar14);
  }
  FUN_82efc920();
  return;
}

