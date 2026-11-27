// rea decompile_all
// name: entry
// address: 0x827d5e50
// body: available
// range: 0x827d5e50-0x827d5f57 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

{
  char **ppcVar1;
  ulonglong uVar2;
  char *pcStack_98;
  char *apcStack_94 [4];
  char *pcStack_84;
  char *pcStack_80;
  char *pcStack_7c;
  char *pcStack_78;
  char *pcStack_74;
  char *pcStack_70;
  char *pcStack_6c;
  char *pcStack_68;
  char *pcStack_64;
  char *pcStack_60;
  char *pcStack_5c;
  char *pcStack_58;
  
  FUN_82efc8f8();
  pcStack_98 = "";
  apcStack_94[0] = "UFC_AUDIO";
  apcStack_94[1] = "CROWD_BED";
  apcStack_94[2] = "RED_CORNER";
  apcStack_94[3] = "BLUE_CORNER";
  pcStack_84 = "RED_LEFT_FOOT";
  pcStack_80 = "BLUE_LEFT_FOOT";
  pcStack_7c = "RED_RIGHT_FOOT";
  pcStack_74 = "RED_BODY_MAT";
  pcStack_70 = "BLUE_BODY_MAT";
  pcStack_78 = "BLUE_RIGHT_FOOT";
  pcStack_6c = "RED_COLLIDE";
  pcStack_68 = "BLUE_COLLIDE";
  pcStack_64 = "RED_FIGHT_SFX";
  pcStack_60 = "BLUE_FIGHT_SFX";
  uVar2 = 3;
  pcStack_5c = "RED_HEAD_FANCE";
  ppcVar1 = &pcStack_98;
  pcStack_58 = "BLUE_HEAD_FANCE";
  do {
    ppcVar1 = ppcVar1 + 1;
    func_0x82f14ed8(uVar2,*ppcVar1);
    uVar2 = uVar2 + 1;
  } while ((uVar2 & 0xffffffff) < 0x13);
  return;
}

