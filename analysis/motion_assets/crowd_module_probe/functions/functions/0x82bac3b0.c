// rea decompile_all
// name: FUN_82bac3b0
// address: 0x82bac3b0
// body: available
// range: 0x82bac3b0-0x82bac503 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bac3b0(undefined8 param_1,int param_2)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  undefined4 *puVar4;
  uint *puVar5;
  ulonglong uVar6;
  int *piVar7;
  int local_20 [2];
  
  iVar3 = DAT_835748f4;
  piVar7 = local_20;
  puVar5 = &DAT_83542188;
  do {
    uVar2 = *puVar5;
    *piVar7 = 0;
    uVar6 = (ulonglong)(uVar2 >> 0x1d) - 1;
    if ((uVar6 & 0xffffffff) < 4) {
      bVar1 = (int)uVar6 != 0;
      if ((ulonglong)(uVar2 >> 0x1d) == 2 && bVar1) {
        bVar1 = iVar3 == 0;
LAB_82bac44c:
        if (!bVar1) goto LAB_82bac454;
      }
      else {
        if (uVar6 == 2 && bVar1) {
          bVar1 = iVar3 == 5;
          goto LAB_82bac44c;
        }
        if (bVar1) {
          bVar1 = iVar3 == 6;
          goto LAB_82bac44c;
        }
        if (((iVar3 != 1) && (iVar3 != 2)) && (iVar3 != 7)) {
          bVar1 = iVar3 == 3;
          goto LAB_82bac44c;
        }
      }
      *piVar7 = 1;
    }
LAB_82bac454:
    puVar5 = puVar5 + 0x143a;
    piVar7 = piVar7 + 1;
    if (-0x7cab3ca9 < (int)puVar5) {
      if (*(int *)((int)local_20 + ((uint)LZCOUNT(param_2) >> 3 & 4)) != 0) {
        if (((local_20[param_2] == 0) && (DAT_83574a08 != 0)) && (DAT_833dfa84 != 0)) {
          iVar3 = func_0x82b48008();
          if ((iVar3 != 0) &&
             (puVar4 = (undefined4 *)func_0x82babc28(param_1), puVar4 != (undefined4 *)0x0)) {
            puVar4[2] = 0;
            puVar4[3] = 0;
            *puVar4 = 4;
            puVar4[1] = 7;
          }
        }
      }
      return;
    }
  } while( true );
}

