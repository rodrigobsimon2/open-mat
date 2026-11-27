// rea decompile_all
// name: FUN_829b5918
// address: 0x829b5918
// body: available
// range: 0x829b5918-0x829b5a7b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_829b5918(void)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  
  piVar4 = (int *)FUN_82efc90c();
  iVar3 = DAT_833dfa84;
  if ((piVar4[0x571] != 0) && (piVar1 = (int *)piVar4[4], piVar1 != (int *)0x0)) {
    (**(code **)(*piVar1 + 0x170))(piVar1);
    iVar5 = func_0x8279f778();
    uVar2 = *(uint *)(iVar5 + 0xc);
    if ((uVar2 & 0x100) == 0) {
      if ((uVar2 & DAT_83322404) == 0) {
        if ((uVar2 & DAT_83322408) == 0) {
          func_0x8299fa90(piVar4);
        }
        else {
          piVar4[0x570] = 1;
          if (iVar3 != 0) {
            FUN_827d26f8(iVar3,0xadf721a,3);
          }
          (**(code **)(*piVar4 + 0x5c))(piVar4);
          piVar4[0x571] = 0;
        }
      }
      else {
        piVar4[0x56f] = 1;
        if (iVar3 != 0) {
          FUN_827d26f8(iVar3,0x3e2ab9ba,3);
        }
        (**(code **)(*piVar4 + 0x5c))(piVar4);
        piVar4[0x571] = 0;
      }
    }
    else {
      piVar4[0x56e] = 1;
      piVar4[0x571] = 0;
      (**(code **)(*piVar1 + 0xd4))(piVar1,0);
      (**(code **)(*piVar4 + 0x5c))(piVar4);
    }
  }
  return;
}

