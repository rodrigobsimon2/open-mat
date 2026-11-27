// rea decompile_all
// name: FUN_82977e70
// address: 0x82977e70
// body: available
// range: 0x82977e70-0x829782cf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_82977e70(void)

{
  char *pcVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  int *piVar8;
  char cVar13;
  char cVar14;
  int iVar9;
  undefined8 uVar5;
  ulonglong uVar6;
  uint uVar10;
  int iVar11;
  undefined8 uVar7;
  int iVar12;
  undefined4 *puVar15;
  undefined4 *puVar16;
  char *pcVar17;
  uint uVar18;
  uint *puVar19;
  char **ppcVar20;
  longlong lVar21;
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
  
  piVar8 = (int *)FUN_82efc8e8();
  piVar4 = DAT_834458f8;
  if ((DAT_83574a00 != 0) && (DAT_834458f8 != (int *)0x0)) {
    cVar13 = func_0x82ee8980();
    cVar14 = func_0x828eb930(piVar8[1]);
    if (cVar13 != cVar14) {
      return false;
    }
    if (piVar4[0x1b] != 4) {
      return false;
    }
  }
  iVar9 = func_0x8224be90(piVar8[0x36]);
  if (iVar9 != 0) {
    if (piVar8[0x37] == 0) {
      uVar5 = func_0x8279c6c8();
      func_0x8279d358(0x1b);
      uVar6 = func_0x82220188(0x7c);
      if ((uVar6 & 0xffffffff) == 0) {
        iVar9 = 0;
      }
      else {
        iVar9 = func_0x8224ab48(uVar6,*(undefined4 *)piVar8[0x36]);
      }
      piVar8[0x37] = iVar9;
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
      iVar11 = 0;
      iVar9 = (**(code **)(*piVar4 + 0x24))(piVar4);
      if (iVar9 == 0) {
        local_f0 = "";
      }
      else {
        local_f0 = "_PR";
      }
      local_ec = "";
      uVar18 = 0;
      puVar19 = &local_9c;
      do {
        uVar2 = *puVar19;
        if ((uVar2 == 0xffffffff) || (uVar10 = func_0x82ecf450(), uVar2 == uVar10)) {
          uVar2 = puVar19[-1];
          uVar10 = 0;
          ppcVar20 = &local_f0;
          do {
            func_0x827a0878(local_e0,0x20,0xffffffff82100344,piVar8 + 0x22,uVar2,*ppcVar20);
            iVar9 = func_0x8224a4c8(*(undefined4 *)piVar8[0x36],local_e0);
            if ((-1 < iVar9) && (iVar11 = func_0x8224cc08(piVar8[0x37],local_e0), iVar11 != 0))
            goto LAB_8297809c;
            uVar10 = uVar10 + 1;
            ppcVar20 = ppcVar20 + 1;
          } while (uVar10 < 2);
          if (iVar11 != 0) break;
        }
        uVar18 = uVar18 + 1;
        puVar19 = puVar19 + 2;
      } while (uVar18 < 7);
LAB_8297809c:
      func_0x8279d358(uVar5);
    }
    if (piVar8[0x32] == 0) {
      if ((piVar8[0x37] != 0) && (iVar9 = func_0x8224bf30(), iVar9 == 0)) {
        return false;
      }
      iVar9 = func_0x8224a048(local_e0,piVar8[0x37],0);
      puVar15 = &uStack_c4;
      puVar16 = (undefined4 *)(iVar9 + -4);
      lVar21 = 8;
      do {
        puVar16 = puVar16 + 1;
        puVar15 = puVar15 + 1;
        *puVar15 = *puVar16;
        lVar21 = lVar21 + -1;
      } while (lVar21 != 0);
      uVar5 = func_0x8224ac40(piVar8[0x37],local_c0,0);
      iVar9 = FUN_827a4b28(uVar5,0,0,0);
      piVar8[0x32] = iVar9;
      if (piVar8[0x35] != 0) {
        (**(code **)(*piVar8 + 0xe0))(piVar8);
      }
    }
    iVar9 = func_0x8293c298(piVar8);
    piVar4 = DAT_834458f8;
    if (iVar9 != 0) {
      if ((piVar8[0x38] == 0) && (DAT_834458f8 != (int *)0x0)) {
        uVar5 = func_0x8279c6c8();
        func_0x8279d358(0x1b);
        uVar7 = (**(code **)(*piVar8 + 0xd4))(piVar8);
        piVar8[0x38] = (int)uVar7;
        func_0x82925090(uVar7,piVar8[0x32],piVar4[0x49]);
        iVar9 = 0;
        if (0 < piVar8[5]) {
          iVar11 = 0;
          do {
            iVar3 = *(int *)(iVar11 + piVar8[6]);
            if ((((iVar3 != 0) && (iVar12 = func_0x828f7fc8(iVar3), iVar12 != 0)) &&
                (iVar12 = *(int *)(iVar12 + 0x24), iVar12 != 0)) &&
               (pcVar17 = (char *)(iVar3 + 0x3c), pcVar17 != (char *)0x0)) {
              local_e0[0] = '\0';
              cVar13 = *pcVar17;
              pcVar1 = pcVar17;
              while (cVar13 != '\0') {
                if ((cVar13 == '/') || (cVar13 == '\\')) {
                  pcVar17 = pcVar1 + 1;
                }
                else if ((cVar13 == '.') && (pcVar17 < pcVar1)) {
                  func_0x8279ff18(local_e0,0x20,pcVar17,(int)pcVar1 - (int)pcVar17);
                  break;
                }
                pcVar1 = pcVar1 + 1;
                cVar13 = *pcVar1;
              }
              if ((local_e0[0] != '\0') &&
                 (uVar7 = func_0x829215a0(piVar8[0x38],local_e0), (int)uVar7 != -1)) {
                func_0x82921628(piVar8[0x38],uVar7,iVar12);
              }
            }
            iVar9 = iVar9 + 1;
            iVar11 = iVar11 + 4;
          } while (iVar9 < piVar8[5]);
        }
        func_0x829277c8(piVar8[0x38]);
        func_0x82922690(piVar8[0x38],0);
        func_0x829276f8(piVar8[0x38]);
        func_0x8279d358(uVar5);
      }
      if ((int *)piVar8[0x38] != (int *)0x0) {
        lVar21 = (**(code **)(*(int *)piVar8[0x38] + 4))();
        return lVar21 != 0;
      }
    }
  }
  return false;
}

