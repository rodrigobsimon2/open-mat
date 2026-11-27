// rea decompile_all
// name: FUN_82d5dfb8
// address: 0x82d5dfb8
// body: available
// range: 0x82d5dfb8-0x82d5e0a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined2 * FUN_82d5dfb8(void)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined2 *puVar4;
  char *pcVar5;
  undefined4 *puVar6;
  int iVar7;
  undefined2 uVar8;
  undefined8 in_r6;
  char *pcVar9;
  longlong lVar10;
  
  puVar4 = (undefined2 *)FUN_82efc904();
  uVar3 = *(undefined4 *)(DAT_8344ac84 + 0x4393c);
  pcVar5 = (char *)func_0x82d60280(*(undefined4 *)(DAT_8344ac84 + 0x120),in_r6);
  lVar10 = 0;
  *(undefined4 *)(puVar4 + 4) = 0;
  *puVar4 = 0xffff;
  *(undefined1 *)(puVar4 + 1) = 10;
  *(undefined4 *)(puVar4 + 2) = 1;
  if (pcVar5 != (char *)0x0) {
    puVar6 = (undefined4 *)func_0x8223c430();
    uVar2 = *puVar6;
    pcVar9 = pcVar5;
    do {
      cVar1 = *pcVar9;
      pcVar9 = pcVar9 + 1;
    } while (cVar1 != '\0');
    if (((int)pcVar9 - (int)pcVar5 == 8) && (iVar7 = func_0x82f02d70(pcVar5,0x5f), iVar7 != 0)) {
      lVar10 = ((longlong)*(char *)(iVar7 + 1) + ((longlong)*(char *)(iVar7 + 1) & 0x3fffffffU) * 4
               & 0x7fffffff) * 2 + (longlong)*(char *)(iVar7 + 2) + -0x210;
    }
    uVar8 = func_0x82be0530(uVar3,uVar2,lVar10,0);
    *puVar4 = uVar8;
  }
  return puVar4;
}

