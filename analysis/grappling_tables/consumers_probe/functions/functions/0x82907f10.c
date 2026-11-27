// rea decompile_all
// name: FUN_82907f10
// address: 0x82907f10
// body: available
// range: 0x82907f10-0x8290804b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82907f10(undefined8 param_1,ulonglong param_2)

{
  undefined8 uVar1;
  int iVar2;
  undefined8 uVar3;
  int iVar4;
  longlong lVar5;
  ulonglong uVar6;
  
  uVar1 = FUN_82efc8f8();
  uVar3 = 1;
  iVar4 = 0;
  if (0 < *(int *)(DAT_8357498c + 0xc)) {
    lVar5 = (ulonglong)*(uint *)(DAT_8357498c + 0x10) + 8;
    do {
      iVar2 = func_0x827a0308(lVar5 + -8,uVar1,4);
      uVar6 = param_2;
      if (iVar2 == 0) {
LAB_82907f84:
        uVar3 = 0;
        if (((int)uVar6 < 0) || (9 < (int)uVar6)) {
          return 0;
        }
        iVar2 = FUN_82903710();
        iVar2 = *(int *)(iVar2 + (int)((uVar6 + 0x5f & 0xffffffff) << 2));
        if (iVar2 == 0) {
          return 0;
        }
        if ((((*(int *)(iVar2 + 0x7248) != 0) && (DAT_83577768 != 0)) &&
            (iVar2 = func_0x82ef1738(DAT_83577768,lVar5), iVar2 != 0)) &&
           (((*(int *)(iVar2 + 0x18) != 0 && ((ulonglong)*(uint *)(iVar2 + 0x1c) != 0)) &&
            (iVar2 = func_0x827a0308(lVar5 + 0xe,(ulonglong)*(uint *)(iVar2 + 0x1c) + 0x10,5),
            iVar2 == 0)))) {
          return 1;
        }
      }
      else {
        iVar2 = func_0x827a0308(lVar5 + -4,uVar1,4);
        if (iVar2 == 0) {
          uVar6 = (ulonglong)((int)param_2 == 0);
          goto LAB_82907f84;
        }
      }
      iVar4 = iVar4 + 1;
      lVar5 = lVar5 + 0x20;
    } while (iVar4 < *(int *)(DAT_8357498c + 0xc));
  }
  return uVar3;
}

