// rea decompile_all
// name: FUN_82bac5d8
// address: 0x82bac5d8
// body: available
// range: 0x82bac5d8-0x82bacd4b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 25f4212a433692c2e925c834444658248565b77740b0aeae16c5d519aaab3757
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_probe/seeds.tsv (sha256 2e18354b5d3fd5e3a1fb60cff9de87a422e51288c8b10e8a2bfe6da06587e423: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bac5d8(void)

{
  undefined8 uVar1;
  longlong lVar2;
  int iVar4;
  ulonglong uVar3;
  undefined4 *puVar5;
  undefined8 uVar6;
  
  uVar1 = FUN_82efc90c();
  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
    lVar2 = func_0x82b33760();
    lVar2 = lVar2 + 0x214;
    iVar4 = func_0x82c36368(lVar2,0x2fbf4858);
    if ((iVar4 == 0) && (iVar4 = func_0x82c36368(lVar2,0x32c983dd), iVar4 == 0)) {
      iVar4 = func_0x82c36368(lVar2,0xfffffffffcd83f0f);
      if ((iVar4 == 0) && (iVar4 = func_0x82c36368(lVar2,0xffffffffc65013bb), iVar4 == 0)) {
        iVar4 = func_0x82c36368(lVar2,0x6ac81d2a);
        if (iVar4 == 0) {
          iVar4 = func_0x82c36368(lVar2,0x11bf2047);
          if ((iVar4 == 0) && (iVar4 = func_0x82c36368(lVar2,0xffffffffc1d92c97), iVar4 == 0)) {
            iVar4 = func_0x82c36368(lVar2,0xffffffffa8e60451);
            if ((iVar4 == 0) && (iVar4 = func_0x82c36368(lVar2,0xffffffffbc076107), iVar4 == 0)) {
              iVar4 = func_0x82c36368(lVar2,0xffffffffa8e60453);
              if (iVar4 == 0) {
                iVar4 = func_0x82c36368(lVar2,0xffffffffa8e60450);
                if (iVar4 != 0) {
                  func_0x82bac010(uVar1,0xffffffffcfb9627b);
                }
              }
              else {
                func_0x82bac010(uVar1,0xffffffffcfb96278);
              }
            }
            else {
              func_0x82bac010(uVar1,0x22902234);
            }
          }
          else {
            iVar4 = func_0x827d6cb0(*(undefined4 *)(DAT_833dfa84 + 0x48),0x37);
            if (iVar4 == 0x3a72d292) {
              if (DAT_83541eac == '\0') {
                func_0x82bac010(uVar1,0x22902234);
              }
              else {
                func_0x82bac240(uVar1,0);
                func_0x82bac010(uVar1,0x6d3a3518);
              }
            }
            else if (DAT_83541eac == '\x01') {
              func_0x82bac010(uVar1,0x22902234);
            }
            else {
              func_0x82bac240(uVar1,1);
              func_0x82bac010(uVar1,0x41b07dd5);
            }
          }
        }
        else {
          iVar4 = func_0x827d6cb0(*(undefined4 *)(DAT_833dfa84 + 0x48),0x37);
          if (iVar4 == 0x3a72d292) {
            func_0x82bac240(uVar1,0);
            func_0x82bac010(uVar1,0xffffffff843cc24c);
          }
          else {
            func_0x82bac240(uVar1,1);
            func_0x82bac010(uVar1,0xffffffffa8dc431f);
          }
        }
      }
      else {
        iVar4 = func_0x827d6cb0(*(undefined4 *)(DAT_833dfa84 + 0x48),0x37);
        if (iVar4 == 0x3a72d292) {
          func_0x82bac240(uVar1,0);
          func_0x82bac010(uVar1,0xba9e77a);
        }
        else {
          func_0x82bac240(uVar1,1);
          func_0x82bac010(uVar1,0xfffffffff6383051);
        }
      }
      goto LAB_82bacd18;
    }
    iVar4 = func_0x827d6650(0xffffffff9de3b203);
    if (iVar4 != 0) goto LAB_82bacd18;
LAB_82bac8bc:
    uVar1 = 0xffffffff9de3b203;
  }
  else {
    uVar3 = func_0x827d6e68(*(undefined4 *)(DAT_833dfa84 + 0x48),1);
    if (((uVar3 & 0xffffffff) == 0) || ((ulonglong)DAT_8344aca4 == (uVar3 & 0xffffffff)))
    goto LAB_82bacd18;
    DAT_8344aca4 = (uint)uVar3;
    if ((uVar3 & 0xffffffff) < 0x9f29be9f) {
      if ((uVar3 & 0xffffffff) != 0x9f29be9e) {
        if (0x5fd6e9ed < (uVar3 & 0xffffffff)) {
          if ((uVar3 & 0xffffffff) < 0x99e3cd44) {
            if ((uVar3 & 0xffffffff) == 0x99e3cd43) {
              if (((DAT_83541ebc == '\x01') &&
                  ((((((DAT_83541ebd == '\x06' || (DAT_83541ebd == '\a')) || (DAT_83541ebd == '\b'))
                     || (DAT_83541ebd == '\t')) ||
                    (((DAT_83541ebd == '\x02' || (DAT_83541ebd == '\x05')) && (DAT_83541eac == '\0')
                     ))) && ((DAT_83574a08 != 0 && (DAT_833dfa84 != 0)))))) &&
                 ((iVar4 = func_0x82b48008(), iVar4 != 0 &&
                  (puVar5 = (undefined4 *)func_0x82babc28(uVar1), puVar5 != (undefined4 *)0x0)))) {
                puVar5[2] = 0;
                *puVar5 = 4;
                puVar5[1] = 8;
                puVar5[3] = 0;
              }
            }
            else if ((uVar3 & 0xffffffff) == 0x63ea038b) {
              func_0x82bac240(uVar1,1);
              func_0x827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffffa8dc431f,3);
              func_0x82bac3b0(uVar1,1);
            }
            else if ((uVar3 & 0xffffffff) == 0x6f6b46df) {
              func_0x82bac240(uVar1,1);
              func_0x827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0x41b07dd5,3);
              func_0x82bac3b0(uVar1,1);
            }
          }
          else if ((uVar3 & 0xffffffff) == 0x9dc25dce) {
            func_0x82bac240(uVar1,0);
            func_0x827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffff843cc24c,3);
            func_0x82bac3b0(uVar1,0);
          }
          goto LAB_82bacd18;
        }
        if ((uVar3 & 0xffffffff) != 0x5fd6e9ed) {
          if ((uVar3 & 0xffffffff) < 0x495e888f) {
            if ((uVar3 & 0xffffffff) == 0x495e888e) {
              func_0x82bac240(uVar1,0);
              func_0x827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0x6d3a3518,3);
              func_0x82bac3b0(uVar1,0);
              goto LAB_82bacd18;
            }
            if ((uVar3 & 0xffffffff) == 0x132837fa) {
              uVar1 = 0x22902234;
            }
            else {
              if ((uVar3 & 0xffffffff) != 0x19e120b6) goto LAB_82bacd18;
              func_0x82bac240(uVar1,1);
              uVar1 = 0x41b07dd5;
            }
          }
          else {
            if ((uVar3 & 0xffffffff) != 0x4ca333dc) goto LAB_82bacd18;
            func_0x82bac240(uVar1,0);
            uVar1 = 0xba9e77a;
          }
          goto LAB_82bacd08;
        }
      }
      uVar6 = 0xffffffffffffffff;
      iVar4 = func_0x827d6cb0(*(undefined4 *)(DAT_833dfa84 + 0x48),0x37);
      if (iVar4 == 0x3a72d292) {
        uVar6 = 0;
      }
      else {
        iVar4 = func_0x827d6cb0(*(undefined4 *)(DAT_833dfa84 + 0x48),0x37);
        if (iVar4 == 0x4f068569) {
          uVar6 = 1;
        }
      }
      func_0x82bac240(uVar1,uVar6);
      uVar1 = 0xffffffff844ead9c;
    }
    else if ((uVar3 & 0xffffffff) < 0xc016c7d4) {
      if ((uVar3 & 0xffffffff) == 0xc016c7d3) {
        func_0x82bac240(uVar1,0);
        uVar1 = 0x6d3a3518;
      }
      else {
        if ((uVar3 & 0xffffffff) < 0xb4c06a5b) {
          if ((uVar3 & 0xffffffff) != 0xb4c06a5a) {
            if (uVar3 + 0x4f4af16f == 0) {
              uVar1 = 0xffffffffcfb9627b;
            }
            else {
              if ((uVar3 + 0x4f4af16f & 0xffffffff) != 1) goto LAB_82bacd18;
              uVar1 = 0xffffffffcfb96278;
            }
            goto LAB_82bacd08;
          }
        }
        else if ((uVar3 & 0xffffffff) != 0xbe248d81) goto LAB_82bacd18;
        uVar1 = 0x5cc8abbe;
      }
    }
    else if ((uVar3 & 0xffffffff) < 0xd7e6b82b) {
      if ((uVar3 & 0xffffffff) == 0xd7e6b82a) {
        if (((DAT_8357490c & 0x400) == 0) ||
           (iVar4 = func_0x827d6cb0(*(undefined4 *)(DAT_833dfa84 + 0x48),0x37), iVar4 != 0x3a72d292)
           ) {
          uVar1 = 0xffffffffe25e9e76;
        }
        else {
          uVar1 = 0x5cc8abbe;
        }
      }
      else {
        if ((uVar3 & 0xffffffff) == 0xd1a8c091) goto LAB_82bac8bc;
        if ((uVar3 & 0xffffffff) != 0xd4d7deed) goto LAB_82bacd18;
        func_0x82bac240(uVar1,1);
        uVar1 = 0xfffffffff6383051;
      }
    }
    else {
      if ((uVar3 & 0xffffffff) != 0xf58aa4c3) goto LAB_82bacd18;
      uVar1 = 0xfffffffff45469c1;
    }
  }
LAB_82bacd08:
  func_0x827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),uVar1,3);
LAB_82bacd18:
  iVar4 = func_0x827d77f0(0xffffffff82135234);
  if (iVar4 != 0) {
    func_0x827d68e0(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffffe25e9e76,3);
  }
  return;
}

