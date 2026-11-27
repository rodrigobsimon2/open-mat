// rea decompile_all
// name: FUN_82cb61e0
// address: 0x82cb61e0
// body: available
// range: 0x82cb61e0-0x82cb6363 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 08d48c026bed7e9f6ba85b7781969f726cb50a8107b461d82467043fa1912d07
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_result_probe/seeds.tsv (sha256 e2c45094dd6d9c7b1d5f3a0934430af68b2a9569367e86f909b724a81c6a3139: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


char FUN_82cb61e0(undefined8 param_1,int param_2,int param_3)

{
  bool bVar1;
  ulonglong uVar2;
  
  if (param_3 == 0) {
    return (*(int *)(param_2 + 0x5638) == 0x53323600) + '\v';
  }
  uVar2 = (ulonglong)*(uint *)(param_2 + 0x5638);
  if (uVar2 < 0x53313401) {
    if (uVar2 == 0x53313400) {
      return '\x0f';
    }
    if (uVar2 < 0x53303701) {
      if (uVar2 == 0x53303700) {
        return '\x0f';
      }
      if (uVar2 < 0x53303301) {
        if (uVar2 == 0x53303300) {
          return '\x0f';
        }
        uVar2 = uVar2 - 0x53303000;
        if (uVar2 == 0) {
          return '\x0f';
        }
        if ((uVar2 & 0xffffffff) == 0x100) {
          return '\x0f';
        }
        bVar1 = (uVar2 & 0xffffffff) == 0x200;
      }
      else {
        uVar2 = uVar2 - 0x53303400;
        if (uVar2 == 0) {
          return '\x0f';
        }
        if ((uVar2 & 0xffffffff) == 0x100) {
          return '\x0f';
        }
        bVar1 = (uVar2 & 0xffffffff) == 0x200;
      }
      goto LAB_82cb6354;
    }
    if (uVar2 < 0x53313101) {
      if (uVar2 == 0x53313100) {
        return '\x0f';
      }
      uVar2 = uVar2 - 0x53303800;
      if (uVar2 == 0) {
        return '\x0f';
      }
      if ((uVar2 & 0xffffffff) == 0x100) {
        return '\x0f';
      }
      bVar1 = (uVar2 & 0xffffffff) == 0xf800;
      goto LAB_82cb6354;
    }
    uVar2 = uVar2 - 0x53313200;
  }
  else {
    if (uVar2 < 0x53323101) {
      if (uVar2 == 0x53323100) {
        return '\x0f';
      }
      if (uVar2 < 0x53313801) {
        if (uVar2 == 0x53313800) {
          return '\x0f';
        }
        uVar2 = uVar2 - 0x53313500;
        if (uVar2 == 0) {
          return '\x0f';
        }
        if ((uVar2 & 0xffffffff) == 0x100) {
          return '\x0f';
        }
        bVar1 = (uVar2 & 0xffffffff) == 0x200;
      }
      else {
        if (uVar2 - 0x53313900 == 0) {
          return '\x0f';
        }
        bVar1 = (uVar2 - 0x53313900 & 0xffffffff) == 0xf700;
      }
      goto LAB_82cb6354;
    }
    if (uVar2 < 0x53323501) {
      if (uVar2 == 0x53323500) {
        return '\x0f';
      }
      uVar2 = uVar2 - 0x53323200;
      if (uVar2 == 0) {
        return '\x0f';
      }
      if ((uVar2 & 0xffffffff) == 0x100) {
        return '\x0f';
      }
      bVar1 = (uVar2 & 0xffffffff) == 0x200;
      goto LAB_82cb6354;
    }
    uVar2 = uVar2 - 0x53323600;
  }
  if (uVar2 == 0) {
    return '\x0f';
  }
  bVar1 = (uVar2 & 0xffffffff) == 0x100;
LAB_82cb6354:
  if (bVar1) {
    return '\x0f';
  }
  return '\v';
}

