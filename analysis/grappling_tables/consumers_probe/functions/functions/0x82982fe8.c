// rea decompile_all
// name: FUN_82982fe8
// address: 0x82982fe8
// body: available
// range: 0x82982fe8-0x829831c3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82982fe8(void)

{
  uint uVar1;
  int iVar5;
  longlong lVar2;
  ulonglong uVar3;
  int iVar6;
  undefined8 uVar4;
  int iVar7;
  longlong lVar8;
  undefined4 local_40;
  undefined1 local_3c;
  
  iVar5 = FUN_82efc904();
  if (*(int *)(iVar5 + 0x6de48) == 2) {
    uVar3 = func_0x82921780(iVar5,3);
    if (((uVar3 & 0xffffffff) == 0) || (iVar6 = func_0x82921030(uVar3,0), iVar6 == 0)) {
      uVar4 = 0;
    }
    else {
      uVar4 = func_0x829741b0();
    }
    uVar3 = func_0x82982f68(iVar5);
    if (((((uVar3 & 0xffffffff) != 0) && (iVar6 = func_0x82969588(uVar3,uVar4), iVar6 != 0)) &&
        (iVar6 != 4)) && (*(int *)(iVar6 + 0x158) != 0)) {
      iVar7 = *(int *)(iVar5 + 0x194);
      local_40 = 0;
      local_3c = 0;
      if (((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
         ((iVar7 < 0 || (*(int *)(DAT_8357498c + 4) <= iVar7)))) {
        iVar7 = 0;
      }
      else {
        iVar7 = iVar7 * 8 + *(int *)(DAT_8357498c + 8);
      }
      func_0x8279ff18(&local_40,5,iVar7,4);
      if ((*(byte *)(iVar7 + 6) & 4) == 0) {
        func_0x82980960(&local_40);
      }
      FUN_82906bb0(&local_40,&local_40,*(int *)(iVar5 + 0x198) != 0);
      lVar2 = 0;
      if (0 < *(int *)(iVar6 + 0x150)) {
        iVar5 = 0;
        do {
          iVar7 = *(int *)(iVar6 + 0x158) + iVar5;
          if (iVar7 != 0) {
            uVar1 = *(uint *)(iVar7 + 0x100);
            if (((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
               (((int)uVar1 < 0 || (*(int *)(DAT_8357498c + 4) <= (int)uVar1)))) {
              lVar8 = 0;
            }
            else {
              lVar8 = ((ulonglong)uVar1 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
            }
            iVar7 = func_0x827a0308(&local_40,lVar8,4);
            if (iVar7 == 0) {
              return lVar2;
            }
          }
          lVar2 = lVar2 + 1;
          iVar5 = iVar5 + 0x104;
        } while ((int)lVar2 < *(int *)(iVar6 + 0x150));
      }
    }
    lVar2 = -1;
  }
  else {
    lVar2 = 0;
  }
  return lVar2;
}

