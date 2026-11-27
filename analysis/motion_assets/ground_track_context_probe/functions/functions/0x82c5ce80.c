// rea decompile_all
// name: FUN_82c5ce80
// address: 0x82c5ce80
// body: available
// range: 0x82c5ce80-0x82c5cf83 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 55b13a24a84821d22f5db527c11e05cd6f3d625450028d76530897ce56515bba
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_track_context_probe/seeds.tsv (sha256 27ed2b4bac2d51cdeb7d3f7e745eb789b4cea4fba82b09f02b30b6027ec6fb7f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82c5ce80(int param_1)

{
  undefined8 uVar1;
  int iVar2;
  int iVar3;
  undefined1 auStack_70 [4];
  int local_6c;
  
  FUN_82efcac0(auStack_70,(ulonglong)*(uint *)(param_1 + 0x6ee4) + 0x330,0x50);
  if (local_6c == 3) {
    uVar1 = func_0x82b9c7e8(param_1,auStack_70);
    iVar2 = func_0x82b97330(param_1,uVar1);
  }
  else {
    uVar1 = func_0x82b994e8();
    iVar2 = func_0x82b99578(param_1,uVar1);
  }
  if ((DAT_83574a08 == 0) || (*(int *)(DAT_83574a08 + 0x3d10) == -1)) {
    if (iVar2 != 0) {
      if (((((*(short *)(iVar2 + 4) == 3) || (*(short *)(iVar2 + 8) == 0x1fa)) ||
           (*(short *)(iVar2 + 10) == 0x25e)) || (*(short *)(iVar2 + 10) == 0x26e)) &&
         (iVar3 = func_0x82c8be48(param_1), *(int *)(iVar3 + 0x15c) != 0)) goto LAB_82c5cf04;
      if (*(short *)(iVar2 + 4) == 0x15) {
        return 0;
      }
    }
    uVar1 = 1;
  }
  else {
LAB_82c5cf04:
    uVar1 = 0;
  }
  return uVar1;
}

