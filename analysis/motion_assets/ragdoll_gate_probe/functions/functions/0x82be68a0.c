// rea decompile_all
// name: FUN_82be68a0
// address: 0x82be68a0
// body: available
// range: 0x82be68a0-0x82be699f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82be68a0(void)

{
  int iVar1;
  int iVar3;
  undefined8 uVar2;
  byte *pbVar4;
  int *piVar5;
  uint uVar6;
  int iVar7;
  
  iVar3 = FUN_82efc8fc();
  pbVar4 = (byte *)(iVar3 + 0xd414);
  if ((*pbVar4 & 0x40) == 0) {
    uVar2 = 0;
  }
  else {
    uVar6 = 0;
    iVar7 = iVar3 + 0xd5d0;
    piVar5 = (int *)(iVar3 + 0x114);
    do {
      if (((-1 < (int)uVar6) && ((int)uVar6 < 0x1b)) && (*piVar5 != -1)) {
        iVar1 = *(int *)(*(int *)(*(int *)(iVar3 + 0xc) + 0x20) + *piVar5 * 4);
        if (-1 < iVar1) {
          iVar1 = *(int *)(iVar1 * 4 + *(int *)(*(int *)(iVar3 + 0xc) + 8));
          if (iVar1 != 0) {
            func_0x825a0a90(iVar1);
            (**(code **)(*(int *)(iVar1 + 0xe0) + 0x40))(iVar1 + 0xe0,iVar7 + -0x1b0);
            func_0x825a0a90(iVar1);
            (**(code **)(*(int *)(iVar1 + 0xe0) + 0x44))(iVar1 + 0xe0,iVar7);
          }
        }
      }
      uVar6 = uVar6 + 1;
      piVar5 = piVar5 + 1;
      iVar7 = iVar7 + 0x10;
    } while (uVar6 < 0x1b);
    uVar2 = 1;
    *pbVar4 = *pbVar4 & 0xbf;
  }
  return uVar2;
}

