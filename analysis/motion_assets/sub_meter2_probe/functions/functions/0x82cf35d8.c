// rea decompile_all
// name: entry
// address: 0x82cf35d8
// body: available
// range: 0x82cf35d8-0x82cf3c07 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 175a53b2fc4bfe54f477f67159b847f3707254aa823333f5507da532d5dc1e84
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter2_probe/seeds.tsv (sha256 321791dcb4a2dcab2007bad8a87a577d41f50b11468be88d9289d17b5262aa66: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double entry(undefined8 param_1,longlong param_2,int param_3)

{
  int iVar1;
  ulonglong uVar2;
  double dVar3;
  
  iVar1 = (int)param_2;
  dVar3 = 0.0;
  if (param_3 == 0) {
    if (0x53313400 < iVar1) {
      if (0x53323100 < iVar1) {
        if (0x53323500 < iVar1) {
          if (param_2 - 0x53323600U == 0) {
            return (double)fRam8333ba38;
          }
          if ((param_2 - 0x53323600U & 0xffffffff) != 0x100) {
            return dVar3;
          }
          return (double)fRam8333ba3c;
        }
        if (iVar1 == 0x53323500) {
          return (double)fRam8333ba34;
        }
        uVar2 = param_2 - 0x53323200;
        if (uVar2 != 0) {
          if ((uVar2 & 0xffffffff) == 0x100) {
            return (double)fRam8333ba14;
          }
          if ((uVar2 & 0xffffffff) != 0x200) {
            return dVar3;
          }
          return (double)fRam8333ba30;
        }
        return (double)fRam8333b9fc;
      }
      if (iVar1 == 0x53323100) {
        return (double)fRam8333b9f8;
      }
      if (0x53313800 < iVar1) {
        if (param_2 - 0x53313900U == 0) {
          return (double)fRam8333ba28;
        }
        if ((param_2 - 0x53313900U & 0xffffffff) != 0xf700) {
          return dVar3;
        }
        return (double)fRam8333ba2c;
      }
      if (iVar1 == 0x53313800) {
        return (double)fRam8333ba1c;
      }
      uVar2 = param_2 - 0x53313500;
      if (uVar2 != 0) {
        if ((uVar2 & 0xffffffff) == 0x100) {
          return (double)fRam8333ba00;
        }
        if ((uVar2 & 0xffffffff) != 0x200) {
          return dVar3;
        }
        return (double)fRam8333ba18;
      }
      return (double)fRam8333b9d8;
    }
    if (iVar1 == 0x53313400) {
      return (double)fRam8333b9d0;
    }
    if (0x53303700 < iVar1) {
      if (0x53313100 < iVar1) {
        if (param_2 - 0x53313200U == 0) {
          return (double)fRam8333ba0c;
        }
        if ((param_2 - 0x53313200U & 0xffffffff) != 0x100) {
          return dVar3;
        }
        return (double)fRam8333b9dc;
      }
      if (iVar1 == 0x53313100) {
        return (double)fRam8333ba20;
      }
      uVar2 = param_2 - 0x53303800;
      if (uVar2 != 0) {
        if ((uVar2 & 0xffffffff) == 0x100) {
          return (double)fRam8333ba10;
        }
        if ((uVar2 & 0xffffffff) != 0xf800) {
          return dVar3;
        }
        return (double)fRam8333ba24;
      }
      return (double)fRam8333ba08;
    }
    if (iVar1 == 0x53303700) {
      return (double)fRam8333ba04;
    }
    if (0x53303300 < iVar1) {
      uVar2 = param_2 - 0x53303400;
      if (uVar2 == 0) {
        return (double)fRam8333b9ec;
      }
      if ((uVar2 & 0xffffffff) != 0x100) {
        if ((uVar2 & 0xffffffff) != 0x200) {
          return dVar3;
        }
        return (double)fRam8333b9f4;
      }
      return (double)fRam8333b9f0;
    }
    if (iVar1 == 0x53303300) {
      return (double)fRam8333b9e8;
    }
    uVar2 = param_2 - 0x53303000;
    if (uVar2 != 0) {
      if ((uVar2 & 0xffffffff) == 0x100) {
        return (double)fRam8333b9e0;
      }
      if ((uVar2 & 0xffffffff) != 0x200) {
        return dVar3;
      }
      return (double)fRam8333b9e4;
    }
    return (double)fRam8333b9d4;
  }
  if (0x53313400 < iVar1) {
    if (0x53323100 < iVar1) {
      if (0x53323500 < iVar1) {
        if (param_2 - 0x53323600U == 0) {
          return (double)fRam8333baa8;
        }
        if ((param_2 - 0x53323600U & 0xffffffff) != 0x100) {
          return dVar3;
        }
        return (double)fRam8333baac;
      }
      if (iVar1 == 0x53323500) {
        return (double)fRam8333baa4;
      }
      uVar2 = param_2 - 0x53323200;
      if (uVar2 != 0) {
        if ((uVar2 & 0xffffffff) == 0x100) {
          return (double)fRam8333ba84;
        }
        if ((uVar2 & 0xffffffff) != 0x200) {
          return dVar3;
        }
        return (double)fRam8333baa0;
      }
      return (double)fRam8333ba6c;
    }
    if (iVar1 == 0x53323100) {
      return (double)fRam8333ba68;
    }
    if (0x53313800 < iVar1) {
      if (param_2 - 0x53313900U == 0) {
        return (double)fRam8333ba98;
      }
      if ((param_2 - 0x53313900U & 0xffffffff) != 0xf700) {
        return dVar3;
      }
      return (double)fRam8333ba9c;
    }
    if (iVar1 == 0x53313800) {
      return (double)fRam8333ba8c;
    }
    uVar2 = param_2 - 0x53313500;
    if (uVar2 != 0) {
      if ((uVar2 & 0xffffffff) == 0x100) {
        return (double)fRam8333ba70;
      }
      if ((uVar2 & 0xffffffff) != 0x200) {
        return dVar3;
      }
      return (double)fRam8333ba88;
    }
    return (double)fRam8333ba48;
  }
  if (iVar1 == 0x53313400) {
    return (double)fRam8333ba40;
  }
  if (0x53303700 < iVar1) {
    if (0x53313100 < iVar1) {
      if (param_2 - 0x53313200U == 0) {
        return (double)fRam8333ba7c;
      }
      if ((param_2 - 0x53313200U & 0xffffffff) != 0x100) {
        return dVar3;
      }
      return (double)fRam8333ba4c;
    }
    if (iVar1 == 0x53313100) {
      return (double)fRam8333ba90;
    }
    uVar2 = param_2 - 0x53303800;
    if (uVar2 != 0) {
      if ((uVar2 & 0xffffffff) == 0x100) {
        return (double)fRam8333ba80;
      }
      if ((uVar2 & 0xffffffff) != 0xf800) {
        return dVar3;
      }
      return (double)fRam8333ba94;
    }
    return (double)fRam8333ba78;
  }
  if (iVar1 == 0x53303700) {
    return (double)fRam8333ba74;
  }
  if (0x53303300 < iVar1) {
    uVar2 = param_2 - 0x53303400;
    if (uVar2 == 0) {
      return (double)fRam8333ba5c;
    }
    if ((uVar2 & 0xffffffff) != 0x100) {
      if ((uVar2 & 0xffffffff) != 0x200) {
        return dVar3;
      }
      return (double)fRam8333ba64;
    }
    return (double)fRam8333ba60;
  }
  if (iVar1 == 0x53303300) {
    return (double)fRam8333ba58;
  }
  uVar2 = param_2 - 0x53303000;
  if (uVar2 != 0) {
    if ((uVar2 & 0xffffffff) == 0x100) {
      return (double)fRam8333ba50;
    }
    if ((uVar2 & 0xffffffff) != 0x200) {
      return dVar3;
    }
    return (double)fRam8333ba54;
  }
  return (double)fRam8333ba44;
}

