// rea decompile_all
// name: FUN_82d71788
// address: 0x82d71788
// body: available
// range: 0x82d71788-0x82d71a0f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fbfae1d891b8da7dd8fc7d544db958ba7c177f762a5cc8ba907cf3cf77288d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_lookup_probe/seeds.tsv (sha256 531dbe140b5c71a1b9d8847e1807a6b354462d484f03f8c31371101a6e115625: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82d71788(int param_1)

{
  if (param_1 < 10) {
    if (0x13 < param_1) goto LAB_82d717a8;
    if (0x1d < param_1) goto LAB_82d717c0;
    if (0x27 < param_1) goto LAB_82d717d8;
    if (0x31 < param_1) goto LAB_82d717f0;
  }
  else {
    if (param_1 < 0x14) {
      return 0xffffffffffffffff;
    }
LAB_82d717a8:
    if (param_1 < 0x1e) {
      return 0xffffffffffffffff;
    }
LAB_82d717c0:
    if (param_1 < 0x28) {
      return 0xffffffffffffffff;
    }
LAB_82d717d8:
    if (param_1 < 0x32) {
      return 0xffffffffffffffff;
    }
LAB_82d717f0:
    if (param_1 < 0x3c) {
      return 0xffffffffffffffff;
    }
  }
  if ((-1 < param_1) && (param_1 < 10)) {
    return 0xffffffffffffffff;
  }
  if (param_1 < 0x46) {
    if (0x4f < param_1) goto LAB_82d71828;
    if (0x59 < param_1) goto LAB_82d71840;
    if (99 < param_1) goto LAB_82d71858;
    if (0x6d < param_1) goto LAB_82d71870;
  }
  else {
    if (param_1 < 0x50) {
      return 0;
    }
LAB_82d71828:
    if (param_1 < 0x5a) {
      return 0;
    }
LAB_82d71840:
    if (param_1 < 100) {
      return 0;
    }
LAB_82d71858:
    if (param_1 < 0x6e) {
      return 0;
    }
LAB_82d71870:
    if (param_1 < 0x78) {
      return 0;
    }
  }
  if ((0x3b < param_1) && (param_1 < 0x46)) {
    return 0;
  }
  if (param_1 < 0xfa) {
    if (0x103 < param_1) goto LAB_82d718a8;
    if (0x10d < param_1) goto LAB_82d718c0;
    if (0x117 < param_1) goto LAB_82d718d8;
    if (0x121 < param_1) goto LAB_82d718f0;
  }
  else {
    if (param_1 < 0x104) {
      return 1;
    }
LAB_82d718a8:
    if (param_1 < 0x10e) {
      return 1;
    }
LAB_82d718c0:
    if (param_1 < 0x118) {
      return 1;
    }
LAB_82d718d8:
    if (param_1 < 0x122) {
      return 1;
    }
LAB_82d718f0:
    if (param_1 < 300) {
      return 1;
    }
  }
  if ((0xef < param_1) && (param_1 < 0xfa)) {
    return 1;
  }
  if (param_1 < 0xbe) {
    if (199 < param_1) goto LAB_82d71928;
    if (0xd1 < param_1) goto LAB_82d71940;
    if (0xdb < param_1) goto LAB_82d71958;
    if (0xe5 < param_1) goto LAB_82d71970;
  }
  else {
    if (param_1 < 200) {
      return 3;
    }
LAB_82d71928:
    if (param_1 < 0xd2) {
      return 3;
    }
LAB_82d71940:
    if (param_1 < 0xdc) {
      return 3;
    }
LAB_82d71958:
    if (param_1 < 0xe6) {
      return 3;
    }
LAB_82d71970:
    if (param_1 < 0xf0) {
      return 3;
    }
  }
  if ((0xb3 < param_1) && (param_1 < 0xbe)) {
    return 3;
  }
  if (param_1 < 0x82) {
    if (0x8b < param_1) goto LAB_82d719a8;
    if (0x95 < param_1) goto LAB_82d719c0;
    if (0x9f < param_1) goto LAB_82d719d8;
    if (param_1 < 0xaa) goto LAB_82d719f8;
  }
  else {
    if (param_1 < 0x8c) {
      return 2;
    }
LAB_82d719a8:
    if (param_1 < 0x96) {
      return 2;
    }
LAB_82d719c0:
    if (param_1 < 0xa0) {
      return 2;
    }
LAB_82d719d8:
    if (param_1 < 0xaa) {
      return 2;
    }
  }
  if (param_1 < 0xb4) {
    return 2;
  }
LAB_82d719f8:
  if ((0x77 < param_1) && (param_1 < 0x82)) {
    return 2;
  }
  return 0xffffffffffffffff;
}

