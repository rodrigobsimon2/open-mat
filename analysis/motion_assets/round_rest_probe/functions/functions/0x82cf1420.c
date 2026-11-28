// rea decompile_all
// name: FUN_82cf1420
// address: 0x82cf1420
// body: available
// range: 0x82cf1420-0x82cf1543 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2b4895d64b3263dd4592e38dc557eaafa2ba2b7eeb106e303d0a6e94041c315f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest_probe/seeds.tsv (sha256 046195926b4c22ac094930d73c667c68c6adc7e696e5b35323b420adfaf24d85: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf1420(void)

{
  int *piVar1;
  int iVar2;
  code *local_a0 [6];
  undefined4 local_88;
  code *local_84;
  undefined4 local_80;
  code *local_7c;
  code *local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  code *local_60;
  
  piVar1 = (int *)FUN_82efc8f4();
  local_a0[0] = FUN_82cec338;
  local_a0[1] = (code *)0x82cec6b0;
  local_a0[2] = (code *)0x82ce9ff8;
  local_a0[3] = (code *)0x82ceff88;
  local_a0[4] = (code *)0x82cf0870;
  local_a0[5] = FUN_82cea190;
  local_88 = 0x82cec888;
  local_84 = FUN_82ceca28;
  local_80 = 0x82cecc70;
  local_7c = FUN_82ced0a0;
  local_78 = FUN_82cea650;
  local_74 = 0x82cead30;
  local_70 = 0x82cf0b00;
  local_6c = 0x82ced320;
  local_68 = 0x82cf0cc0;
  local_64 = 0x82cf0f40;
  local_60 = FUN_82cf1340;
  while( true ) {
    iVar2 = *(int *)(*piVar1 + 0x3d10);
    if (iVar2 < 100) {
      return;
    }
    if (0x74 < iVar2) break;
    iVar2 = (*local_a0[iVar2 + -100])(piVar1);
    if (iVar2 == 0) {
      return;
    }
  }
  return;
}

