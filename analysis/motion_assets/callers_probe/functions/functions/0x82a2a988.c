// rea decompile_all
// name: FUN_82a2a988
// address: 0x82a2a988
// body: available
// range: 0x82a2a988-0x82a2ad3b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82a2a988(void)

{
  uint uVar1;
  int *piVar5;
  undefined8 uVar2;
  int iVar6;
  ulonglong uVar3;
  undefined8 uVar4;
  int iVar7;
  int iVar8;
  undefined4 *puVar9;
  undefined4 uVar10;
  undefined4 *puVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  longlong lVar15;
  undefined4 uStack_d4;
  undefined1 local_d0 [32];
  undefined1 auStack_b0 [176];
  
  piVar5 = (int *)FUN_82efc8e8();
  uVar2 = func_0x8279c6c8();
  func_0x8279d358(0x1b);
  iVar6 = func_0x8224be90(piVar5[0x26]);
  if (iVar6 != 0) {
    if (piVar5[0x27] == 0) {
      uVar3 = func_0x82220188(0x7c);
      if ((uVar3 & 0xffffffff) == 0) {
        uVar4 = 0;
      }
      else {
        uVar4 = func_0x8224ab48(uVar3,*(undefined4 *)piVar5[0x26]);
      }
      piVar5[0x27] = (int)uVar4;
      func_0x8224cc08(uVar4,piVar5 + 0x29);
    }
    if ((piVar5[0x24] == 0) && (iVar6 = func_0x8224bf30(piVar5[0x27]), iVar6 != 0)) {
      iVar6 = func_0x8224a048(auStack_b0,piVar5[0x27],0);
      puVar11 = &uStack_d4;
      puVar9 = (undefined4 *)(iVar6 + -4);
      lVar15 = 8;
      do {
        puVar9 = puVar9 + 1;
        puVar11 = puVar11 + 1;
        *puVar11 = *puVar9;
        lVar15 = lVar15 + -1;
      } while (lVar15 != 0);
      uVar4 = func_0x8224ac40(piVar5[0x27],local_d0,0);
      iVar6 = FUN_827a4b28(uVar4,0,0,0);
      piVar5[0x24] = iVar6;
      iVar6 = DAT_834458f8;
      iVar7 = func_0x828efbc0(DAT_834458f8,piVar5[1]);
      iVar7 = func_0x828efbd8(iVar6,*(undefined4 *)(iVar7 + 8));
      if ((iVar7 == 0) || (piVar5[0x24] == 0)) goto LAB_82a2a9bc;
      uVar1 = *(uint *)(piVar5[0x24] + 0x18);
      piVar5[5] = uVar1;
      if (uVar1 != 0) {
        lVar15 = ((ulonglong)uVar1 & 0x3fffffff) << 2;
        if (0x3fffffff < uVar1) {
          lVar15 = -1;
        }
        uVar4 = func_0x827a9df0(lVar15);
        piVar5[6] = (int)uVar4;
        FUN_82efca20(uVar4,0,piVar5[5] << 2);
        lVar15 = 0;
        iVar12 = 0;
        if (0 < piVar5[5]) {
          iVar13 = 0;
          iVar14 = 0;
          do {
            iVar8 = *(int *)(*(int *)(piVar5[0x24] + 0x1c) + iVar14);
            if ((iVar8 != 0) && (iVar8 = func_0x82248750(iVar8,0xffffffff820020fe), iVar8 != 0)) {
              puVar9 = (undefined4 *)func_0x828efbf0(iVar6,*(undefined4 *)(iVar7 + 4 + iVar14));
              iVar8 = func_0x82248750((int)puVar9 + 6,0xffffffff820020fe);
              if (iVar8 != 0) {
                uVar10 = (**(code **)(*piVar5 + 0x98))
                                   (piVar5,lVar15,*puVar9,*(undefined2 *)(puVar9 + 1));
                *(undefined4 *)(iVar13 + piVar5[6]) = uVar10;
                if (*(int *)(iVar13 + piVar5[6]) != 0) {
                  func_0x827a0878(auStack_b0,0x40,0xffffffff820fceb0,
                                  *(undefined4 *)(*(int *)(piVar5[0x24] + 0x1c) + iVar14));
                  (**(code **)(**(int **)(iVar13 + piVar5[6]) + 0x18))
                            (*(int **)(iVar13 + piVar5[6]),auStack_b0);
                }
                lVar15 = lVar15 + 1;
                iVar13 = iVar13 + 4;
              }
            }
            iVar12 = iVar12 + 1;
            iVar14 = iVar14 + 4;
          } while (iVar12 < piVar5[5]);
        }
      }
    }
    if ((piVar5[0x24] != 0) && (iVar7 = func_0x8293c298(piVar5), iVar6 = DAT_834458f8, iVar7 != 0))
    {
      if (piVar5[0x25] == 0) {
        iVar7 = func_0x82220188(0x18c);
        if (iVar7 == 0) {
          uVar4 = 0;
        }
        else {
          uVar4 = func_0x8295eb20();
        }
        piVar5[0x25] = (int)uVar4;
        func_0x82925090(uVar4,piVar5[0x24],*(undefined4 *)(iVar6 + 0x124));
        lVar15 = 0;
        if (0 < piVar5[5]) {
          iVar6 = 0;
          do {
            if (((*(int *)(iVar6 + piVar5[6]) != 0) && (iVar7 = func_0x828f7fc8(), iVar7 != 0)) &&
               (*(int *)(iVar7 + 0x24) != 0)) {
              func_0x82921628(piVar5[0x25],lVar15);
            }
            lVar15 = lVar15 + 1;
            iVar6 = iVar6 + 4;
          } while ((int)lVar15 < piVar5[5]);
        }
        func_0x829277c8(piVar5[0x25]);
        func_0x82922690(piVar5[0x25],0);
        func_0x829276f8(piVar5[0x25]);
      }
      if (piVar5[0x39] != 0) {
        iVar6 = func_0x82a2a910();
        if (iVar6 == 0) goto LAB_82a2a9bc;
        if (piVar5[0x3a] != 0) {
          func_0x82a29d18(piVar5[0x39]);
          piVar5[0x3a] = 0;
        }
        iVar6 = func_0x82a2a3f8(piVar5[0x39]);
        if (iVar6 == 0) goto LAB_82a2a9bc;
      }
      iVar6 = (**(code **)(*(int *)piVar5[0x25] + 4))();
      if (iVar6 != 0) {
        func_0x8279d358(uVar2);
        return 1;
      }
    }
  }
LAB_82a2a9bc:
  func_0x8279d358(uVar2);
  return 0;
}

