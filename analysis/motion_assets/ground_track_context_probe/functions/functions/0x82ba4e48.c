// rea decompile_all
// name: FUN_82ba4e48
// address: 0x82ba4e48
// body: available
// range: 0x82ba4e48-0x82ba4fe7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 55b13a24a84821d22f5db527c11e05cd6f3d625450028d76530897ce56515bba
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_track_context_probe/seeds.tsv (sha256 27ed2b4bac2d51cdeb7d3f7e745eb789b4cea4fba82b09f02b30b6027ec6fb7f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_82ba4e48(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar4 = FUN_82efc908();
  iVar2 = *(int *)(iVar4 + 0x6ee4);
  iVar3 = *(int *)(iVar4 + 0x6f14);
  iVar5 = func_0x822c1278(iVar4,iVar2 + 0x330);
  if ((*(int *)(iVar3 + 0x88) == 0) && (*(int *)(iVar4 + 0x5ddc) == 0)) {
    iVar4 = func_0x822c1278(iVar4,iVar3 + 0x330);
  }
  else {
    iVar4 = 0;
  }
  iVar7 = iVar2;
  if (((((iVar5 == 0) || ((*(short *)(iVar5 + 10) != 0x25e && (*(short *)(iVar5 + 10) != 0x26e))))
       && ((iVar7 = iVar3, iVar4 == 0 ||
           ((*(short *)(iVar4 + 10) != 0x25e && (*(short *)(iVar4 + 10) != 0x26e)))))) &&
      (((iVar5 == 0 ||
        ((((sVar1 = *(short *)(iVar5 + 8), iVar7 = iVar2, sVar1 != 0x203 && (sVar1 != 0x204)) &&
          (sVar1 != 0x201)) && ((sVar1 != 0x209 && (sVar1 != 0x202)))))) &&
       ((((iVar4 == 0 ||
          (((sVar1 = *(short *)(iVar4 + 8), iVar7 = iVar3, sVar1 != 0x203 && (sVar1 != 0x204)) &&
           ((sVar1 != 0x201 && ((sVar1 != 0x209 && (sVar1 != 0x202)))))))) &&
         (iVar6 = func_0x82b95fa0(iVar5), iVar7 = iVar2, iVar6 == 0)) &&
        ((iVar6 = func_0x82b95fa0(iVar4), iVar7 = iVar3, iVar6 == 0 &&
         ((iVar5 == 0 ||
          (((*(short *)(iVar5 + 4) != 3 || (iVar7 = iVar2, *(short *)(iVar5 + 6) == 0x12)) &&
           (iVar7 = iVar2, *(short *)(iVar5 + 8) != 0x1fe)))))))))))) &&
     ((iVar4 == 0 ||
      (((*(short *)(iVar4 + 4) != 3 || (iVar7 = iVar3, *(short *)(iVar4 + 6) == 0x12)) &&
       (iVar7 = iVar3, *(short *)(iVar4 + 8) != 0x1fe)))))) {
    iVar7 = 0;
  }
  return iVar7;
}

