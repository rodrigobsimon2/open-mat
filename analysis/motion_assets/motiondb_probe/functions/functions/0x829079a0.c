// rea decompile_all
// name: FUN_829079a0
// address: 0x829079a0
// body: available
// range: 0x829079a0-0x82907c03 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c01ff6c2f3c1dd81dbd71c743edda4fb2f8b9ac5179bb0c4bc955e4e440a8ed
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motiondb_probe/seeds.tsv (sha256 161fb56e5fec87923707d187b50c28ab72b710e08fd8e14d240364e6bbed9a96: 31 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 30 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_829079a0(undefined8 param_1,ulonglong param_2,undefined8 param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar6;
  longlong lVar5;
  uint uVar7;
  int *piVar8;
  int local_50;
  int local_4c;
  undefined1 auStack_48 [72];
  
  iVar2 = FUN_82efc900();
  uVar6 = (uint)param_3;
  if (uVar6 != 0) {
    iVar4 = (int)param_2;
    if ((((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) || (iVar4 < 0)) ||
       (*(int *)(DAT_8357498c + 4) <= iVar4)) {
      lVar5 = 0;
    }
    else {
      lVar5 = (param_2 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
    }
    func_0x82907890(auStack_48,5,lVar5,iVar2);
    if (((((*(int *)(DAT_8357498c + 8) != 0) && (*(int *)(DAT_8357498c + 4) != 0)) &&
         ((-1 < iVar4 &&
          ((iVar4 < *(int *)(DAT_8357498c + 4) &&
           (((param_2 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8) & 0xffffffff) != 0)
           ))))) &&
        ((DAT_83574928 != 8 && (((DAT_83574928 != 9 && (DAT_83574a08 != 0)) && (DAT_83577bb4 != 0)))
         ))) && (((-1 < iVar2 && (iVar2 < 10)) &&
                 ((iVar2 = *(int *)((iVar2 + 0x5f) * 4 + DAT_83574a08), iVar2 != 0 &&
                  ((piVar1 = *(int **)(iVar2 + 0x7248), piVar1 != (int *)0x0 && (DAT_83577768 != 0))
                  )))))) {
      local_50 = 0;
      local_4c = 0;
      iVar2 = func_0x82ef29b0(DAT_83577768,auStack_48,&local_50,&local_4c,piVar1);
      if ((iVar2 != 0) && (local_50 < local_4c + local_50)) {
        piVar8 = piVar1 + local_50 * 8 + 1;
        iVar2 = local_50;
        iVar4 = local_50;
        do {
          if ((iVar4 < *piVar1) &&
             (((*(char *)((int)piVar8 + 6) == '?' || (*(char *)((int)piVar8 + 7) == '?')) &&
              (iVar3 = func_0x82ef8b68(DAT_83577bb4,piVar8), iVar2 = local_50, iVar3 != 0)))) {
            uVar7 = *(uint *)(iVar3 + 0xc);
            if (((((uVar7 & 3) == 0) || ((uVar7 & 3) == 1)) && (uVar7 = uVar7 / 0x640, uVar7 < 9))
               && ((uVar7 != 0 &&
                   ((((uVar6 == 10 ||
                      ((uVar6 == uVar7 &&
                       (iVar3 = func_0x829069a0(param_3,iVar3), iVar2 = local_50, 0 < iVar3)))) &&
                     (iVar3 = func_0x82ef0df8(piVar8), iVar2 = local_50, iVar3 == 0)) &&
                    (piVar8[7] != 0)))))) {
              return 1;
            }
          }
          iVar4 = iVar4 + 1;
          piVar8 = piVar8 + 8;
        } while (iVar4 < local_4c + iVar2);
      }
    }
  }
  return 0;
}

