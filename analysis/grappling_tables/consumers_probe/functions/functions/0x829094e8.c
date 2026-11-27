// rea decompile_all
// name: FUN_829094e8
// address: 0x829094e8
// body: available
// range: 0x829094e8-0x829095bb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_829094e8(undefined8 param_1,int param_2,longlong param_3,undefined8 param_4)

{
  undefined8 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  longlong lVar5;
  
  uVar1 = FUN_82efc8f8();
  iVar3 = 0;
  lVar5 = 0;
  if (0 < *(int *)(DAT_8357498c + 4)) {
    iVar4 = 0;
    iVar3 = 0;
    do {
      iVar2 = FUN_82909370(uVar1,lVar5,param_4);
      if (iVar2 != 0) {
        if (iVar3 < param_2) {
          iVar2 = (int)lVar5;
          *(int *)param_3 = iVar2;
          if ((((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
              (iVar2 < 0)) || (*(int *)(DAT_8357498c + 4) <= iVar2)) {
            iVar2 = 0;
          }
          else {
            iVar2 = *(int *)(DAT_8357498c + 8) + iVar4;
          }
          ((int *)param_3)[0x41] = iVar2;
        }
        iVar3 = iVar3 + 1;
        param_3 = param_3 + 0x108;
      }
      lVar5 = lVar5 + 1;
      iVar4 = iVar4 + 8;
    } while ((int)lVar5 < *(int *)(DAT_8357498c + 4));
  }
  return param_2 == iVar3;
}

