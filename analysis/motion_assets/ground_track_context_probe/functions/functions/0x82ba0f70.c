// rea decompile_all
// name: FUN_82ba0f70
// address: 0x82ba0f70
// body: available
// range: 0x82ba0f70-0x82ba108b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 55b13a24a84821d22f5db527c11e05cd6f3d625450028d76530897ce56515bba
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_track_context_probe/seeds.tsv (sha256 27ed2b4bac2d51cdeb7d3f7e745eb789b4cea4fba82b09f02b30b6027ec6fb7f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82ba0f70(int param_1)

{
  short sVar1;
  int iVar2;
  undefined1 auStack_60 [80];
  
  if (((((*(int *)(param_1 + 0xef0) == 0) && (*(int *)(param_1 + 0xef8) == 0)) &&
       (*(int *)(param_1 + 0xf00) == 0)) &&
      (((*(int *)(param_1 + 0xf04) == 0 && (*(int *)(param_1 + 0xf08) == 0)) &&
       ((*(int *)(param_1 + 0xf0c) == 0 &&
        ((*(int *)(param_1 + 0x3f04) == 0 &&
         (iVar2 = *(int *)(param_1 + 0x6ee4), *(int *)(iVar2 + 0x580) == 0)))))))) &&
     (*(int *)(iVar2 + 0x57c) == 0)) {
    FUN_82efcac0(auStack_60,iVar2 + 0x330,0x50);
    iVar2 = func_0x822c1278(param_1,auStack_60);
    if (((iVar2 == 0) ||
        (((((sVar1 = *(short *)(iVar2 + 10), sVar1 != 0x25e && (sVar1 != 0x26e)) && (sVar1 != 0x25f)
           ) && ((sVar1 != 0x26b && (*(short *)(iVar2 + 8) != 0x206)))) &&
         ((*(short *)(iVar2 + 6) != 0x44e && (*(short *)(iVar2 + 8) != 0x204)))))) &&
       (iVar2 = func_0x82b95f50(), iVar2 == 0)) {
      return 1;
    }
  }
  return 0;
}

