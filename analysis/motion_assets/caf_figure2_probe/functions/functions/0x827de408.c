// rea decompile_all
// name: FUN_827de408
// address: 0x827de408
// body: available
// range: 0x827de408-0x827de5ef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db54660a8314e2310d2b053f9677c92b4decc148b98c8cc9ebec204ae8f8f6b2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure2_probe/seeds.tsv (sha256 403ae4075b606576f6a50cfed8066ec7901a894b0d4d4e7359f39cbb0342ea54: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_827de408(undefined8 param_1,longlong param_2,ulonglong param_3,ulonglong param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  ulonglong uVar4;
  longlong lVar5;
  int iVar6;
  uint *puVar7;
  
  iVar3 = FUN_82efc900();
  iVar6 = (int)param_4;
  if ((param_3 & 0xffffffff) == 0) {
    if ((*(int *)(iVar3 + 0x3f2a4) != 0) && (-1 < iVar6)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    }
  }
  else if ((param_3 & 0xffffffff) == 1) {
    if (((*(uint *)(iVar3 + 0x3f2ac) != 0) && (-1 < iVar6)) && (iVar6 < *(int *)(iVar3 + 0x3f2b0)))
    {
      lVar5 = 0;
      iVar6 = 0;
      param_2 = param_2 + 0x1b98;
      do {
        if (*(short *)(iVar6 + *(int *)(iVar3 + 0x420)) != -1) {
          puVar7 = (uint *)param_2;
          uVar1 = *puVar7;
          *puVar7 = uVar1 | 0x6000;
          uVar4 = (param_4 + (param_4 & 0x3fffffff) * 4 & 0x7fffffff) * 2 + lVar5;
          uVar2 = ((int)*(short *)(iVar6 + *(int *)(iVar3 + 0x420)) & 0x3ffU) << 3;
          *puVar7 = uVar2 | uVar1 & 0xffffe007 | 0x6000;
          *puVar7 = (uint)*(ushort *)(iVar6 + *(int *)(iVar3 + 0x420) + 2) << 0xf |
                    uVar2 | uVar1 & 0x6007 | 0x6000;
          func_0x827e90f8(param_2,(uVar4 + (uVar4 & 0x7fffffff) * 2 & 0x3fffffff) * 4 +
                                  (ulonglong)*(uint *)(iVar3 + 0x3f2ac));
        }
        iVar6 = iVar6 + 8;
        lVar5 = lVar5 + 1;
        param_2 = param_2 + 0x294;
      } while (iVar6 < 0x50);
      return;
    }
  }
  else if ((((param_3 & 0xffffffff) < 3) && (*(uint *)(iVar3 + 0x3f2b4) != 0)) &&
          ((-1 < iVar6 && (iVar6 < *(int *)(iVar3 + 0x3f2b8))))) {
    lVar5 = 0;
    iVar6 = 0;
    param_2 = param_2 + 0x4f48;
    do {
      if (*(short *)(iVar6 + *(int *)(iVar3 + 0x420)) != -1) {
        puVar7 = (uint *)param_2;
        uVar1 = *puVar7;
        *puVar7 = uVar1 | 0x6000;
        uVar4 = param_4 + (param_4 & 0x3fffffff) * 4 + lVar5;
        uVar2 = ((int)*(short *)(iVar6 + *(int *)(iVar3 + 0x420)) & 0x3ffU) << 3;
        *puVar7 = uVar2 | uVar1 & 0xffffe007 | 0x6000;
        *puVar7 = (uint)*(ushort *)(iVar6 + *(int *)(iVar3 + 0x420) + 2) << 0xf |
                  uVar2 | uVar1 & 0x6007 | 0x6000;
        func_0x827e90f8(param_2,(uVar4 + (uVar4 & 0x7fffffff) * 2 & 0x3fffffff) * 4 +
                                (ulonglong)*(uint *)(iVar3 + 0x3f2b4));
      }
      iVar6 = iVar6 + 8;
      lVar5 = lVar5 + 1;
      param_2 = param_2 + 0x294;
    } while (iVar6 < 0x28);
    return;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

