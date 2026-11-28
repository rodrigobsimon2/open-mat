// rea decompile_all
// name: FUN_82a10928
// address: 0x82a10928
// body: available
// range: 0x82a10928-0x82a10b7f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: a96dd742fea14ec12719f593355c3e8ce0c53eb8f6604db7b57c2c046421a4ee
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_tec_probe/seeds.tsv (sha256 6349034c551bbdfa6bde9ee37bdb753d7fa07d6ffd2be5948f93ab41582b718a: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82a10928(void)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  int *piVar5;
  undefined8 uVar4;
  int iVar6;
  int iVar7;
  undefined4 *puVar8;
  ulonglong uVar9;
  int *piVar10;
  int iVar11;
  int *piVar12;
  short *psVar13;
  longlong lVar14;
  uint local_100 [12];
  uint local_d0 [12];
  int local_a0 [11];
  undefined4 uStack_74;
  undefined1 local_70 [112];
  
  piVar5 = (int *)FUN_82efc900();
  if (piVar5[0x103] != 0) {
    uVar4 = func_0x82a98278(piVar5,0xffffffff821033d4);
    func_0x82921030(uVar4,0);
    uVar4 = func_0x829741b0();
    iVar6 = func_0x82927940(piVar5[0x103],uVar4);
    uVar3 = DAT_8344a8ac;
    if (iVar6 != 0) {
      func_0x82b29b88(DAT_8344a8ac,4);
      func_0x82b29c10(uVar3,0x6e772a59);
      func_0x827a4850(local_a0,0x2c);
      func_0x827a4850(local_d0,0x2c);
      func_0x827a4850(local_100,0x2c);
      iVar11 = 0;
      if (0 < *(int *)(iVar6 + 4)) {
        psVar13 = (short *)(iVar6 + 0x108);
        do {
          iVar7 = func_0x82ef45b8(DAT_83577bac,psVar13[-0x80]);
          if ((iVar7 != 0) && (*(char *)(iVar7 + 0x29) != '\0')) {
            uVar9 = (longlong)*(short *)(iVar7 + 0x22) - 1;
            if (-1 < (longlong)uVar9) {
              iVar7 = (int)((uVar9 & 0x3fffffff) << 2);
              *(int *)((int)local_d0 + iVar7) = (int)*psVar13 + *(int *)((int)local_d0 + iVar7);
              *(int *)((int)local_100 + iVar7) = *(int *)((int)local_100 + iVar7) + 1;
            }
          }
          iVar11 = iVar11 + 1;
          psVar13 = psVar13 + 1;
        } while (iVar11 < *(int *)(iVar6 + 4));
      }
      piVar10 = piVar5 + 0x504;
      func_0x827a4850(piVar10,0xb0);
      iVar6 = 0;
      piVar12 = piVar10;
      do {
        uVar1 = *(uint *)((int)local_100 + iVar6);
        if (0 < (int)uVar1) {
          trapWord(6,(ulonglong)uVar1,0);
          uVar2 = *(uint *)((int)local_d0 + iVar6);
          *(int *)((int)local_a0 + iVar6) = (int)uVar2 / (int)uVar1;
          trapWord(5,(ulonglong)uVar1 &
                     ~((((ulonglong)uVar2 & 0x7fffffff) << 1 | (ulonglong)(uVar2 >> 0x1f)) - 1),
                   0xffff);
        }
        func_0x8230f170(piVar12,8,0xffffffff821176b8,*(undefined4 *)((int)local_a0 + iVar6));
        iVar6 = iVar6 + 4;
        piVar12 = piVar12 + 4;
      } while (iVar6 < 0x2c);
      uVar4 = func_0x82921838(piVar5,0xffffffff821176a8);
      uVar4 = func_0x829218c0(piVar5,uVar4);
      func_0x827a4850(local_70,0x2c);
      puVar8 = &uStack_74;
      lVar14 = 0xb;
      do {
        puVar8 = puVar8 + 1;
        *puVar8 = piVar10;
        piVar10 = piVar10 + 4;
        lVar14 = lVar14 + -1;
      } while (lVar14 != 0);
      func_0x8296a918(uVar4);
      (**(code **)(*piVar5 + 0xd8))(piVar5,uVar4,0xb,0xb,local_70,0);
      iVar6 = func_0x828fa750();
      if ((iVar6 != 0) && (*(int *)(iVar6 + 0xc4) == 2)) {
        iVar6 = piVar5[99];
        *(undefined4 *)(iVar6 + 0x6328) = 0;
        *(undefined4 *)(iVar6 + 0x6324) = 0;
        FUN_82a10440(piVar5,0);
      }
    }
  }
  return;
}

