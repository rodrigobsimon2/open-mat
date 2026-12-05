// rea decompile_all
// name: FUN_82e3d8b8
// address: 0x82e3d8b8
// body: available
// range: 0x82e3d8b8-0x82e3dd67 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82e3d8b8(uint *param_1)

{
  uint uVar1;
  ulonglong uVar2;
  uint local_20 [2];
  undefined1 auStack_18 [7];
  char local_11;
  
  if (param_1[0x11] == 0x24) {
    if (param_1[1] == 1) {
      local_20[0] = *param_1;
    }
    else {
      local_20[0] = 0;
    }
    func_0x8224e3b0(local_20,auStack_18);
    uVar2 = (longlong)local_11 - 0x2a;
    return uVar2 + ((longlong)((int)uVar2 >> 3) + (ulonglong)((int)uVar2 < 0 && (uVar2 & 7) != 0) &
                   0x1fffffff) * -8;
  }
  if (param_1[1] == 2) {
    uVar1 = *param_1;
    uVar2 = (ulonglong)uVar1;
    if (0xa030 < (int)uVar1) {
      if ((int)uVar1 < 0xa419) {
        if (uVar1 == 0xa418) {
          return 6;
        }
        if (6 < (uVar2 - 0xa031 & 0xffffffff)) {
          return -1;
        }
        if ((int)(uVar2 - 0xa031) == 0) {
          return 7;
        }
        if (uVar2 == 0xa032) {
          return 0;
        }
        if (uVar2 == 0xa033) {
          return 1;
        }
        if (uVar2 == 0xa034) {
          return 2;
        }
        if (uVar2 == 0xa035) {
          return 3;
        }
        if (uVar2 != 0xa036) {
          return 5;
        }
        return 4;
      }
      if ((int)uVar1 < 0xa801) {
        if (uVar1 == 0xa800) {
          return 6;
        }
        if (6 < (uVar2 - 0xa419 & 0xffffffff)) {
          return -1;
        }
        if ((int)(uVar2 - 0xa419) == 0) {
          return 7;
        }
        if (uVar2 == 0xa41a) {
          return 0;
        }
        if (uVar2 == 0xa41b) {
          return 1;
        }
        if (uVar2 == 0xa41c) {
          return 2;
        }
        if (uVar2 == 0xa41d) {
          return 3;
        }
        if (uVar2 != 0xa41e) {
          return 5;
        }
        return 4;
      }
      if ((int)uVar1 < 0xabe9) {
        if (uVar1 == 0xabe8) {
          return 6;
        }
        if (6 < (uVar2 - 0xa801 & 0xffffffff)) {
          return -1;
        }
        if ((int)(uVar2 - 0xa801) == 0) {
          return 7;
        }
        if (uVar2 == 0xa802) {
          return 0;
        }
        if (uVar2 == 0xa803) {
          return 1;
        }
        if (uVar2 == 0xa804) {
          return 2;
        }
        if (uVar2 == 0xa805) {
          return 3;
        }
        if (uVar2 != 0xa806) {
          return 5;
        }
        return 4;
      }
      if ((int)uVar1 < 0xafd1) {
        if (uVar1 == 0xafd0) {
          return 6;
        }
        if (6 < (uVar2 - 0xabe9 & 0xffffffff)) {
          return -1;
        }
        if ((int)(uVar2 - 0xabe9) == 0) {
          return 7;
        }
        if (uVar2 == 0xabea) {
          return 0;
        }
        if (uVar2 == 0xabeb) {
          return 1;
        }
        if (uVar2 == 0xabec) {
          return 2;
        }
        if (uVar2 == 0xabed) {
          return 3;
        }
        if (uVar2 != 0xabee) {
          return 5;
        }
        return 4;
      }
      if ((int)uVar1 < 0xc359) {
        if (uVar1 == 0xc358) {
          return 6;
        }
        if (6 < (uVar2 - 0xafd1 & 0xffffffff)) {
          return -1;
        }
        if ((int)(uVar2 - 0xafd1) == 0) {
          return 7;
        }
        if (uVar2 == 0xafd2) {
          return 0;
        }
        if (uVar2 == 0xafd3) {
          return 1;
        }
        if (uVar2 == 0xafd4) {
          return 2;
        }
        if (uVar2 == 0xafd5) {
          return 3;
        }
        if (uVar2 != 0xafd6) {
          return 5;
        }
        return 4;
      }
      if ((int)uVar1 < 0xc741) {
        if (uVar1 == 0xc740) {
          return 6;
        }
        if (6 < (uVar2 - 0xc359 & 0xffffffff)) {
          return -1;
        }
        if ((int)(uVar2 - 0xc359) == 0) {
          return 7;
        }
        if (uVar2 == 0xc35a) {
          return 0;
        }
        if (uVar2 == 0xc35b) {
          return 1;
        }
        if (uVar2 == 0xc35c) {
          return 2;
        }
        if (uVar2 == 0xc35d) {
          return 3;
        }
        if (uVar2 != 0xc35e) {
          return 5;
        }
        return 4;
      }
      if ((int)uVar1 < 0xcb29) {
        if (uVar1 == 0xcb28) {
          return 6;
        }
        if (6 < (uVar2 - 0xc741 & 0xffffffff)) {
          return -1;
        }
        if ((int)(uVar2 - 0xc741) == 0) {
          return 7;
        }
        if (uVar2 == 0xc742) {
          return 0;
        }
        if (uVar2 == 0xc743) {
          return 1;
        }
        if (uVar2 == 0xc744) {
          return 2;
        }
        if (uVar2 == 0xc745) {
          return 3;
        }
        if (uVar2 != 0xc746) {
          return 5;
        }
        return 4;
      }
      if (0xcf10 < (int)uVar1) {
        if ((int)uVar1 < 0xd2f9) {
          if (uVar1 == 0xd2f8) {
            return 6;
          }
          if (6 < (uVar2 - 0xcf11 & 0xffffffff)) {
            return -1;
          }
          if ((int)(uVar2 - 0xcf11) == 0) {
            return 7;
          }
          if (uVar2 == 0xcf12) {
            return 0;
          }
          if (uVar2 == 0xcf13) {
            return 1;
          }
          if (uVar2 == 0xcf14) {
            return 2;
          }
          if (uVar2 == 0xcf15) {
            return 3;
          }
          if (uVar2 != 0xcf16) {
            return 5;
          }
          return 4;
        }
        if (0xd6e0 < (int)uVar1) {
          if (6 < (uVar2 - 0xd6e1 & 0xffffffff)) {
            return -1;
          }
          if ((int)(uVar2 - 0xd6e1) == 0) {
            return 7;
          }
          if (uVar2 == 0xd6e2) {
            return 0;
          }
          if (uVar2 != 0xd6e3) {
            if (uVar2 == 0xd6e4) {
              return 2;
            }
            if (uVar2 != 0xd6e5) {
              if (uVar2 == 0xd6e6) {
                return 4;
              }
              return 5;
            }
            return 3;
          }
          return 1;
        }
        if (uVar1 == 0xd6e0) {
          return 6;
        }
        if (6 < (uVar2 - 0xd2f9 & 0xffffffff)) {
          return -1;
        }
        if ((int)(uVar2 - 0xd2f9) == 0) {
          return 7;
        }
        if (uVar2 != 0xd2fa) {
          if (uVar2 == 0xd2fb) {
            return 1;
          }
          if (uVar2 == 0xd2fc) {
            return 2;
          }
          if (uVar2 == 0xd2fd) {
            return 3;
          }
          if (uVar2 != 0xd2fe) {
            return 5;
          }
          return 4;
        }
        return 0;
      }
      if (uVar1 == 0xcf10) {
        return 6;
      }
      if (6 < (uVar2 - 0xcb29 & 0xffffffff)) {
        return -1;
      }
      if ((int)(uVar2 - 0xcb29) == 0) {
        return 7;
      }
      if (uVar2 == 0xcb2a) {
        return 0;
      }
      if (uVar2 == 0xcb2b) {
        return 1;
      }
      if (uVar2 == 0xcb2c) {
        return 2;
      }
      if (uVar2 == 0xcb2d) {
        return 3;
      }
      if (uVar2 != 0xcb2e) {
        return 5;
      }
      return 4;
    }
    if (uVar1 == 0xa030) {
      return 6;
    }
  }
  else {
    uVar2 = 0xffffffffffffffff;
  }
  if (7 < (uVar2 - 0x9c48 & 0xffffffff)) {
    return -1;
  }
  if ((int)(uVar2 - 0x9c48) == 0) {
    return 6;
  }
  if (uVar2 == 0x9c49) {
    return 7;
  }
  if (uVar2 == 0x9c4a) {
    return 0;
  }
  if (uVar2 == 0x9c4b) {
    return 1;
  }
  if (uVar2 == 0x9c4c) {
    return 2;
  }
  if (uVar2 == 0x9c4d) {
    return 3;
  }
  if (uVar2 != 0x9c4e) {
    return 5;
  }
  return 4;
}

