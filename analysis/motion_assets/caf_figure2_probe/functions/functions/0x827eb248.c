// rea decompile_all
// name: FUN_827eb248
// address: 0x827eb248
// body: available
// range: 0x827eb248-0x827eb3a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db54660a8314e2310d2b053f9677c92b4decc148b98c8cc9ebec204ae8f8f6b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure2_probe/seeds.tsv (sha256 403ae4075b606576f6a50cfed8066ec7901a894b0d4d4e7359f39cbb0342ea54: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_827eb248(int param_1)

{
  FUN_82efca20(param_1 + 0xe0,0,0xa0);
  *(undefined1 *)(param_1 + 0xe0) = 0x32;
  *(undefined1 *)(param_1 + 0xe1) = 0x32;
  *(undefined1 *)(param_1 + 0xe2) = 0x32;
  *(undefined1 *)(param_1 + 0x108) = 0x32;
  *(undefined1 *)(param_1 + 0x109) = 0x32;
  *(undefined1 *)(param_1 + 0x10a) = 0x32;
  *(undefined1 *)(param_1 + 0x130) = 0x32;
  *(undefined1 *)(param_1 + 0x131) = 0x32;
  *(undefined1 *)(param_1 + 0x132) = 0x32;
  *(undefined1 *)(param_1 + 0xe4) = 0x32;
  *(undefined1 *)(param_1 + 0xe5) = 0x32;
  *(undefined1 *)(param_1 + 0xe6) = 0x32;
  *(undefined1 *)(param_1 + 0x10c) = 0x32;
  *(undefined1 *)(param_1 + 0x10d) = 0x32;
  *(undefined1 *)(param_1 + 0x10e) = 0x32;
  *(undefined1 *)(param_1 + 0x134) = 0x32;
  *(undefined1 *)(param_1 + 0x135) = 0x32;
  *(undefined1 *)(param_1 + 0x136) = 0x32;
  *(undefined1 *)(param_1 + 0xe8) = 0x32;
  *(undefined1 *)(param_1 + 0xe9) = 0x32;
  *(undefined1 *)(param_1 + 0xea) = 0x32;
  *(undefined1 *)(param_1 + 0x110) = 0x32;
  *(undefined1 *)(param_1 + 0x111) = 0x32;
  *(undefined1 *)(param_1 + 0x112) = 0x32;
  *(undefined1 *)(param_1 + 0x138) = 0x32;
  *(undefined1 *)(param_1 + 0x139) = 0x32;
  *(undefined1 *)(param_1 + 0x13a) = 0x32;
  *(undefined1 *)(param_1 + 0xec) = 0x32;
  *(undefined1 *)(param_1 + 0xed) = 0x32;
  *(undefined1 *)(param_1 + 0xee) = 0x32;
  *(undefined1 *)(param_1 + 0x114) = 0x32;
  *(undefined1 *)(param_1 + 0x115) = 0x32;
  *(undefined1 *)(param_1 + 0x116) = 0x32;
  *(undefined1 *)(param_1 + 0x13c) = 0x32;
  *(undefined1 *)(param_1 + 0x13d) = 0x32;
  *(undefined1 *)(param_1 + 0x13e) = 0x32;
  *(undefined1 *)(param_1 + 0xf0) = 0x32;
  *(undefined1 *)(param_1 + 0xf1) = 0x32;
  *(undefined1 *)(param_1 + 0xf2) = 0x32;
  *(undefined1 *)(param_1 + 0x118) = 0x32;
  *(undefined1 *)(param_1 + 0x119) = 0x32;
  *(undefined1 *)(param_1 + 0x11a) = 0x32;
  *(undefined1 *)(param_1 + 0x140) = 0x32;
  *(undefined1 *)(param_1 + 0x141) = 0x32;
  *(undefined1 *)(param_1 + 0x142) = 0x32;
  *(undefined1 *)(param_1 + 0xf4) = 0x32;
  *(undefined1 *)(param_1 + 0xf5) = 0x32;
  *(undefined1 *)(param_1 + 0xf6) = 0x32;
  *(undefined1 *)(param_1 + 0x11c) = 0x32;
  *(undefined1 *)(param_1 + 0x11d) = 0x32;
  *(undefined1 *)(param_1 + 0x11e) = 0x32;
  *(undefined1 *)(param_1 + 0x144) = 0x32;
  *(undefined1 *)(param_1 + 0x145) = 0x32;
  *(undefined1 *)(param_1 + 0x146) = 0x32;
  *(undefined1 *)(param_1 + 0xf8) = 0x32;
  *(undefined1 *)(param_1 + 0xf9) = 0x32;
  *(undefined1 *)(param_1 + 0xfa) = 0x32;
  *(undefined1 *)(param_1 + 0x120) = 0x32;
  *(undefined1 *)(param_1 + 0x121) = 0x32;
  *(undefined1 *)(param_1 + 0x122) = 0x32;
  *(undefined1 *)(param_1 + 0x148) = 0x32;
  *(undefined1 *)(param_1 + 0x149) = 0x32;
  *(undefined1 *)(param_1 + 0x14a) = 0x32;
  *(undefined1 *)(param_1 + 0xfc) = 0x32;
  *(undefined1 *)(param_1 + 0xfd) = 0x32;
  *(undefined1 *)(param_1 + 0xfe) = 0x32;
  *(undefined1 *)(param_1 + 0x124) = 0x32;
  *(undefined1 *)(param_1 + 0x125) = 0x32;
  *(undefined1 *)(param_1 + 0x126) = 0x32;
  *(undefined1 *)(param_1 + 0x14c) = 0x32;
  *(undefined1 *)(param_1 + 0x14d) = 0x32;
  *(undefined1 *)(param_1 + 0x14e) = 0x32;
  *(undefined1 *)(param_1 + 0x100) = 0x32;
  *(undefined1 *)(param_1 + 0x101) = 0x32;
  *(undefined1 *)(param_1 + 0x102) = 0x32;
  *(undefined1 *)(param_1 + 0x128) = 0x32;
  *(undefined1 *)(param_1 + 0x129) = 0x32;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

