// rea decompile_all
// name: FUN_82ef1818
// address: 0x82ef1818
// body: available
// range: 0x82ef1818-0x82ef191f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c01ff6c2f3c1dd81dbd71c743edda4fb2f8b9ac5179bb0c4bc955e4e440a8ed
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motiondb_probe/seeds.tsv (sha256 161fb56e5fec87923707d187b50c28ab72b710e08fd8e14d240364e6bbed9a96: 31 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 30 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82ef1818(undefined8 param_1,longlong param_2,undefined8 param_3,int *param_4,
                     ulonglong param_5,longlong param_6,uint param_7)

{
  int iVar1;
  bool bVar2;
  uint uVar3;
  ulonglong uVar4;
  longlong lVar5;
  longlong lVar6;
  char cStack_40;
  
  FUN_82efc900();
  bVar2 = true;
  uVar4 = param_5;
  do {
    while( true ) {
      if (bVar2) {
        uVar4 = uVar4 - 1;
      }
      else {
        uVar4 = uVar4 + 1;
      }
      if ((-1 < (int)uVar4) && ((int)uVar4 < *(int *)param_2)) break;
LAB_82ef1898:
      if (!bVar2) goto LAB_82ef18f8;
      bVar2 = false;
      uVar4 = param_5;
    }
    lVar5 = (uVar4 & 0x7ffffff) * 0x20 + param_2;
    lVar6 = lVar5 + 4;
    iVar1 = (int)lVar5;
    if (*(int *)(iVar1 + 4) != *param_4) goto LAB_82ef1898;
  } while (*(short *)(iVar1 + 8) != *(short *)(param_4 + 1));
  if (*(char *)(iVar1 + 0xc) == '?') {
    cStack_40 = (char)((uint)*(int *)(iVar1 + 4) >> 0x18);
    if ((cStack_40 != '?') && (uVar3 = 0, lVar6 = param_6, param_7 != 0)) {
      do {
        if ((uint)*(ushort *)lVar6 == (int)*(short *)(iVar1 + 10)) break;
        if (*(ushort *)lVar6 == 0) {
          *(short *)(uVar3 * 2 + (int)param_6) = *(short *)(iVar1 + 10);
          lVar6 = FUN_82ef1818();
          return lVar6;
        }
        uVar3 = uVar3 + 1;
        lVar6 = lVar6 + 2;
      } while (uVar3 < param_7);
    }
LAB_82ef18f8:
    lVar6 = 0;
  }
  return lVar6;
}

