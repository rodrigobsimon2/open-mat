// rea decompile_all
// name: FUN_82bd1a00
// address: 0x82bd1a00
// body: available
// range: 0x82bd1a00-0x82bd1c93 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5b489a343fee508b84f43cc9fefc0b21346b18e9a63425149929e3aa6fec67fd
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_ls_probe/seeds.tsv (sha256 23bba5afdc26a51d9a08bf558a7158f2a0323b0a60f9018ba1cecc50446612bb: 16 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 15 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


char FUN_82bd1a00(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = FUN_82efc908();
  iVar4 = DAT_8335c890;
  if (DAT_8335c890 != 0) {
    iVar3 = func_0x822b7180(DAT_8335c890);
    iVar4 = func_0x822b5158(iVar4,0);
    if ((iVar4 != 0) && (iVar3 != 0)) {
      iVar4 = func_0x82d41bf8();
      if (iVar4 == 0) {
        if (100 < iVar2) {
          if (iVar2 < 0x83) {
            if (iVar2 == 0x82) {
              return '\t';
            }
            if (iVar2 != 0x6e) {
              if (iVar2 == 0x78) {
                return '\b';
              }
              return '\0';
            }
            return '\a';
          }
          if (iVar2 == 0x8c) {
            return '\n';
          }
          bVar1 = iVar2 == 0x96;
          goto LAB_82bd1c64;
        }
        if (iVar2 == 100) {
          return '\x06';
        }
        if (0x1e < iVar2) {
          if (iVar2 == 0x28) {
            return '\x04';
          }
          if (iVar2 == 0x32) {
            return '\x05';
          }
          return '\0';
        }
        if (iVar2 == 0x1e) {
          return '\x03';
        }
        if (iVar2 == 0) {
          return '\0';
        }
        if (iVar2 != 10) {
          if (iVar2 == 0x14) {
            return '\x02';
          }
          return '\0';
        }
      }
      else {
        if (0x80c < iVar2) {
          if (0x852 < iVar2) {
            if (iVar2 == 0x85c) {
              return (*(int *)(iVar3 + 8) != 0) + '\r';
            }
            if (iVar2 == 0x866) {
              return '\x0f';
            }
            if (iVar2 == 0x870) {
              return '\x10';
            }
            return '\0';
          }
          if (iVar2 == 0x852) {
            return '\f';
          }
          if (iVar2 == 0x834) {
            return '\t';
          }
          if (iVar2 == 0x83e) {
            return '\n';
          }
          bVar1 = iVar2 == 0x848;
LAB_82bd1c64:
          if (bVar1) {
            return '\v';
          }
          return '\0';
        }
        if (iVar2 == 0x80c) {
          return '\b';
        }
        if (0x7e4 < iVar2) {
          if (iVar2 == 0x7ee) {
            return '\x04';
          }
          if (iVar2 != 0x7f8) {
            if (iVar2 == 0x802) {
              return '\a';
            }
            return '\0';
          }
          return (*(int *)(iVar3 + 8) != 0) + '\x05';
        }
        if (iVar2 == 0x7e4) {
          return '\x03';
        }
        if (iVar2 == 2000) {
          return '\0';
        }
        if (iVar2 != 0x7d1) {
          if (iVar2 == 0x7da) {
            return '\x02';
          }
          return '\0';
        }
      }
      return '\x01';
    }
  }
  return '\0';
}

