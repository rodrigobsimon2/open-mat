// rea decompile_all
// name: entry
// address: 0x822f2130
// body: available
// range: 0x822f2130-0x822f2213 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 318a9d9b83980b5f3718510ca55888d25f624cb818c80d32910f2e031e789892
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure3_probe/seeds.tsv (sha256 be93030cd18bfdd32853cd9e324ec0bdc49d3f34bff58ae7cfdd5b7a7fa6b14d: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  byte *pbVar3;
  ulonglong uVar4;
  char cVar5;
  char cVar6;
  char cVar7;
  char cVar8;
  ulonglong uVar9;
  
  iVar2 = FUN_82efc90c();
  iVar2 = *(int *)(iVar2 + 0x80);
  if (iVar2 != 0) {
    uVar9 = (ulonglong)*(byte *)(iVar2 + 8);
    cVar5 = '\0';
    cVar6 = '\0';
    cVar7 = '\0';
    cVar8 = '\0';
    if (*(byte *)(iVar2 + 8) != 0) {
      pbVar3 = (byte *)(*(int *)(iVar2 + 4) + 8);
      do {
        if (pbVar3[-4] == 3) {
          uVar4 = (ulonglong)*pbVar3 - 1;
          if ((uVar4 & 0xffffffff) < 4) {
            bVar1 = (int)uVar4 != 0;
            if ((ulonglong)*pbVar3 == 2 && bVar1) {
              cVar6 = cVar6 + '\x01';
            }
            else if (uVar4 == 2 && bVar1) {
              cVar7 = cVar7 + '\x01';
            }
            else if (bVar1) {
              cVar8 = cVar8 + '\x01';
            }
            else {
              cVar5 = cVar5 + '\x01';
            }
          }
        }
        uVar9 = uVar9 - 1;
        pbVar3 = pbVar3 + 0x1c;
      } while (uVar9 != 0);
    }
    *(char *)(param_2 + 0x174) = cVar5 + *(char *)(param_2 + 0x174);
    *(char *)(param_2 + 0x176) = cVar7 + *(char *)(param_2 + 0x176);
    *(char *)(param_2 + 0x175) = *(char *)(param_2 + 0x175) + cVar6;
    *(char *)(param_2 + 0x177) = *(char *)(param_2 + 0x177) + cVar8;
  }
  return;
}

