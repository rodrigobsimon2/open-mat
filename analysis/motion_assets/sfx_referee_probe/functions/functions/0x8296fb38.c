// rea decompile_all
// name: FUN_8296fb38
// address: 0x8296fb38
// body: available
// range: 0x8296fb38-0x8296ff2b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8296fb38(void)

{
  undefined4 *puVar1;
  int iVar4;
  ulonglong uVar2;
  undefined4 uVar5;
  char cVar7;
  undefined8 uVar3;
  int iVar6;
  undefined1 auStack_2a70 [10864];
  
  iVar4 = FUN_82efc908();
  iVar6 = *(int *)(iVar4 + 4);
  if (6 < iVar6 - 1U) goto LAB_8296fe78;
  if (iVar6 == 2) {
    iVar6 = func_0x82ee8f00(DAT_83574a00);
    if (iVar6 == 0) goto LAB_8296fe78;
    if (*(int *)(iVar4 + 0x10) != 0) {
      func_0x8279dfd0(*(int *)(iVar4 + 0x10),0);
    }
    uVar2 = (ulonglong)*(uint *)(iVar4 + 0x14);
    *(undefined4 *)(iVar4 + 0x10) = 0;
    if (uVar2 != 0) {
      func_0x828d5820(uVar2 + 0x2064);
      func_0x8279dfd0(uVar2,1);
    }
    *(undefined4 *)(iVar4 + 0x14) = 0;
    iVar6 = func_0x82ee9010(DAT_83574a00);
    if (iVar6 == 0) {
      uVar5 = 9;
    }
    else {
      uVar3 = func_0x82b31bd8();
      FUN_82b31be8(uVar3,0);
      uVar5 = 3;
    }
  }
  else {
    if (iVar6 == 3) {
      if (DAT_83450208 == 0) {
        func_0x8296f840();
      }
      uVar2 = func_0x82220188(0x204);
      if ((uVar2 & 0xffffffff) == 0) {
        uVar3 = 0;
      }
      else {
        uVar3 = func_0x82c98128(uVar2,0x280,0x168,0);
      }
      *(int *)(iVar4 + 0xc) = (int)uVar3;
      func_0x82c97e78(uVar3,1);
      func_0x82c975f8(*(undefined4 *)(iVar4 + 0xc),1);
      func_0x82c97a50(*(undefined4 *)(iVar4 + 0xc));
      func_0x82c97aa8(*(undefined4 *)(iVar4 + 0xc),1);
      func_0x82c97090(*(undefined4 *)(iVar4 + 0xc),0x280,0x168);
      func_0x82c97f50(*(undefined4 *)(iVar4 + 0xc),0x1e);
      func_0x82c978a8(*(undefined4 *)(iVar4 + 0xc),0xffffffff82101248,1);
      func_0x82c975d8(0x4079000000000000,0x4069000000000000,*(undefined4 *)(iVar4 + 0xc));
      func_0x82c975e8(*(undefined4 *)(iVar4 + 0xc),0x280,0x168);
      (**(code **)(**(int **)(iVar4 + 0xc) + 4))();
      *(undefined4 *)(iVar4 + 4) = 4;
      goto LAB_8296fe78;
    }
    if (iVar6 == 4) goto LAB_8296fe78;
    if (iVar6 == 5) {
      func_0x82c974c8(*(undefined4 *)(iVar4 + 0xc));
      uVar5 = 6;
    }
    else {
      if (iVar6 == 6) {
        iVar6 = func_0x82c97520(*(undefined4 *)(iVar4 + 0xc));
        if (iVar6 != 0) {
          (**(code **)(**(int **)(iVar4 + 0xc) + 8))();
          puVar1 = *(undefined4 **)(iVar4 + 0xc);
          if (puVar1 != (undefined4 *)0x0) {
            (**(code **)*puVar1)(puVar1,1);
          }
          *(undefined4 *)(iVar4 + 0xc) = 0;
          if (DAT_83450208 != 0) {
            func_0x8296f9d8();
          }
          FUN_827d66f0(*(undefined4 *)(DAT_833dfa84 + 0x48),0x600cc396);
          *(undefined4 *)(iVar4 + 4) = 7;
        }
        goto LAB_8296fe78;
      }
      if (iVar6 == 1) {
        if (DAT_83450208 == 0) {
          func_0x8296f840();
        }
        uVar2 = func_0x82220188(0x2330);
        if ((uVar2 & 0xffffffff) == 0) {
          uVar5 = 0;
        }
        else {
          func_0x8280e2f8(uVar2 + 0x2064);
          uVar5 = (undefined4)uVar2;
        }
        *(undefined4 *)(iVar4 + 0x14) = uVar5;
        uVar5 = func_0x8279df38(0x800000,0x10,0);
        *(undefined4 *)(iVar4 + 0x10) = uVar5;
        func_0x8296f8b0(auStack_2a70);
        func_0x8296fa30(auStack_2a70,DAT_83577458,*(undefined4 *)(iVar4 + 0x14),0xffffffff82101248,
                        *(undefined4 *)(iVar4 + 0x10),0x800000,*(undefined4 *)(iVar4 + 8));
        func_0x82ee9178(DAT_83574a00,0x27,auStack_2a70);
        *(undefined4 *)(iVar4 + 4) = 2;
        func_0x8296f918(auStack_2a70);
        goto LAB_8296fe78;
      }
      iVar6 = FUN_827d6650(0x600cc396);
      if ((iVar6 != 0) || (iVar6 = func_0x82b31bd8(), iVar6 == 0)) goto LAB_8296fe78;
      if ((DAT_83574a00 == 0) || (cVar7 = func_0x82ee8980(), cVar7 != '\x1f')) {
        func_0x82b31bd8();
        iVar6 = FUN_82b31e08();
        if (iVar6 != 0) goto LAB_8296fe78;
      }
      uVar3 = func_0x82b31bd8();
      FUN_82b31be8(uVar3,2);
      uVar5 = 8;
    }
  }
  *(undefined4 *)(iVar4 + 4) = uVar5;
LAB_8296fe78:
  if (*(int *)(iVar4 + 0x18) == 0) {
    iVar6 = func_0x823d6b38(DAT_83574a00);
    if (((iVar6 != 0) || (iVar6 = func_0x82ee8c78(DAT_83574a00), iVar6 != 0)) ||
       (iVar6 = func_0x82ee8910(DAT_83574a00), iVar6 != 0)) {
      *(undefined4 *)(iVar4 + 0x18) = 1;
      if ((*(int *)(iVar4 + 0xc) != 0) && (iVar6 = func_0x8295f2e8(), iVar6 == 0)) {
        func_0x82c97e78(*(undefined4 *)(iVar4 + 0xc),1);
      }
    }
  }
  else {
    iVar6 = func_0x823d6b38(DAT_83574a00);
    if (((iVar6 == 0) && (iVar6 = func_0x82ee8c78(DAT_83574a00), iVar6 == 0)) &&
       (iVar6 = func_0x82ee8910(DAT_83574a00), iVar6 == 0)) {
      *(undefined4 *)(iVar4 + 0x18) = 0;
    }
  }
  if (*(int *)(iVar4 + 0xc) != 0) {
    func_0x82c993a8();
  }
  return;
}

