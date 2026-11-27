// rea decompile_all
// name: FUN_82960950
// address: 0x82960950
// body: available
// range: 0x82960950-0x82960d73 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_82960950(void)

{
  char *pcVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  int *piVar5;
  int *piVar9;
  int iVar10;
  undefined8 uVar6;
  ulonglong uVar7;
  uint uVar11;
  int iVar12;
  undefined8 uVar8;
  int iVar13;
  undefined4 *puVar14;
  undefined4 *puVar15;
  char *pcVar16;
  uint uVar17;
  uint *puVar18;
  char **ppcVar19;
  longlong lVar20;
  char *local_f0;
  char *local_ec;
  char local_e0 [28];
  undefined4 uStack_c4;
  undefined1 local_c0 [32];
  undefined *local_a0;
  uint local_9c;
  undefined *local_98;
  undefined4 local_94;
  undefined *local_90;
  undefined4 local_8c;
  undefined *local_88;
  undefined4 local_84;
  undefined *local_80;
  undefined4 local_7c;
  undefined *local_78;
  undefined4 local_74;
  char *local_70;
  undefined4 local_6c;
  
  piVar9 = (int *)FUN_82efc8e8();
  piVar5 = DAT_834458f8;
  if ((DAT_834458f8 != (int *)0x0) && (iVar10 = func_0x8224be90(piVar9[0x36]), iVar10 != 0)) {
    if (piVar9[0x37] == 0) {
      uVar6 = func_0x8279c6c8();
      func_0x8279d358(0x1b);
      uVar7 = func_0x82220188(0x7c);
      if ((uVar7 & 0xffffffff) == 0) {
        iVar10 = 0;
      }
      else {
        iVar10 = func_0x8224ab48(uVar7,*(undefined4 *)piVar9[0x36]);
      }
      piVar9[0x37] = iVar10;
      local_9c = 0;
      local_a0 = &DAT_82100364;
      local_90 = &DAT_82100360;
      local_80 = &DAT_8210035c;
      local_70 = "";
      local_98 = &DAT_82100358;
      local_88 = &DAT_82100354;
      local_84 = 2;
      local_78 = &DAT_82100350;
      local_94 = 1;
      local_8c = 3;
      local_7c = 4;
      local_6c = 0xffffffff;
      local_74 = 8;
      iVar12 = 0;
      iVar10 = (**(code **)(*piVar5 + 0x24))(piVar5);
      if (iVar10 == 0) {
        local_f0 = "";
      }
      else {
        local_f0 = "_PR";
      }
      local_ec = "";
      uVar17 = 0;
      puVar18 = &local_9c;
      do {
        uVar3 = *puVar18;
        if ((uVar3 == 0xffffffff) || (uVar11 = func_0x82ecf450(), uVar3 == uVar11)) {
          uVar3 = puVar18[-1];
          uVar11 = 0;
          ppcVar19 = &local_f0;
          do {
            func_0x827a0878(local_e0,0x20,0xffffffff82100344,piVar9 + 0x22,uVar3,*ppcVar19);
            iVar10 = func_0x8224a4c8(*(undefined4 *)piVar9[0x36],local_e0);
            if ((-1 < iVar10) && (iVar12 = func_0x8224cc08(piVar9[0x37],local_e0), iVar12 != 0))
            goto LAB_82960b40;
            uVar11 = uVar11 + 1;
            ppcVar19 = ppcVar19 + 1;
          } while (uVar11 < 2);
          if (iVar12 != 0) break;
        }
        uVar17 = uVar17 + 1;
        puVar18 = puVar18 + 2;
      } while (uVar17 < 7);
LAB_82960b40:
      func_0x8279d358(uVar6);
    }
    if (piVar9[0x32] == 0) {
      if ((piVar9[0x37] != 0) && (iVar10 = func_0x8224bf30(), iVar10 == 0)) {
        return false;
      }
      iVar10 = func_0x8224a048(local_e0,piVar9[0x37],0);
      puVar14 = &uStack_c4;
      puVar15 = (undefined4 *)(iVar10 + -4);
      lVar20 = 8;
      do {
        puVar15 = puVar15 + 1;
        puVar14 = puVar14 + 1;
        *puVar14 = *puVar15;
        lVar20 = lVar20 + -1;
      } while (lVar20 != 0);
      uVar6 = func_0x8224ac40(piVar9[0x37],local_c0,0);
      iVar10 = FUN_827a4b28(uVar6,0,0,0);
      piVar9[0x32] = iVar10;
      if (piVar9[0x35] != 0) {
        (**(code **)(*piVar9 + 0xe0))(piVar9);
      }
    }
    iVar10 = func_0x8293c298(piVar9);
    piVar5 = DAT_834458f8;
    if (iVar10 != 0) {
      if ((piVar9[0x38] == 0) && (DAT_834458f8 != (int *)0x0)) {
        uVar6 = func_0x8279c6c8();
        func_0x8279d358(0x1b);
        uVar8 = (**(code **)(*piVar9 + 0xd4))(piVar9);
        piVar9[0x38] = (int)uVar8;
        func_0x82925090(uVar8,piVar9[0x32],piVar5[0x49]);
        iVar10 = 0;
        if (0 < piVar9[5]) {
          iVar12 = 0;
          do {
            iVar4 = *(int *)(iVar12 + piVar9[6]);
            if ((((iVar4 != 0) && (iVar13 = func_0x828f7fc8(iVar4), iVar13 != 0)) &&
                (iVar13 = *(int *)(iVar13 + 0x24), iVar13 != 0)) &&
               (pcVar16 = (char *)(iVar4 + 0x3c), pcVar16 != (char *)0x0)) {
              local_e0[0] = '\0';
              cVar2 = *pcVar16;
              pcVar1 = pcVar16;
              while (cVar2 != '\0') {
                if ((cVar2 == '/') || (cVar2 == '\\')) {
                  pcVar16 = pcVar1 + 1;
                }
                else if ((cVar2 == '.') && (pcVar16 < pcVar1)) {
                  func_0x8279ff18(local_e0,0x20,pcVar16,(int)pcVar1 - (int)pcVar16);
                  break;
                }
                pcVar1 = pcVar1 + 1;
                cVar2 = *pcVar1;
              }
              if ((local_e0[0] != '\0') &&
                 (uVar8 = func_0x829215a0(piVar9[0x38],local_e0), (int)uVar8 != -1)) {
                func_0x82921628(piVar9[0x38],uVar8,iVar13);
              }
            }
            iVar10 = iVar10 + 1;
            iVar12 = iVar12 + 4;
          } while (iVar10 < piVar9[5]);
        }
        func_0x829277c8(piVar9[0x38]);
        func_0x82922690(piVar9[0x38],0);
        func_0x829276f8(piVar9[0x38]);
        func_0x8279d358(uVar6);
      }
      if ((int *)piVar9[0x38] != (int *)0x0) {
        lVar20 = (**(code **)(*(int *)piVar9[0x38] + 4))();
        return lVar20 != 0;
      }
    }
  }
  return false;
}

