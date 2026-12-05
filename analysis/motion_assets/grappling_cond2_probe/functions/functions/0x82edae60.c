// rea decompile_all
// name: FUN_82edae60
// address: 0x82edae60
// body: available
// range: 0x82edae60-0x82edaf9f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: cbd60f5649f6c469191a9c7a691f627da6f6edf8b02aabd95b37a8d1029af878
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/grappling_cond2_probe/seeds.tsv (sha256 cafb3306804a5b5dffa73176a84fba8dfe8f934fed8880337579cac6fc0a3131: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_82edae60(int *param_1,int param_2,int param_3,longlong param_4,int param_5,int param_6)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  int *piVar5;
  
  if ((-1 < param_5) && (param_5 < 4)) {
    uVar3 = (uint)(param_3 == 0x1e);
    if ((param_4 - 1U & 0xffffffff) < 7) {
      bVar1 = (int)(param_4 - 1U) != 0;
      if (param_4 == 2 && bVar1) {
        uVar3 = 2;
      }
      else if (param_4 == 3 && bVar1) {
        uVar3 = 3;
      }
      else if (param_4 == 4 && bVar1) {
        uVar3 = 4;
      }
      else if (param_4 == 5 && bVar1) {
        uVar3 = 5;
      }
      else if (param_4 == 6 && bVar1) {
        uVar3 = 6;
      }
      else if (bVar1) {
        uVar3 = 7;
      }
      else {
        uVar3 = 1;
      }
    }
    iVar2 = (uVar3 * 4 + param_5) * 0x30;
    if ((&DAT_8333e0dc)[iVar2] != '\0') {
      return (int *)(iVar2 + -0x7ccc1f48);
    }
  }
  piVar5 = (int *)0x0;
  if (*param_1 == 0) {
    return (int *)0x0;
  }
  uVar3 = 0;
  if (param_1[1] != 0) {
    iVar2 = 0;
    do {
      piVar4 = (int *)(iVar2 + *param_1);
      if (piVar4[1] == param_3) {
        if ((*piVar4 == param_2) && (piVar4[3] <= param_6)) {
          piVar5 = piVar4;
        }
      }
      else if (piVar5 != (int *)0x0) {
        return piVar5;
      }
      uVar3 = uVar3 + 1;
      iVar2 = iVar2 + 0x30;
    } while (uVar3 < (uint)param_1[1]);
  }
  return piVar5;
}

