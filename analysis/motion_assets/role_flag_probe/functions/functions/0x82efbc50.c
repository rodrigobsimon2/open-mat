// rea decompile_all
// name: FUN_82efbc50
// address: 0x82efbc50
// body: available
// range: 0x82efbc50-0x82efbe47 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62fceea403996ab7176db317392efe8192c49c846b799aa09a5f9680c7d21747
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/role_flag_probe/seeds.tsv (sha256 eff2d6c91f2aa94fb55d0a5d4006f5a37227e56cace29692955f5bb6129f52ac: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82efbc50(undefined8 param_1,longlong param_2,undefined8 param_3,undefined8 param_4)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  short *psVar6;
  int iVar7;
  short *psVar8;
  int iVar9;
  uint uStack_70;
  int iStack_6c;
  undefined1 auStack_68 [24];
  int aiStack_50 [20];
  
  puVar1 = (undefined4 *)FUN_82efc900();
  *puVar1 = 0xffffffff;
  piVar2 = (int *)param_2;
  if (*piVar2 != 0) {
    iStack_6c = 0;
    func_0x82b9cb50(&uStack_70,param_4);
    iVar5 = iStack_6c / 10 + (iStack_6c >> 0x1f);
    uStack_70 = ((iStack_6c + ((iVar5 - (iVar5 >> 0x1f)) * 5 & 0x7fffffffU) * -2) * 0x10 |
                iStack_6c / 10 & 0xfU) << 0x18 | uStack_70 & 0xffffff;
    func_0x8224e3b0(&uStack_70,auStack_68);
    iVar7 = 0;
    iVar5 = piVar2[5];
    iVar3 = 0;
    piVar4 = aiStack_50;
    do {
      param_2 = param_2 + 4;
      iVar9 = 0;
      psVar6 = (short *)(iVar7 * 8 + *(int *)param_2);
      if (iVar5 < 1) {
        return puVar1;
      }
      psVar8 = psVar6;
      while ((int)*psVar8 != *piVar4) {
        iVar9 = iVar9 + 1;
        psVar8 = psVar8 + 4;
        if (iVar5 <= iVar9) {
          return puVar1;
        }
      }
      psVar6 = psVar6 + iVar9 * 4;
      if (psVar6 == (short *)0x0) {
        return puVar1;
      }
      iVar3 = iVar3 + 1;
      iVar7 = (int)psVar6[2];
      iVar5 = (int)psVar6[3];
      piVar4 = piVar4 + 1;
    } while (iVar3 < 4);
    *puVar1 = *(undefined4 *)(iVar7 * 4 + piVar2[9]);
  }
  return puVar1;
}

