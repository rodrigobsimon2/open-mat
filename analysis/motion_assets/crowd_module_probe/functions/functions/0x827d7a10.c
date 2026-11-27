// rea decompile_all
// name: FUN_827d7a10
// address: 0x827d7a10
// body: available
// range: 0x827d7a10-0x827d7b8b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827d7a10(int param_1,uint param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  undefined2 uVar3;
  undefined4 *puVar4;
  
  if (*(int *)(param_1 + 4) != 1) {
    return;
  }
  if (param_2 < 0x8b1e527c) {
    if (param_2 == 0x8b1e527b) {
LAB_827d7ac8:
      param_2 = 0xd3f83e78;
      goto LAB_827d7ae4;
    }
    if (0x5126c22a < param_2) {
      if (param_2 == 0x53572b06) {
        return;
      }
      if (param_2 == 0x6fa00578) {
        param_2 = 0xf3cbfd78;
      }
      goto LAB_827d7ae4;
    }
    if (param_2 == 0x5126c22a) {
      return;
    }
    if (param_2 == 0xa16fe4e) {
      param_2 = 0x5973c9ce;
      goto LAB_827d7ae4;
    }
    uVar2 = 0xe050392;
  }
  else if (param_2 < 0xe5503d4b) {
    if (param_2 == 0xe5503d4a) {
      return;
    }
    if (param_2 == 0x9632e058) goto LAB_827d7ac8;
    uVar2 = 0xb6fe033c;
  }
  else {
    uVar2 = 0xe55b7cf6;
  }
  if (param_2 == uVar2) {
    return;
  }
LAB_827d7ae4:
  iVar1 = *(int *)(param_1 + 0x14);
  if (0x80000 < iVar1 + 0x10U) {
    return;
  }
  *(int *)(param_1 + 0x14) = iVar1 + 0x10;
  puVar4 = (undefined4 *)(*(int *)(param_1 + 0x10) + iVar1);
  if (puVar4 == (undefined4 *)0x0) {
    return;
  }
  puVar4[1] = 0;
  *puVar4 = *(undefined4 *)(param_1 + 8);
  puVar4[2] = param_2;
  *(short *)((int)puVar4 + 0xe) = (short)param_3;
  if (((((param_3 == 0xb) || (param_3 == 0xc)) || (param_3 == 0xd)) ||
      ((param_3 == 0xe || (param_3 == 0xf)))) ||
     ((param_3 == 0x10 || ((param_3 == 0x11 || (uVar3 = 2, param_3 == 0x12)))))) {
    uVar3 = 1;
  }
  *(undefined2 *)(puVar4 + 3) = uVar3;
  **(int **)(param_1 + 0x18) = **(int **)(param_1 + 0x18) + 1;
  *(undefined4 *)(*(int *)(param_1 + 0x18) + 4) = *(undefined4 *)(param_1 + 8);
  return;
}

