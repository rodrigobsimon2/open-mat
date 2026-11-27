// rea decompile_all
// name: FUN_82902c08
// address: 0x82902c08
// body: available
// range: 0x82902c08-0x82902cd7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 348a6032771226ab2a14750f881bd65a2957158612cf2cb72544f52cc26b3b5e
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/alist_flow_probe/seeds.tsv (sha256 14a7f77e8be22b4f3d89b4314e8f36ef29364f87b4cccd11c545abf96329da17: 15 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 14 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82902c08(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  puVar1 = (undefined4 *)FUN_82efc900();
  *puVar1 = 3;
  puVar1[1] = 0;
  iVar3 = 0;
  puVar1[2] = 0;
  do {
    iVar4 = 0;
    do {
      iVar2 = iVar3 + iVar4;
      puVar1[iVar2 * 0xd5 + 3] = 0;
      puVar1[iVar2 * 0xd5 + 4] = 0;
      *(undefined1 *)(puVar1 + iVar2 * 0xd5 + 5) = 0;
      FUN_82efca20(puVar1 + iVar2 * 0xd5 + 6,0,0x80);
      FUN_82efca20(puVar1 + iVar2 * 0xd5 + 0x26,0,0xa0);
      FUN_82efca20(puVar1 + iVar2 * 0xd5 + 0x4e,0xff,0x80);
      FUN_82efca20(puVar1 + iVar2 * 0xd5 + 0x6e,0,0x80);
      FUN_82efca20(puVar1 + iVar2 * 0xd5 + 0x8e,0,0xa0);
      FUN_82efca20(puVar1 + iVar2 * 0xd5 + 0xb6,0xff,0x80);
      iVar4 = iVar4 + 1;
      puVar1[iVar2 * 0xd5 + 0xd6] = 0;
      puVar1[iVar2 * 0xd5 + 0xd7] = 0;
    } while (iVar4 < 2);
    iVar3 = iVar3 + 0x80;
  } while (iVar3 < 0x100);
  return;
}

