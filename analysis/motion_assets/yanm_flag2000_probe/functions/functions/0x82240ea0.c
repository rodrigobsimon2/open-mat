// rea decompile_all
// name: entry
// address: 0x82240ea0
// body: available
// range: 0x82240ea0-0x82240f97 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2d308e1c7b56ac4cd27de0408ed53b2f7c84a133ae45e7aa769dbfd9dfac6433
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/yanm_flag2000_probe/seeds.tsv (sha256 0f90c465ee22712ed1375465c4efe5d4bab174a8d256d89a089395583f1abce3: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(short *param_1,undefined8 param_2,int *param_3,int param_4,int param_5)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  short sVar5;
  ushort *puVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  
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
      puVar6 = (ushort *)(iVar9 * 4 + param_3[2]);
      if (puVar6 != (ushort *)0x0) {
        uVar4 = (uint)*puVar6;
        uVar7 = (uint)puVar6[1];
        iVar3 = uVar4 * 8 + iVar3;
      }
    }
  }
  if ((int)uVar4 < (int)uVar2) {
    puVar6 = (ushort *)(iVar3 + 6);
    while( true ) {
      uVar8 = *puVar6 + uVar7;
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
      puVar6 = puVar6 + 4;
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

