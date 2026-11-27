// rea decompile_all
// name: FUN_82a196d0
// address: 0x82a196d0
// body: available
// range: 0x82a196d0-0x82a19a9b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_82a196d0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                      undefined8 param_5)

{
  bool bVar1;
  int iVar4;
  ulonglong uVar2;
  int iVar5;
  longlong lVar3;
  int iVar6;
  
  iVar4 = FUN_82efc8fc();
  if (DAT_8344a208 == 0) goto LAB_82a19700;
  if (*(int *)(iVar4 + 0x520) == 0) {
    iVar5 = func_0x827a0230(param_5,0xffffffff82118828);
    if (iVar5 == 0) {
      lVar3 = func_0x82a186c0(iVar4);
      return (ulonglong)(lVar3 != 0);
    }
    iVar5 = func_0x827a0230(param_5,0xffffffff82118818);
    if (iVar5 == 0) {
      *(undefined4 *)(iVar4 + 0x564) = 0;
      return 1;
    }
    iVar5 = func_0x827a0230(param_5,0xffffffff82118804);
    if (iVar5 == 0) {
      lVar3 = func_0x82a19480(iVar4);
      return (ulonglong)(lVar3 != 0);
    }
    iVar5 = func_0x827a0230(param_5,0xffffffff821187f8);
    if (iVar5 == 0) {
      *(undefined4 *)(iVar4 + 0x568) = 0;
      *(undefined4 *)(iVar4 + 0x56c) = 1;
      *(undefined4 *)(iVar4 + 0x1b4) = 0;
      FUN_82a179d0(iVar4,3);
      return 1;
    }
    iVar5 = func_0x827a0230(param_5,0xffffffff821187ec);
    if (iVar5 == 0) {
      if (*(int *)(iVar4 + 0x56c) != 0) {
        *(undefined4 *)(iVar4 + 0x56c) = 0;
        return 1;
      }
    }
    else {
      iVar5 = func_0x827a0230(param_5,0xffffffff821187dc);
      if (iVar5 == 0) {
        if (*(int *)(DAT_8344a208 + 4) == 0) {
          iVar4 = func_0x82a176e8(iVar4);
        }
        else {
          if (*(int *)(DAT_8344a208 + 4) != 1) goto LAB_82a19700;
          iVar4 = func_0x82a17870(iVar4);
        }
        if (iVar4 != 0) {
          return 1;
        }
      }
      else {
        iVar5 = func_0x827a0230(param_5,0xffffffff821187cc);
        if (iVar5 == 0) {
          if (*(int *)(iVar4 + 0x570) != 0) {
            *(undefined4 *)(iVar4 + 0x570) = 0;
            return 1;
          }
        }
        else {
          iVar5 = func_0x827a0230(param_5,0xffffffff821187b8);
          if (iVar5 != 0) {
            iVar5 = func_0x827a0230(param_5,0xffffffff821187a4);
            if (iVar5 == 0) {
              lVar3 = func_0x82a18780(iVar4);
              return (ulonglong)(lVar3 != 0);
            }
            iVar5 = func_0x827a0230(param_5,0xffffffff82118794);
            if (iVar5 != 0) {
              iVar5 = func_0x827a0230(param_5,0xffffffff82118780);
              if (iVar5 == 0) {
                lVar3 = func_0x82a19168(iVar4);
                return (ulonglong)(lVar3 != 0);
              }
              iVar5 = func_0x827a0230(param_5,0xffffffff8211876c);
              if (iVar5 == 0) {
                return (ulonglong)(*(int *)(iVar4 + 0x574) == 0);
              }
              iVar5 = func_0x827a0230(param_5,0xffffffff8211875c);
              if (iVar5 == 0) {
                if (DAT_8344a208 == 0) {
LAB_82a199d8:
                  if (*(int *)(iVar4 + 0x5a4) != 0) {
                    func_0x82caaab0();
                  }
                  return 1;
                }
                iVar5 = func_0x82934eb8();
                if (iVar5 != 0) {
                  if (*(int *)(DAT_8344a208 + 0x88) != 0) {
                    func_0x8296f630(*(int *)(DAT_8344a208 + 0x88),2);
                  }
                  goto LAB_82a199d8;
                }
                goto LAB_82a19700;
              }
              iVar5 = func_0x827a0230(param_5,0xffffffff8211874c);
              if ((iVar5 != 0) || (iVar5 = *(int *)(DAT_8344a208 + 0x88), iVar5 == 0))
              goto LAB_82a19a7c;
              iVar6 = func_0x8296f7e8(iVar5);
              if (iVar6 == 0) {
                iVar5 = func_0x8296f800(iVar5);
                bVar1 = true;
                if (iVar5 != 0) goto LAB_82a19a44;
              }
              else {
LAB_82a19a44:
                bVar1 = false;
              }
              if ((*(int *)(iVar4 + 0x5a0) != 0) && (!bVar1)) {
                FUN_827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffff84ceee2b,3);
                *(undefined4 *)(iVar4 + 0x5a0) = 0;
              }
              goto LAB_82a19a7c;
            }
          }
          if (*(int *)(iVar4 + 0x57c) != 0) {
            *(undefined4 *)(iVar4 + 0x57c) = 0;
            *(undefined4 *)(iVar4 + 0x560) = 0;
            return 1;
          }
        }
      }
    }
LAB_82a19700:
    uVar2 = 0;
  }
  else {
LAB_82a19a7c:
    uVar2 = func_0x82a7ae40(iVar4,param_2,param_3,param_4,param_5);
  }
  return uVar2;
}

