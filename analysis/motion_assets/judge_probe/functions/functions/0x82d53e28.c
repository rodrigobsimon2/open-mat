// rea decompile_all
// name: FUN_82d53e28
// address: 0x82d53e28
// body: available
// range: 0x82d53e28-0x82d53ed3 inclusive
// range: 0x82d53efc-0x82d53f77 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_82d53e28(undefined8 param_1,longlong param_2,int *param_3)

{
  int iVar1;
  bool bVar2;
  bool bVar3;
  longlong lVar4;
  int iVar5;
  ulonglong uVar6;
  int iVar7;
  
  lVar4 = FUN_82efc8f8();
  if (DAT_8357776c != 0) {
    lVar4 = param_2 * 0x4c8 + lVar4;
    iVar1 = (int)lVar4;
    bVar2 = false;
    bVar3 = false;
    iVar7 = 0;
    if (0 < *(int *)(iVar1 + 0xb04)) {
      lVar4 = lVar4 + 0xb08;
      do {
        iVar5 = func_0x82ef2b40(DAT_8357776c,*(undefined4 *)lVar4);
        if ((iVar5 != 0) && (*(int *)(iVar5 + 8) == 1)) {
          uVar6 = 3;
          switch(*(uint *)(iVar5 + 0x18) & 0x1f) {
          case 1:
          case 2:
          case 5:
          case 6:
            uVar6 = 0;
            break;
          case 3:
          case 4:
          case 7:
          case 8:
            uVar6 = 1;
            break;
          case 9:
          case 10:
            uVar6 = 2;
          }
          if (uVar6 == 0) {
            bVar2 = true;
          }
          else {
            if ((uVar6 == 1) || (uVar6 < 3)) {
              bVar3 = true;
            }
            if (!bVar2) goto LAB_82d53f38;
          }
          if (bVar3) {
            *param_3 = iVar7 + 1;
            return 1;
          }
        }
LAB_82d53f38:
        iVar7 = iVar7 + 1;
        lVar4 = lVar4 + 0xc;
      } while (iVar7 < *(int *)(iVar1 + 0xb04));
    }
  }
  return 0;
}

