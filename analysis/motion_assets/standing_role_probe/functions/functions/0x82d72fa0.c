// rea decompile_all
// name: FUN_82d72fa0
// address: 0x82d72fa0
// body: available
// range: 0x82d72fa0-0x82d7310b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: af72e3baa40aa3153619e598a2eff0e2fcb7ef3b7936a29ce2fdb5c0b5161a59
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_role_probe/seeds.tsv (sha256 af85dcb7cb629f2d22cd25d565646c41e237cb97fae54e7a6c47eaf3230629ac: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d72fa0(void)

{
  bool bVar1;
  longlong lVar2;
  int iVar3;
  
  lVar2 = func_0x82d72a08();
  iVar3 = (int)lVar2;
  if (0x424 < iVar3) {
    if (iVar3 < 0x462) {
      if (iVar3 == 0x461) {
        return 0;
      }
      if (6 < (lVar2 - 0x425U & 0xffffffff)) {
        return 0xffffffffffffffff;
      }
      if ((int)(lVar2 - 0x425U) != 0) {
        if (lVar2 == 0x426) {
          return 2;
        }
        if (lVar2 == 0x427) {
          return 3;
        }
        if (lVar2 == 0x428) {
          return 4;
        }
        if (lVar2 != 0x429) {
          if (lVar2 == 0x42a) {
            return 6;
          }
          return 7;
        }
        return 5;
      }
    }
    else {
      if (6 < (lVar2 - 0x462U & 0xffffffff)) {
        return 0xffffffffffffffff;
      }
      bVar1 = (int)(lVar2 - 0x462U) != 0;
      if (lVar2 == 0x463 && bVar1) {
        return 6;
      }
      if (lVar2 == 0x464 && bVar1) {
        return 2;
      }
      if (lVar2 != 0x465 || !bVar1) {
        if (lVar2 == 0x466 && bVar1) {
          return 3;
        }
        if (lVar2 != 0x467 || !bVar1) {
          if (!bVar1) {
            return 4;
          }
          return 5;
        }
        return 7;
      }
    }
    return 1;
  }
  if (iVar3 != 0x424) {
    if (7 < (lVar2 - 0x3e9U & 0xffffffff)) {
      return 0xffffffffffffffff;
    }
    if ((int)(lVar2 - 0x3e9U) != 0) {
      if (lVar2 == 0x3ea) {
        return 4;
      }
      if (lVar2 == 0x3eb) {
        return 6;
      }
      if (lVar2 == 0x3ec) {
        return 2;
      }
      if (lVar2 == 0x3ed) {
        return 1;
      }
      if (lVar2 == 0x3ee) {
        return 3;
      }
      if (lVar2 == 0x3ef) {
        return 7;
      }
      return 5;
    }
  }
  return 0;
}

