// rea decompile_all
// name: FUN_82e31530
// address: 0x82e31530
// body: available
// range: 0x82e31530-0x82e3165b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0530d65d02b0d1ffc0597cffc97e7f1064e07c598c3304b2d4040188dd9c509e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/limb_ik_probe/seeds.tsv (sha256 46890a32751cea1e9eb32d2e9be911c7f14806accd341b62bb550085465a20d2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82e31530(int param_1)

{
  int iVar1;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined4 uStack_94;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined1 auStack_60 [80];
  
  if (param_1 != 0) {
    uStack_a8 = 0;
    uStack_b0 = 0xffffffff;
    uStack_90 = 8;
    uStack_a0 = 0;
    uStack_8c = 1;
    uStack_94 = 0;
    uStack_ac = 2;
    uStack_a4 = 0xffffffff;
    uStack_9c = 0;
    uStack_98 = 0;
    uStack_88 = 0;
    uStack_84 = 0xffffffff;
    uStack_80 = 0;
    uStack_7c = 0;
    uStack_78 = 0;
    uStack_74 = 0xffffffff;
    uStack_70 = 0xffffffff;
    uStack_6c = 0xffffffff;
    uStack_68 = 0;
    uStack_64 = 0;
    iVar1 = func_0x82b9ee90(param_1,10,&uStack_b0,1,1);
    if (iVar1 != 0) {
      FUN_82efcac0(auStack_60,(ulonglong)*(uint *)(param_1 + 0x6f14) + 0x330,0x50);
      iVar1 = func_0x822c1278(param_1,auStack_60);
      if ((iVar1 != 0) && (*(short *)(iVar1 + 6) == 0x44d)) {
        return 1;
      }
    }
    iVar1 = func_0x822c1278(param_1,param_1 + 0x59d4);
    if ((iVar1 != 0) && (*(short *)(iVar1 + 6) == 0x44d)) {
      return 1;
    }
  }
  return 0;
}

