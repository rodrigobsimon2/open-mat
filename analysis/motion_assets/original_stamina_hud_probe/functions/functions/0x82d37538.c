// rea decompile_all
// name: FUN_82d37538
// address: 0x82d37538
// body: available
// range: 0x82d37538-0x82d3767b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 54c635a1776c357a5c0e1cca02a16ab5b349e84b7f3f6134df8f2ab6e05a86ba
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/original_stamina_hud_probe/seeds.tsv (sha256 a68c9fdafd8cf02aef128c144bdcdc03b28593dea3706154225c5c81858bb42b: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d37538(int *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  float fVar1;
  int iVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  
  dVar4 = 0.0;
  if (param_1[0x8f] == 0) {
    if ((DAT_83574902 != '\x01') && (DAT_83574902 != '\x02')) {
      iVar2 = *(int *)(DAT_83574a08 + 0x17c);
      goto LAB_82d375cc;
    }
  }
  else if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
    iVar2 = *(int *)(DAT_83574a08 + 0x17c);
    goto LAB_82d375cc;
  }
  iVar2 = *(int *)(DAT_83574a08 + 0x180);
LAB_82d375cc:
  dVar3 = dVar4;
  if (iVar2 != 0) {
    fVar1 = 1.0 / *(float *)(iVar2 + 0xf10);
    dVar5 = -(double)(*(float *)(iVar2 + 0xf20) * fVar1 - 1.0);
    dVar3 = -(double)(*(float *)(iVar2 + 0xf1c) * fVar1 - 1.0);
    if ((0.0 <= dVar5) && (dVar4 = dVar5, 1.0 < dVar5)) {
      dVar4 = 1.0;
    }
  }
  (**(code **)(*param_1 + 0x44))(dVar3,param_1,0xffffffffffffffff,0xffffffff8214db1c,param_4,0,0);
  (**(code **)(*param_1 + 0x44))(dVar4,param_1,0xffffffffffffffff,0xffffffff8214db14,*param_1,0,0);
  return;
}

