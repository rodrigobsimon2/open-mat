// rea decompile_all
// name: FUN_82907c08
// address: 0x82907c08
// body: available
// range: 0x82907c08-0x82907f0f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5c01ff6c2f3c1dd81dbd71c743edda4fb2f8b9ac5179bb0c4bc955e4e440a8ed
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motiondb_probe/seeds.tsv (sha256 161fb56e5fec87923707d187b50c28ab72b710e08fd8e14d240364e6bbed9a96: 31 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 30 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_82907c08(undefined8 param_1,ulonglong param_2,longlong param_3)

{
  int *piVar1;
  int iVar2;
  undefined1 *puVar3;
  int iVar4;
  int iVar5;
  longlong lVar6;
  int iVar7;
  longlong lVar8;
  int *piVar9;
  uint uVar10;
  longlong lVar11;
  int local_70;
  int local_6c;
  undefined1 auStack_68 [8];
  undefined1 local_60;
  undefined1 local_5f;
  undefined1 local_5e;
  undefined1 local_5d;
  undefined1 local_5c;
  undefined1 local_5b;
  
  iVar2 = FUN_82efc8f4();
  lVar8 = 0;
  iVar5 = (int)param_2;
  if ((((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) || (iVar5 < 0)) ||
     (*(int *)(DAT_8357498c + 4) <= iVar5)) {
    lVar6 = 0;
  }
  else {
    lVar6 = (param_2 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
  }
  func_0x82907890(auStack_68,5,lVar6,iVar2);
  if (((((*(int *)(DAT_8357498c + 8) != 0) && (*(int *)(DAT_8357498c + 4) != 0)) &&
       ((-1 < iVar5 &&
        ((iVar5 < *(int *)(DAT_8357498c + 4) &&
         (((param_2 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8) & 0xffffffff) != 0)))
        ))) && (DAT_83574928 != 8)) &&
     (((DAT_83574928 != 9 && (DAT_83574a08 != 0)) && (DAT_83577bb4 != 0)))) {
    func_0x8296b398(iVar2);
    if ((DAT_83574928 == 8) || (iVar5 = DAT_83574a08, DAT_83574928 == 9)) {
      iVar5 = 0;
    }
    if (((-1 < iVar2) && (iVar2 < 10)) &&
       ((iVar2 = *(int *)((iVar2 + 0x5f) * 4 + iVar5), iVar2 != 0 &&
        ((piVar1 = *(int **)(iVar2 + 0x7248), piVar1 != (int *)0x0 && (DAT_83577768 != 0)))))) {
      local_70 = 0;
      local_6c = 0;
      iVar2 = func_0x82ef29b0(DAT_83577768,auStack_68,&local_70,&local_6c,piVar1);
      if (iVar2 != 0) {
        lVar6 = param_3 + -4;
        lVar11 = 9;
        do {
          lVar6 = lVar6 + 4;
          *(undefined4 *)lVar6 = 10;
          lVar11 = lVar11 + -1;
        } while (lVar11 != 0);
        iVar2 = (int)param_3;
        if (local_70 < local_6c + local_70) {
          piVar9 = piVar1 + local_70 * 8 + 1;
          iVar5 = local_70;
          iVar7 = local_70;
          do {
            if ((iVar7 < *piVar1) &&
               (((*(char *)((int)piVar9 + 6) == '?' || (*(char *)((int)piVar9 + 7) == '?')) &&
                (puVar3 = (undefined1 *)func_0x82ef8b68(DAT_83577bb4,piVar9), iVar5 = local_70,
                puVar3 != (undefined1 *)0x0)))) {
              uVar10 = *(uint *)(puVar3 + 0xc);
              if ((((uVar10 & 3) == 0) || ((uVar10 & 3) == 1)) &&
                 ((uVar10 = uVar10 / 0x640, uVar10 < 9 &&
                  (((uVar10 != 0 && (*(int *)(uVar10 * 4 + iVar2) == 10)) &&
                   (iVar4 = func_0x829069a0(uVar10), iVar5 = local_70, 0 < iVar4)))))) {
                local_60 = *puVar3;
                local_5f = puVar3[1];
                local_5e = puVar3[2];
                local_5d = puVar3[3];
                local_5c = puVar3[4];
                local_5b = puVar3[5];
                iVar4 = func_0x82ef0df8(piVar9,&local_60);
                iVar5 = local_70;
                if ((iVar4 == 0) && (piVar9[7] != 0)) {
                  lVar8 = lVar8 + 1;
                  *(uint *)(uVar10 * 4 + iVar2) = uVar10;
                }
              }
            }
            iVar7 = iVar7 + 1;
            piVar9 = piVar9 + 8;
          } while (iVar7 < local_6c + iVar5);
        }
        iVar5 = func_0x8296b1f8(auStack_68);
        if (iVar5 == 0) {
          return lVar8;
        }
        if (*(int *)(iVar2 + 0x18) != 10) {
          return lVar8;
        }
        *(undefined4 *)(iVar2 + 0x18) = 6;
        return lVar8 + 1;
      }
    }
  }
  return 0;
}

