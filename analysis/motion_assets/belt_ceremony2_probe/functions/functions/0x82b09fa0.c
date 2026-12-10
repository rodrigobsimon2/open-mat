// rea decompile_all
// name: FUN_82b09fa0
// address: 0x82b09fa0
// body: available
// range: 0x82b09fa0-0x82b0a32f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 483c21d843dd155498350eb0826a0d05c36e34aae5a6758b5eff3a26644a012e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony2_probe/seeds.tsv (sha256 0b0963992cdfe8fc75d663fa3c615ef2ff00ccb3286691065c3ce2e20b72d812: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82b09fa0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  uint uVar8;
  char *pcVar9;
  undefined4 uVar10;
  undefined4 *puVar11;
  ushort uVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  short *psVar17;
  uint uVar18;
  int iVar19;
  undefined4 uVar20;
  undefined4 uVar21;
  undefined8 uVar22;
  char *local_110;
  undefined4 local_108 [6];
  undefined1 auStack_f0 [240];
  
  uVar22 = FUN_82efc8d0();
  iVar2 = (int)((ulonglong)uVar22 >> 0x20);
  iVar16 = iVar2 + 0xb0;
  iVar3 = func_0x82a77658(iVar16);
  iVar4 = func_0x82302e28(*(undefined4 *)(DAT_8335d4a0 + 0x18));
  uVar12 = (ushort)*(undefined4 *)(iVar4 + 0x20);
  iVar13 = 0;
  if (uVar12 == 0) {
    iVar13 = 6;
  }
  else if ((uVar12 == 1) || (uVar12 < 3)) {
    iVar13 = 7;
  }
  iVar14 = *(int *)(iVar4 + 4);
  iVar4 = 7;
  if (iVar13 == (iVar13 >> 1) * 2) {
    iVar4 = iVar13;
  }
  uVar5 = func_0x828fede0(iVar16);
  uVar6 = func_0x828fedd8(iVar16);
  func_0x82968c68(iVar2,uVar6,uVar5,iVar13,iVar4,6,(int)uVar22,param_3);
  iVar4 = 0;
  if (iVar13 != 0) {
    iVar15 = 0;
    local_110 = "WeightBoutSTR";
    psVar17 = (short *)(iVar14 + 6);
    do {
      iVar7 = func_0x82969588(iVar2,iVar4);
      iVar19 = iVar7 + -4;
      if (iVar7 == 0) {
        iVar19 = 0;
      }
      uVar18 = 0;
      uVar5 = 0xffffffff;
      iVar7 = 0;
      do {
        uVar10 = 0xffffffff;
        puVar11 = *(undefined4 **)(iVar7 + *(int *)(iVar19 + 0x54));
        uVar20 = puVar11[1];
        uVar21 = *puVar11;
        uVar6 = uRam00000058;
        if (uVar18 < 6) {
          uVar6 = uVar20;
          if (uVar18 == 1) {
            sVar1 = *psVar17;
            if (((sVar1 == 1) || (sVar1 == 2)) || (pcVar9 = local_110, sVar1 == 3)) {
              pcVar9 = "WeightChampionSTR";
            }
            iVar7 = func_0x828fedb8(iVar16,pcVar9,0xffffffff);
            iVar7 = func_0x82969588(*(undefined4 *)(iVar7 * 4 + *(int *)(iVar3 + 0x10)),psVar17[-3])
            ;
            if (*(int *)(iVar7 + 0x20) < 1) {
              uVar10 = 0;
            }
            else {
              uVar10 = *(undefined4 *)(iVar7 + 0x24);
            }
            uVar10 = func_0x828ff010(iVar2,uVar10);
            func_0x827a0a78(uVar20,uVar21,uVar10);
            if (1 < *(int *)(iVar19 + 0x24)) {
              *(undefined4 *)(*(int *)(iVar19 + 0x28) + 0xcc) = uVar20;
              uVar6 = uRam00000058;
            }
          }
          else if (uVar18 == 2) {
            func_0x828ff330(iVar2,(int)psVar17[-2],2,uVar20,uVar21);
            if (2 < *(int *)(iVar19 + 0x24)) {
              *(undefined4 *)(*(int *)(iVar19 + 0x28) + 0x140) = uVar20;
              uVar6 = uRam00000058;
            }
          }
          else if (uVar18 == 3) {
            func_0x828ff330(iVar2,(int)psVar17[-1],2,uVar20,uVar21);
            if (3 < *(int *)(iVar19 + 0x24)) {
              *(undefined4 *)(*(int *)(iVar19 + 0x28) + 0x1b4) = uVar20;
              uVar6 = uRam00000058;
            }
          }
          else {
            if (uVar18 == 4) {
              local_108[0] = 0;
              local_108[1] = 1;
              local_108[2] = 2;
              uVar8 = func_0x827a87d0();
              uVar10 = local_108[uVar8 % 3];
              uVar5 = uVar10;
            }
            else if (uVar18 == 0) {
              iVar7 = func_0x828fedb8(iVar16,"MatchTypeSTR");
              iVar7 = func_0x82969588(*(undefined4 *)(iVar7 * 4 + *(int *)(iVar3 + 0x10)),
                                      (int)*(char *)(psVar17 + 3));
              if (*(int *)(iVar7 + 0x20) < 1) {
                uVar10 = 0;
              }
              else {
                uVar10 = *(undefined4 *)(iVar7 + 0x24);
              }
              uVar10 = func_0x828ff010(iVar2,uVar10);
              func_0x827a0a78(uVar20,uVar21,uVar10);
              if (0 < *(int *)(iVar19 + 0x24)) {
                *(undefined4 *)(*(int *)(iVar19 + 0x28) + 0x58) = uVar20;
                uVar6 = uRam00000058;
              }
              goto LAB_82b0a300;
            }
            if (uVar18 == 5) {
              uVar10 = func_0x82af5c08(iVar2,uVar5);
            }
            func_0x82900e20(iVar2,(int)*(short *)((iVar15 + uVar18 + -3) * 2 + iVar14),uVar10,
                            auStack_f0,0x4e);
            func_0x829687c8(iVar2,auStack_f0,iVar4,uVar18);
            uVar6 = uRam00000058;
          }
        }
LAB_82b0a300:
        uRam00000058 = uVar6;
        uVar18 = uVar18 + 1;
        iVar7 = uVar18 * 4;
      } while ((int)uVar18 < 6);
      iVar4 = iVar4 + 1;
      psVar17 = psVar17 + 8;
      iVar15 = iVar15 + 8;
    } while (iVar4 < iVar13);
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

