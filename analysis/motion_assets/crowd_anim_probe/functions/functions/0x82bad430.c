// rea decompile_all
// name: FUN_82bad430
// address: 0x82bad430
// body: available
// range: 0x82bad430-0x82bad4eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bad430(undefined8 param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  
  iVar1 = FUN_82efc908();
  piVar2 = (int *)(iVar1 + 0x730);
  iVar3 = 0;
  piVar4 = piVar2;
  do {
    if (*piVar4 == param_2) {
      return;
    }
    iVar3 = iVar3 + 1;
    piVar4 = piVar4 + 1;
  } while (iVar3 < 10);
  iVar3 = 0;
  piVar4 = piVar2;
  do {
    if (*piVar4 == -1) {
      *(int *)((iVar3 + 0x1cc) * 4 + iVar1) = param_2;
      return;
    }
    iVar3 = iVar3 + 1;
    piVar4 = piVar4 + 1;
  } while (iVar3 < 10);
  *(undefined4 *)(iVar1 + 0x754) = *(undefined4 *)(iVar1 + 0x750);
  *(undefined4 *)(iVar1 + 0x750) = *(undefined4 *)(iVar1 + 0x74c);
  *(undefined4 *)(iVar1 + 0x74c) = *(undefined4 *)(iVar1 + 0x748);
  *(undefined4 *)(iVar1 + 0x748) = *(undefined4 *)(iVar1 + 0x744);
  *(undefined4 *)(iVar1 + 0x744) = *(undefined4 *)(iVar1 + 0x740);
  *(undefined4 *)(iVar1 + 0x740) = *(undefined4 *)(iVar1 + 0x73c);
  *(undefined4 *)(iVar1 + 0x73c) = *(undefined4 *)(iVar1 + 0x738);
  *(undefined4 *)(iVar1 + 0x738) = *(undefined4 *)(iVar1 + 0x734);
  *(int *)(iVar1 + 0x734) = *piVar2;
  *piVar2 = *(int *)(iVar1 + 0x72c);
  *piVar2 = param_2;
  return;
}

