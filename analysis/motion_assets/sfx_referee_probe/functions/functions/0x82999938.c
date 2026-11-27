// rea decompile_all
// name: FUN_82999938
// address: 0x82999938
// body: available
// range: 0x82999938-0x82999af3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82999938(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined8 uVar5;
  
  iVar4 = FUN_82efc90c();
  iVar3 = DAT_833c80c0;
  uVar1 = *(uint *)(iVar4 + 0x19f0);
  uVar5 = 0;
  if (uVar1 < 7) {
    if (uVar1 == 1) {
      func_0x82995d88(iVar4,*(int *)(iVar4 + 0x184c),
                      *(undefined4 *)((*(int *)(iVar4 + 0x184c) + 0x5bc) * 4 + iVar4));
      func_0x82995f08(iVar4,*(undefined4 *)(iVar4 + 0x184c));
      *(undefined4 *)(iVar4 + 0x19f0) = 6;
      FUN_827d26f8(DAT_833dfa84,0x53572b06,3);
      uVar5 = 0;
    }
    else if (uVar1 == 2) {
      if (*(int *)(iVar4 + 0x1a44) == 0) {
        func_0x82997bb0(iVar4);
        func_0x82997c88(iVar4);
        *(undefined4 *)(iVar4 + 0x1864) = 0;
        uVar5 = 0;
        *(undefined4 *)(iVar4 + 0x19f0) = 3;
      }
    }
    else if (uVar1 == 3) {
      iVar2 = *(int *)(iVar4 + 0x1864);
      *(int *)(iVar4 + 0x1864) = iVar2 + 1;
      if (iVar3 <= iVar2) {
        *(undefined4 *)(iVar4 + 0x1864) = 0;
        uVar5 = 0;
        *(undefined4 *)(iVar4 + 0x19f0) = 4;
      }
    }
    else if (uVar1 == 4) {
      *(undefined4 *)(iVar4 + 0x185c) = 0;
      uVar5 = 1;
      *(undefined4 *)(iVar4 + 0x1860) = 0;
      *(undefined4 *)(iVar4 + 0x19f0) = 0;
    }
    else if (uVar1 == 5) {
      iVar2 = *(int *)(iVar4 + 0x1864);
      *(int *)(iVar4 + 0x1864) = iVar2 + 1;
      if (iVar3 <= iVar2) {
        *(undefined4 *)(iVar4 + 0x1864) = 0;
        uVar5 = 0;
        *(undefined4 *)(iVar4 + 0x19f0) = 1;
      }
    }
    else if (uVar1 == 0) {
      *(undefined4 *)(iVar4 + 0x1864) = 0;
      *(undefined4 *)(iVar4 + 0x185c) = 1;
      *(undefined4 *)(iVar4 + 0x1860) = 1;
      func_0x82997ee8(iVar4,0);
      uVar5 = 0;
      *(undefined4 *)(iVar4 + 0x19f0) = 5;
    }
    else {
      iVar2 = *(int *)(iVar4 + 0x1864);
      *(int *)(iVar4 + 0x1864) = iVar2 + 1;
      if (iVar3 <= iVar2) {
        *(undefined4 *)(iVar4 + 0x1864) = 0;
        uVar5 = 0;
        *(undefined4 *)(iVar4 + 0x19f0) = 2;
      }
    }
  }
  return uVar5;
}

