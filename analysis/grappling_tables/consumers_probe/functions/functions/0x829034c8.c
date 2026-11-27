// rea decompile_all
// name: FUN_829034c8
// address: 0x829034c8
// body: available
// range: 0x829034c8-0x829035fb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_829034c8(undefined8 param_1,ulonglong param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  longlong lVar4;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  longlong lVar8;
  
  lVar4 = FUN_82efc8fc();
  lVar6 = 0;
  iVar1 = (int)((param_2 + 1 & 0x3fffffff) << 2);
  iVar2 = (int)lVar4;
  if (0 < *(int *)(iVar1 + iVar2)) {
    lVar8 = (param_2 & 0x1ffffff) * 0x1aa00 + lVar4 + 0x18;
    do {
      iVar3 = (int)lVar8;
      if ((*(int *)(iVar3 + 0x344) == 0) && (*(int *)(iVar3 + 0x340) == 0)) {
        *(undefined4 *)(iVar3 + -0xc) = 0;
        *(undefined4 *)(iVar3 + -8) = 0;
        *(undefined1 *)(iVar3 + -4) = 0;
        FUN_82efca20(lVar8,0,0x80);
        FUN_82efca20(lVar8 + 0x80,0,0xa0);
        FUN_82efca20(lVar8 + 0x120,0xff,0x80);
        FUN_82efca20(lVar8 + 0x1a0,0,0x80);
        FUN_82efca20(lVar8 + 0x220,0,0xa0);
        FUN_82efca20(lVar8 + 0x2c0,0xff,0x80);
        *(undefined4 *)(iVar3 + 0x340) = 0;
        *(undefined4 *)(iVar3 + 0x344) = 0;
        lVar7 = lVar6;
        if ((int)lVar6 < *(int *)(iVar1 + iVar2) + -1) {
          do {
            lVar5 = ((param_2 & 0x1ffffff) * 0x80 + lVar7) * 0x354 + lVar4;
            FUN_82efcac0(lVar5 + 0xc,lVar5 + 0x360,0x354);
            lVar7 = lVar7 + 1;
          } while ((int)lVar7 < *(int *)(iVar1 + iVar2) + -1);
        }
        *(int *)(iVar1 + iVar2) = *(int *)(iVar1 + iVar2) + -1;
      }
      lVar6 = lVar6 + 1;
      lVar8 = lVar8 + 0x354;
    } while ((int)lVar6 < *(int *)(iVar1 + iVar2));
  }
  return;
}

