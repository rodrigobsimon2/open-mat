// rea decompile_all
// name: FUN_82e3d1d8
// address: 0x82e3d1d8
// body: available
// range: 0x82e3d1d8-0x82e3d687 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_gap_probe/seeds.tsv (sha256 1afe46d0ebc6db5cfddcdb010c470825216d91760cb1503c8addfdc083a570f9: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82e3d1d8(uint *param_1)

{
  uint uVar1;
  ulonglong uVar2;
  uint local_20 [2];
  undefined1 auStack_18 [7];
  char local_11;
  
  if (param_1[0x11] == 0x23) {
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
    if (0xa0b8 < (int)uVar1) {
      if ((int)uVar1 < 0xa4a1) {
        if (uVar1 == 0xa4a0) {
          return 6;
        }
        if (6 < (uVar2 - 0xa0b9 & 0xffffffff)) {
          return -1;
        }
        if ((int)(uVar2 - 0xa0b9) == 0) {
          return 7;
        }
        if (uVar2 == 0xa0ba) {
          return 0;
        }
        if (uVar2 == 0xa0bb) {
          return 1;
        }
        if (uVar2 == 0xa0bc) {
          return 2;
        }
        if (uVar2 == 0xa0bd) {
          return 3;
        }
        if (uVar2 != 0xa0be) {
          return 5;
        }
        return 4;
      }
      if ((int)uVar1 < 0xa889) {
        if (uVar1 == 0xa888) {
          return 6;
        }
        if (6 < (uVar2 - 0xa4a1 & 0xffffffff)) {
          return -1;
        }
        if ((int)(uVar2 - 0xa4a1) == 0) {
          return 7;
        }
        if (uVar2 == 0xa4a2) {
          return 0;
        }
        if (uVar2 == 0xa4a3) {
          return 1;
        }
        if (uVar2 == 0xa4a4) {
          return 2;
        }
        if (uVar2 == 0xa4a5) {
          return 3;
        }
        if (uVar2 != 0xa4a6) {
          return 5;
        }
        return 4;
      }
      if ((int)uVar1 < 0xac71) {
        if (uVar1 == 0xac70) {
          return 6;
        }
        if (6 < (uVar2 - 0xa889 & 0xffffffff)) {
          return -1;
        }
        if ((int)(uVar2 - 0xa889) == 0) {
          return 7;
        }
        if (uVar2 == 0xa88a) {
          return 0;
        }
        if (uVar2 == 0xa88b) {
          return 1;
        }
        if (uVar2 == 0xa88c) {
          return 2;
        }
        if (uVar2 == 0xa88d) {
          return 3;
        }
        if (uVar2 != 0xa88e) {
          return 5;
        }
        return 4;
      }
      if ((int)uVar1 < 0xb059) {
        if (uVar1 == 0xb058) {
          return 6;
        }
        if (6 < (uVar2 - 0xac71 & 0xffffffff)) {
          return -1;
        }
        if ((int)(uVar2 - 0xac71) == 0) {
          return 7;
        }
        if (uVar2 == 0xac72) {
          return 0;
        }
        if (uVar2 == 0xac73) {
          return 1;
        }
        if (uVar2 == 0xac74) {
          return 2;
        }
        if (uVar2 == 0xac75) {
          return 3;
        }
        if (uVar2 != 0xac76) {
          return 5;
        }
        return 4;
      }
      if ((int)uVar1 < 0xc3e1) {
        if (uVar1 == 0xc3e0) {
          return 6;
        }
        if (6 < (uVar2 - 0xb059 & 0xffffffff)) {
          return -1;
        }
        if ((int)(uVar2 - 0xb059) == 0) {
          return 7;
        }
        if (uVar2 == 0xb05a) {
          return 0;
        }
        if (uVar2 == 0xb05b) {
          return 1;
        }
        if (uVar2 == 0xb05c) {
          return 2;
        }
        if (uVar2 == 0xb05d) {
          return 3;
        }
        if (uVar2 != 0xb05e) {
          return 5;
        }
        return 4;
      }
      if ((int)uVar1 < 0xc7c9) {
        if (uVar1 == 0xc7c8) {
          return 6;
        }
        if (6 < (uVar2 - 0xc3e1 & 0xffffffff)) {
          return -1;
        }
        if ((int)(uVar2 - 0xc3e1) == 0) {
          return 7;
        }
        if (uVar2 == 0xc3e2) {
          return 0;
        }
        if (uVar2 == 0xc3e3) {
          return 1;
        }
        if (uVar2 == 0xc3e4) {
          return 2;
        }
        if (uVar2 == 0xc3e5) {
          return 3;
        }
        if (uVar2 != 0xc3e6) {
          return 5;
        }
        return 4;
      }
      if ((int)uVar1 < 0xcbb1) {
        if (uVar1 == 0xcbb0) {
          return 6;
        }
        if (6 < (uVar2 - 0xc7c9 & 0xffffffff)) {
          return -1;
        }
        if ((int)(uVar2 - 0xc7c9) == 0) {
          return 7;
        }
        if (uVar2 == 0xc7ca) {
          return 0;
        }
        if (uVar2 == 0xc7cb) {
          return 1;
        }
        if (uVar2 == 0xc7cc) {
          return 2;
        }
        if (uVar2 == 0xc7cd) {
          return 3;
        }
        if (uVar2 != 0xc7ce) {
          return 5;
        }
        return 4;
      }
      if (0xcf98 < (int)uVar1) {
        if ((int)uVar1 < 0xd381) {
          if (uVar1 == 0xd380) {
            return 6;
          }
          if (6 < (uVar2 - 0xcf99 & 0xffffffff)) {
            return -1;
          }
          if ((int)(uVar2 - 0xcf99) == 0) {
            return 7;
          }
          if (uVar2 == 0xcf9a) {
            return 0;
          }
          if (uVar2 == 0xcf9b) {
            return 1;
          }
          if (uVar2 == 0xcf9c) {
            return 2;
          }
          if (uVar2 == 0xcf9d) {
            return 3;
          }
          if (uVar2 != 0xcf9e) {
            return 5;
          }
          return 4;
        }
        if (0xd768 < (int)uVar1) {
          if (6 < (uVar2 - 0xd769 & 0xffffffff)) {
            return -1;
          }
          if ((int)(uVar2 - 0xd769) == 0) {
            return 7;
          }
          if (uVar2 == 0xd76a) {
            return 0;
          }
          if (uVar2 != 0xd76b) {
            if (uVar2 == 0xd76c) {
              return 2;
            }
            if (uVar2 != 0xd76d) {
              if (uVar2 == 0xd76e) {
                return 4;
              }
              return 5;
            }
            return 3;
          }
          return 1;
        }
        if (uVar1 == 0xd768) {
          return 6;
        }
        if (6 < (uVar2 - 0xd381 & 0xffffffff)) {
          return -1;
        }
        if ((int)(uVar2 - 0xd381) == 0) {
          return 7;
        }
        if (uVar2 != 0xd382) {
          if (uVar2 == 0xd383) {
            return 1;
          }
          if (uVar2 == 0xd384) {
            return 2;
          }
          if (uVar2 == 0xd385) {
            return 3;
          }
          if (uVar2 != 0xd386) {
            return 5;
          }
          return 4;
        }
        return 0;
      }
      if (uVar1 == 0xcf98) {
        return 6;
      }
      if (6 < (uVar2 - 0xcbb1 & 0xffffffff)) {
        return -1;
      }
      if ((int)(uVar2 - 0xcbb1) == 0) {
        return 7;
      }
      if (uVar2 == 0xcbb2) {
        return 0;
      }
      if (uVar2 == 0xcbb3) {
        return 1;
      }
      if (uVar2 == 0xcbb4) {
        return 2;
      }
      if (uVar2 == 0xcbb5) {
        return 3;
      }
      if (uVar2 != 0xcbb6) {
        return 5;
      }
      return 4;
    }
    if (uVar1 == 0xa0b8) {
      return 6;
    }
  }
  else {
    uVar2 = 0xffffffffffffffff;
  }
  if (7 < (uVar2 - 0x9cd0 & 0xffffffff)) {
    return -1;
  }
  if ((int)(uVar2 - 0x9cd0) == 0) {
    return 6;
  }
  if (uVar2 == 0x9cd1) {
    return 7;
  }
  if (uVar2 == 0x9cd2) {
    return 0;
  }
  if (uVar2 == 0x9cd3) {
    return 1;
  }
  if (uVar2 == 0x9cd4) {
    return 2;
  }
  if (uVar2 == 0x9cd5) {
    return 3;
  }
  if (uVar2 != 0x9cd6) {
    return 5;
  }
  return 4;
}

