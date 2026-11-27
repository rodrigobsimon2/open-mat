// rea decompile_all
// name: FUN_82240f98
// address: 0x82240f98
// body: available
// range: 0x82240f98-0x82241093 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 77fa4e92cdb1c2e9e33cff14d99b878fe5a35717cfa72bf5a8e25cc8518516e2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_yanm_probe/seeds.tsv (sha256 086f1654ff798ccf01f417884ca15830f9df7b034d4cfb566641a87bbe79c1a9: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82240f98(short *param_1,undefined8 param_2,int *param_3,int param_4,int param_5)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  short sVar4;
  byte *pbVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  ushort *puVar9;
  uint uVar10;
  
  sVar4 = *(short *)(param_3 + 1);
  iVar2 = *param_3;
  *param_1 = 0;
  uVar6 = 0;
  param_1[1] = 0;
  uVar3 = 0;
  if (param_5 != 0) {
    uVar1 = *(ushort *)(param_3 + 3);
    if (uVar1 != 0) {
      iVar8 = param_4 >> (*(ushort *)((int)param_3 + 0xe) & 0x3f);
      if ((int)(uint)uVar1 <= iVar8) {
        iVar8 = uVar1 - 1;
      }
      puVar9 = (ushort *)(iVar8 * 4 + param_3[2]);
      if (puVar9 != (ushort *)0x0) {
        uVar3 = (uint)*puVar9;
        uVar6 = (uint)puVar9[1];
        iVar2 = uVar3 * 2 + iVar2;
      }
    }
  }
  uVar10 = (uint)sVar4;
  if ((int)uVar3 < (int)uVar10) {
    pbVar5 = (byte *)(iVar2 + 1);
    while( true ) {
      uVar7 = *pbVar5 + uVar6;
      sVar4 = (short)uVar3;
      if (param_4 <= (int)uVar7) {
        if (uVar3 == 0) {
          *param_1 = 0;
          param_1[1] = (short)uVar7;
          return;
        }
        param_1[1] = (short)uVar6;
        *param_1 = sVar4 + -1;
        return;
      }
      uVar3 = uVar3 + 1;
      if (uVar3 == uVar10) break;
      pbVar5 = pbVar5 + 2;
      uVar6 = uVar7;
      if ((int)uVar10 <= (int)uVar3) {
        return;
      }
    }
    *param_1 = sVar4;
    param_1[1] = (short)uVar7;
  }
  return;
}

