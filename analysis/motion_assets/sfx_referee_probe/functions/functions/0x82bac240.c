// rea decompile_all
// name: FUN_82bac240
// address: 0x82bac240
// body: available
// range: 0x82bac240-0x82bac3ab inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bac240(undefined8 param_1,int param_2)

{
  bool bVar1;
  uint uVar2;
  ulonglong uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  
  FUN_82efc904();
  uVar5 = 0xfffffffffff72b60;
  uVar4 = uVar5;
  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
LAB_82bac2f0:
    func_0x827d5d38(*(undefined4 *)(DAT_833dfa84 + 0x48),0xffffffff9a0842ce,uVar4);
  }
  else {
    uVar3 = func_0x82c34e88((*(int *)(&DAT_835420d0 + param_2 * 0x50e8) << 0x15) >> 0x18);
    if ((uVar3 & 0xffffffff) < 5) {
      bVar1 = (int)uVar3 != 0;
      if (uVar3 == 1 && bVar1) {
        uVar4 = 0xffffffffd9628696;
      }
      else if (uVar3 != 2 || !bVar1) {
        if (uVar3 == 3 && bVar1) {
          uVar4 = 0xffffffffd486b84c;
        }
        else if (bVar1) {
          uVar4 = 0xffffffffd8e41d2e;
        }
        else {
          uVar4 = 0x3c9204df;
        }
      }
      goto LAB_82bac2f0;
    }
  }
  uVar2 = *(uint *)(&DAT_83542188 + param_2 * 0x50e8) >> 0x1d;
  if (5 < uVar2 - 1) goto LAB_82bac390;
  if (uVar2 == 2) {
    bVar1 = DAT_835748f4 == 0;
LAB_82bac388:
    uVar5 = 0xfffffffffff72b60;
    if (!bVar1) goto LAB_82bac390;
  }
  else {
    if (uVar2 == 3) {
      bVar1 = DAT_835748f4 == 5;
      goto LAB_82bac388;
    }
    if (uVar2 == 4) {
      bVar1 = DAT_835748f4 == 6;
      goto LAB_82bac388;
    }
    if (uVar2 != 5) {
      if (uVar2 == 1) {
        if (((DAT_835748f4 == 1) || (DAT_835748f4 == 2)) || (DAT_835748f4 == 7)) goto LAB_82bac38c;
        bVar1 = DAT_835748f4 == 3;
      }
      else {
        bVar1 = DAT_835748f4 == 0x14;
      }
      goto LAB_82bac388;
    }
  }
LAB_82bac38c:
  uVar5 = 0xffffffffd486b84c;
LAB_82bac390:
  func_0x827d5d38(*(undefined4 *)(DAT_833dfa84 + 0x48),0x6aa03adc,uVar5);
  return;
}

