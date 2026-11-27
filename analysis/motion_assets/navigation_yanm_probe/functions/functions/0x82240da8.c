// rea decompile_all
// name: FUN_82240da8
// address: 0x82240da8
// body: available
// range: 0x82240da8-0x82240e9f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 77fa4e92cdb1c2e9e33cff14d99b878fe5a35717cfa72bf5a8e25cc8518516e2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_yanm_probe/seeds.tsv (sha256 086f1654ff798ccf01f417884ca15830f9df7b034d4cfb566641a87bbe79c1a9: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82240da8(short *param_1,undefined8 param_2,int *param_3,int param_4,int param_5)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  short sVar5;
  byte *pbVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  ushort *puVar10;
  
  uVar2 = param_3[1];
  iVar3 = *param_3;
  uVar7 = 0;
  *param_1 = 0;
  uVar4 = 0;
  param_1[1] = 0;
  if (param_5 != 0) {
    uVar1 = *(ushort *)(param_3 + 3);
    if (uVar1 != 0) {
      iVar9 = param_4 >> (*(ushort *)((int)param_3 + 0xe) & 0x3f);
      if ((int)(uint)uVar1 <= iVar9) {
        iVar9 = uVar1 - 1;
      }
      puVar10 = (ushort *)(iVar9 * 4 + param_3[2]);
      if (puVar10 != (ushort *)0x0) {
        uVar4 = (uint)*puVar10;
        uVar7 = (uint)puVar10[1];
        iVar3 = uVar4 * 4 + iVar3;
      }
    }
  }
  if ((int)uVar4 < (int)uVar2) {
    pbVar6 = (byte *)(iVar3 + 3);
    while( true ) {
      uVar8 = *pbVar6 + uVar7;
      sVar5 = (short)uVar4;
      if (param_4 <= (int)uVar8) {
        if (uVar4 == 0) {
          *param_1 = 0;
          param_1[1] = (short)uVar8;
          return;
        }
        param_1[1] = (short)uVar7;
        *param_1 = sVar5 + -1;
        return;
      }
      uVar4 = uVar4 + 1;
      if (uVar4 == uVar2) break;
      pbVar6 = pbVar6 + 4;
      uVar7 = uVar8;
      if ((int)uVar2 <= (int)uVar4) {
        return;
      }
    }
    *param_1 = sVar5;
    param_1[1] = (short)uVar8;
  }
  return;
}

