// rea decompile_all
// name: FUN_82b721c0
// address: 0x82b721c0
// body: available
// range: 0x82b721c0-0x82b7258f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b721c0(void)

{
  char cVar1;
  short sVar2;
  char *pcVar3;
  int *piVar4;
  int iVar6;
  undefined8 uVar5;
  bool bVar7;
  int iVar8;
  undefined4 uVar9;
  int iVar10;
  undefined4 *puVar12;
  longlong lVar11;
  int iVar13;
  int *piVar14;
  
  iVar6 = FUN_82efc8f4();
  if (*(int *)(iVar6 + 0x17c) != 0) {
    if (*(uint *)(DAT_833c80b4 + 0x18) < 4) {
      uVar9 = 0;
    }
    else {
      uVar9 = *(undefined4 *)(*(int *)(DAT_833c80b4 + 0x1c) + 0xc);
    }
    iVar13 = (*(int *)(iVar6 + 0x43938) + 0x10e49) * 4;
    uVar5 = func_0x8273aed0(DAT_833b98b8,0);
    func_0x82c49628(*(undefined4 *)(iVar13 + iVar6),uVar5);
    uVar5 = func_0x8273aed0(DAT_833b98b8,0);
    func_0x82c49af0(*(undefined4 *)(iVar13 + iVar6),uVar5);
    iVar10 = 0;
    if (0 < *(int *)(iVar6 + 0x1664)) {
      puVar12 = (undefined4 *)(iVar6 + 0x166c);
      do {
        pcVar3 = (char *)*puVar12;
        bVar7 = false;
        sVar2 = *(short *)(pcVar3 + 0x94);
        if (pcVar3[5] == '\0') {
          iVar8 = *(int *)(*(int *)(iVar13 + iVar6) + 0x90);
          if ((iVar8 != 0) &&
             ((*(uint *)(((int)sVar2 >> 5) * 4 + iVar8) >> ((int)sVar2 & 0x1fU) & 1) != 0)) {
            bVar7 = true;
          }
          iVar8 = *(int *)(*(int *)(iVar13 + iVar6) + 0x8c);
          if (((iVar8 != 0) &&
              ((*(uint *)(((int)sVar2 >> 5) * 4 + iVar8) >> ((int)sVar2 & 0x1fU) & 1) != 0)) ||
             (bVar7)) {
            cVar1 = *pcVar3;
            if ((-1 < cVar1) && (cVar1 < '\x14')) {
              if (pcVar3[1] == '\0') {
                iVar8 = cVar1 + 0xd92a;
              }
              else {
                iVar8 = cVar1 + 0xd93e;
              }
              iVar8 = *(int *)(iVar8 * 4 + iVar6);
              if (iVar8 != 0) {
                func_0x82d58ee0(iVar8,*(undefined4 *)(pcVar3 + 0x20),*(undefined4 *)(pcVar3 + 0x20),
                                pcVar3[2]);
              }
            }
          }
        }
        iVar10 = iVar10 + 1;
        puVar12 = puVar12 + 0xc;
      } while (iVar10 < *(int *)(iVar6 + 0x1664));
    }
    lVar11 = 0x14;
    piVar14 = (int *)(iVar6 + 0x364f8);
    do {
      piVar4 = (int *)piVar14[-0x14];
      if (piVar4 != (int *)0x0) {
        (**(code **)(*piVar4 + 0xa8))(piVar4,uVar9);
      }
      piVar4 = (int *)*piVar14;
      if (piVar4 != (int *)0x0) {
        (**(code **)(*piVar4 + 0xa8))(piVar4,uVar9);
      }
      lVar11 = lVar11 + -1;
      piVar14 = piVar14 + 1;
    } while (lVar11 != 0);
    iVar13 = (*(int *)(iVar6 + 0x43938) + 0x10e4b) * 4;
    uVar5 = func_0x8273aed0(DAT_833b98b8,0);
    func_0x82c49628(*(undefined4 *)(iVar13 + iVar6),uVar5);
    uVar5 = func_0x8273aed0(DAT_833b98b8,0);
    func_0x82c49af0(*(undefined4 *)(iVar13 + iVar6),uVar5);
    iVar10 = 0;
    if (0 < *(int *)(iVar6 + 0x31be8)) {
      piVar14 = (int *)(iVar6 + 0x31c2c);
      do {
        pcVar3 = (char *)piVar14[-0xf];
        if (*(int *)((*piVar14 + 0xd854) * 4 + iVar6) != 0) {
          sVar2 = *(short *)(pcVar3 + 0x94);
          bVar7 = false;
          if (pcVar3[5] == '\0') {
            iVar8 = *(int *)(*(int *)(iVar13 + iVar6) + 0x90);
            if ((iVar8 != 0) &&
               ((*(uint *)(((int)sVar2 >> 5) * 4 + iVar8) >> ((int)sVar2 & 0x1fU) & 1) != 0)) {
              bVar7 = true;
            }
            iVar8 = *(int *)(*(int *)(iVar13 + iVar6) + 0x8c);
            if (((iVar8 != 0) &&
                ((*(uint *)(((int)sVar2 >> 5) * 4 + iVar8) >> ((int)sVar2 & 0x1fU) & 1) != 0)) ||
               (bVar7)) {
              cVar1 = *pcVar3;
              if ((-1 < cVar1) && (cVar1 < '\x14')) {
                if (pcVar3[1] == '\0') {
                  iVar8 = cVar1 + 0xd98f;
                }
                else {
                  iVar8 = cVar1 + 0xd9a3;
                }
                iVar8 = *(int *)(iVar8 * 4 + iVar6);
                if (iVar8 != 0) {
                  func_0x82d58ee0(iVar8,*(undefined4 *)(pcVar3 + 0x20),
                                  *(undefined4 *)(pcVar3 + 0x20),pcVar3[2]);
                }
              }
            }
          }
        }
        iVar10 = iVar10 + 1;
        piVar14 = piVar14 + 0x11;
      } while (iVar10 < *(int *)(iVar6 + 0x31be8));
    }
    lVar11 = 0x14;
    piVar14 = (int *)(iVar6 + 0x3668c);
    do {
      piVar4 = (int *)piVar14[-0x14];
      if (piVar4 != (int *)0x0) {
        (**(code **)(*piVar4 + 0xa8))(piVar4,uVar9);
      }
      piVar4 = (int *)*piVar14;
      if (piVar4 != (int *)0x0) {
        (**(code **)(*piVar4 + 0xa8))(piVar4,uVar9);
      }
      lVar11 = lVar11 + -1;
      piVar14 = piVar14 + 1;
    } while (lVar11 != 0);
  }
  return;
}

