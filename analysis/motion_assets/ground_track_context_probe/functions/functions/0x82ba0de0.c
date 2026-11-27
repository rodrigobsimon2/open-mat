// rea decompile_all
// name: entry
// address: 0x82ba0de0
// body: available
// range: 0x82ba0de0-0x82ba0f6f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 55b13a24a84821d22f5db527c11e05cd6f3d625450028d76530897ce56515bba
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_track_context_probe/seeds.tsv (sha256 27ed2b4bac2d51cdeb7d3f7e745eb789b4cea4fba82b09f02b30b6027ec6fb7f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 entry(void)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  double dVar6;
  
  iVar3 = FUN_82efc90c();
  iVar4 = func_0x822c1278(iVar3,(ulonglong)*(uint *)(iVar3 + 0x6ee4) + 0x330);
  if (iVar4 != 0) {
    sVar1 = *(short *)(iVar4 + 4);
    if (sVar1 == 400) {
      return 0;
    }
    if (sVar1 == 0x191) {
      return 0;
    }
    if (sVar1 == 0x192) {
      return 0;
    }
    if (sVar1 == 0x193) {
      return 0;
    }
    if (sVar1 == 0x196) {
      return 0;
    }
  }
  iVar5 = func_0x82b95fe8(iVar4);
  if (iVar5 != 0) {
    return 0;
  }
  if (iVar4 != 0) {
    if (*(short *)(iVar4 + 4) == 0x14) {
      return 0;
    }
    if (*(short *)(iVar4 + 4) == 0x18) {
      return 0;
    }
    sVar1 = *(short *)(iVar4 + 6);
    if (sVar1 == 0x192) {
      return 0;
    }
    if (sVar1 == 0x19e) {
      return 0;
    }
    if (sVar1 == 0x19f) {
      return 0;
    }
    sVar1 = *(short *)(iVar4 + 8);
    if (sVar1 == 0x196) {
      return 0;
    }
    if (sVar1 == 0x197) {
      return 0;
    }
    sVar2 = *(short *)(iVar4 + 10);
    if (sVar2 == 0x25e) {
      return 0;
    }
    if (sVar2 == 0x26e) {
      return 0;
    }
    if (sVar2 == 0x25f) {
      return 0;
    }
    if (sVar2 == 0x26b) {
      return 0;
    }
    if (sVar1 == 0x206) {
      return 0;
    }
  }
  if (*(int *)(iVar3 + 0x6c38) != 0) {
    if (iVar4 == 0) goto LAB_82ba0f28;
    if (*(short *)(iVar4 + 10) == 400) {
      return 0;
    }
  }
  if (iVar4 != 0) {
    sVar1 = *(short *)(iVar4 + 4);
    if ((sVar1 == 4) && (*(short *)(iVar4 + 8) == 0x16)) {
      return 0;
    }
    if (sVar1 == 0xd) {
      return 0;
    }
    if (sVar1 == 0xe) {
      return 0;
    }
  }
LAB_82ba0f28:
  iVar4 = func_0x82b95d50(iVar4);
  if (iVar4 == 0) {
    return 1;
  }
  dVar6 = (double)(**(code **)(**(int **)(iVar3 + 0x6ee4) + 0x30))(*(int **)(iVar3 + 0x6ee4),0x23);
  if ((double)*(float *)(*(int *)(iVar3 + 0x6ee4) + 0x30) < dVar6) {
    return 0;
  }
  return 1;
}

