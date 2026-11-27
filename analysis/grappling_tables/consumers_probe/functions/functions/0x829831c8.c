// rea decompile_all
// name: FUN_829831c8
// address: 0x829831c8
// body: available
// range: 0x829831c8-0x82983393 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_829831c8(void)

{
  uint uVar1;
  int iVar4;
  ulonglong uVar2;
  int iVar5;
  undefined8 uVar3;
  int iVar6;
  longlong lVar7;
  longlong lVar8;
  undefined4 local_40;
  undefined1 local_3c;
  
  iVar4 = FUN_82efc904();
  if (*(int *)(iVar4 + 0x6de48) == 3) {
    uVar2 = func_0x82921780(iVar4,3);
    if (((uVar2 & 0xffffffff) == 0) || (iVar5 = func_0x82921030(uVar2,0), iVar5 == 0)) {
      uVar3 = 0;
    }
    else {
      uVar3 = func_0x829741b0();
    }
    uVar2 = func_0x82982f68(iVar4);
    if (((((uVar2 & 0xffffffff) != 0) && (iVar5 = func_0x82969588(uVar2,uVar3), iVar5 != 0)) &&
        (iVar5 != 4)) && (*(int *)(iVar5 + 0x164) != 0)) {
      iVar6 = *(int *)(iVar4 + 0x194);
      local_40 = 0;
      local_3c = 0;
      if (((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
         ((iVar6 < 0 || (*(int *)(DAT_8357498c + 4) <= iVar6)))) {
        iVar6 = 0;
      }
      else {
        iVar6 = iVar6 * 8 + *(int *)(DAT_8357498c + 8);
      }
      func_0x8279ff18(&local_40,5,iVar6,4);
      if ((*(byte *)(iVar6 + 6) & 4) == 0) {
        func_0x82980960(&local_40);
      }
      FUN_82906bb0(&local_40,&local_40,*(int *)(iVar4 + 0x198) != 0);
      lVar8 = 0;
      if (0 < *(int *)(iVar5 + 0x15c)) {
        iVar4 = 0;
        do {
          iVar6 = *(int *)(iVar5 + 0x164) + iVar4;
          if (iVar6 != 0) {
            uVar1 = *(uint *)(iVar6 + 0x100);
            if (((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
               (((int)uVar1 < 0 || (*(int *)(DAT_8357498c + 4) <= (int)uVar1)))) {
              lVar7 = 0;
            }
            else {
              lVar7 = ((ulonglong)uVar1 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
            }
            iVar6 = func_0x827a0308(&local_40,lVar7,4);
            if (iVar6 == 0) {
              return lVar8;
            }
          }
          lVar8 = lVar8 + 1;
          iVar4 = iVar4 + 0x104;
        } while ((int)lVar8 < *(int *)(iVar5 + 0x15c));
      }
    }
  }
  return -1;
}

