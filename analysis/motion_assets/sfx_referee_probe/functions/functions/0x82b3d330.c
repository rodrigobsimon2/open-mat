// rea decompile_all
// name: FUN_82b3d330
// address: 0x82b3d330
// body: available
// range: 0x82b3d330-0x82b3d4b3 inclusive
// range: 0x82b3d4f4-0x82b3d86b inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b3d330(void)

{
  longlong lVar1;
  int iVar5;
  ulonglong uVar2;
  ulonglong uVar3;
  undefined8 uVar4;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  undefined8 uVar10;
  longlong lVar11;
  
  lVar1 = FUN_82efc8ec();
  lVar11 = lVar1 + 0x80;
  func_0x82cce190(lVar11,0x28,0);
  if (DAT_83574a08 != 0) {
    if (DAT_83574964 == 0) {
      if ((((DAT_83574928 != 9) && (DAT_83574928 != 8)) && (*(int *)(DAT_83574a08 + 0x3a48) == 0))
         && (uVar4 = func_0x82b7ef98(), 0 < (int)uVar4)) {
        uVar3 = 0;
        uVar2 = 0;
        uVar6 = func_0x82b7efe8(DAT_83574a08);
        func_0x82cce148(lVar11,0,uVar6);
        uVar7 = func_0x82cce0c8(lVar11,1);
        if (uVar7 != uVar6) {
          if (uVar6 < 0x4c) {
            if (uVar6 == 0x4b) {
              uVar3 = 0xffffffffb287b8b9;
            }
            else if (uVar6 < 0x1a) {
              if (uVar6 == 0x19) {
                uVar3 = 0xffffffffaf87b3e6;
              }
              else {
                switch(uVar6 - 5) {
                case 0:
                  uVar3 = 0xffffffffb187b6cc;
                  break;
                case 5:
                  iVar5 = func_0x82b7b860(DAT_83574a08);
                  if (iVar5 == 0) {
                    uVar3 = 0xffffffffb087b556;
                    FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffffda7b0b7d,3);
                  }
                  break;
                case 10:
                  uVar3 = 0xffffffffb087b553;
                  break;
                case 0xf:
                  uVar3 = 0xffffffffaf87b3e3;
                }
              }
            }
            else if (uVar6 < 0x2e) {
              if (uVar6 == 0x2d) {
                uVar3 = 0xffffffffb587bd70;
              }
              else if (uVar6 == 0x1e) {
                uVar3 = 0xffffffffae87b270;
              }
              else if (uVar6 == 0x28) {
                uVar3 = 0xffffffffb587bd75;
              }
            }
            else if (uVar6 == 0x3c) {
              uVar3 = 0xffffffffb387ba2f;
              uVar2 = 0xffffffffa09a8583;
            }
          }
          else if (uVar6 < 0xb5) {
            if (uVar6 == 0xb4) {
              uVar3 = 0xffffffffb3857bb8;
              uVar2 = 0xffffffffa09a8581;
            }
            else if (uVar6 < 0x79) {
              if (uVar6 == 0x78) {
                uVar3 = 0xffffffffad857226;
              }
              else if (uVar6 == 0x5a) {
                uVar3 = 0xffffffffb887c1ce;
              }
              else if (uVar6 == 0x69) {
                uVar3 = 0xffffffffab856ec5;
              }
            }
            else if (uVar6 == 0x96) {
              uVar3 = 0xffffffffb08576ff;
            }
          }
          else if (uVar6 == 0xd2) {
            uVar3 = 0x3c8d0ec8;
          }
          else if (uVar6 == 0xf0) {
            uVar3 = 0x418d16e7;
          }
          else if (uVar6 == 300) {
            uVar2 = 0xffffffffa09a8587;
          }
          func_0x82cce148(lVar11,1,uVar6);
          if ((uVar3 & 0xffffffff) != 0) {
            iVar5 = func_0x82cce0f8(lVar11,0x12);
            iVar8 = func_0x82cce0f8(lVar11,0);
            iVar9 = func_0x82cce0f8(lVar11,0x13);
            if (((iVar5 == 0) && (iVar5 = func_0x82b7b860(DAT_83574a08), iVar5 == 0)) &&
               ((iVar8 == 0 && (iVar9 == 0)))) {
              FUN_827d6f10(*(undefined4 *)(DAT_833dfa84 + 0x48),0xba,uVar3);
              if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
                FUN_827d6f10(*(undefined4 *)(DAT_833dfa84 + 0x48),0x6d,uVar2);
                uVar10 = 0xffffffffef3d28e2;
              }
              else {
                uVar10 = 0x3940cac1;
              }
              FUN_827d7440(*(undefined4 *)(DAT_833dfa84 + 0x48),uVar10,0);
              func_0x82c36530(lVar1 + 0x214,0x7245cbcc,0);
            }
          }
          if ((((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) && ((uVar2 & 0xffffffff) != 0)
              ) && ((iVar5 = func_0x82b7b860(DAT_83574a08), iVar5 == 0 &&
                    (*(int *)(DAT_83574a08 + 0x3d10) == -1)))) {
            FUN_827d6f10(*(undefined4 *)(DAT_833dfa84 + 0x48),0x6d,uVar2);
            func_0x827d7700(*(undefined4 *)(DAT_833dfa84 + 0x48),0x202b0887,0,3);
            FUN_82efca20(lVar1 + 0x31c,0,0x58);
          }
        }
        iVar5 = func_0x82b7b860(DAT_83574a08);
        if (((iVar5 == 0) && (*(int *)(DAT_83574a08 + 0x3d10) == -1)) &&
           (iVar5 = func_0x8234ba28(), iVar5 == 0)) {
          func_0x82cce190(lVar11,0x28,1);
        }
        uVar4 = func_0x82eda338(0xffffffff83574900,uVar4);
        FUN_82b3c998(lVar1,uVar4);
        func_0x82b3cea0(lVar1);
        func_0x82b3d0e8(lVar1);
        func_0x82ccea08(lVar11);
        func_0x82ccead0(lVar11);
        func_0x82cceb50(lVar11);
        func_0x82cced18(lVar11);
      }
    }
    else {
      iVar5 = func_0x82cce0f8(lVar11,0x2f);
      if (iVar5 != 0) {
        uVar2 = func_0x82b7efe8(DAT_83574a08);
        uVar3 = func_0x82cce0c8(lVar11,1);
        if ((uVar3 & 0xffffffff) != (uVar2 & 0xffffffff)) {
          if ((uVar2 & 0xffffffff) == 10) {
            FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0x16841ee4,3);
            func_0x82b3c7d0(lVar1,6);
          }
          func_0x82cce148(lVar11,1,uVar2);
          func_0x82b3c360(lVar1);
        }
      }
    }
  }
  return;
}

