// rea decompile_all
// name: FUN_82b57fd8
// address: 0x82b57fd8
// body: available
// range: 0x82b57fd8-0x82b5816b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62d6050f46d011a795ae8d58c3e6683ad03ba80913213c4afb0910b08a26dfd8
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure4_probe/seeds.tsv (sha256 03e331685e061c1862db5c375b2a4a688326845b4a3879641a608f484be999f2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x82b58134) */

void FUN_82b57fd8(undefined8 param_1,ulonglong param_2)

{
  float fVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  int *piVar6;
  undefined8 uVar5;
  char *pcVar7;
  longlong lVar8;
  float *pfVar9;
  double extraout_f1;
  double dVar10;
  double dVar11;
  
  lVar4 = FUN_82efc900();
  piVar6 = (int *)lVar4;
  piVar2 = (int *)*piVar6;
  if (piVar2 != (int *)0x0) {
    lVar8 = (param_2 & 0x7ffffff) * 0x20 + lVar4;
    iVar3 = (int)lVar8;
    pfVar9 = (float *)(iVar3 + 0x108);
    if (-1 < *(int *)(iVar3 + 0x10c)) {
      dVar11 = extraout_f1;
      uVar5 = (**(code **)(*piVar2 + 0x120))(piVar2,*(undefined4 *)(iVar3 + 0x118));
      *(float *)(iVar3 + 0x124) = *pfVar9;
      lVar8 = lVar8 + 0x11c;
      while (pcVar7 = (char *)func_0x82235ed8(lVar8), pcVar7 != (char *)0x0) {
        if (*pcVar7 == '\x01') {
          dVar10 = (double)func_0x82235e00(*(undefined4 *)lVar8,*(undefined4 *)(pcVar7 + 4));
          *pfVar9 = (float)dVar10;
          func_0x82235e70(lVar8);
          if (*(int *)(iVar3 + 0x110) == 1) {
            (**(code **)(**(int **)((int)((param_2 + 10 & 0xffffffff) << 2) + (int)piVar6) + 0x1c))
                      ((double)*pfVar9);
          }
          *(int *)(iVar3 + 0x114) = *(int *)(iVar3 + 0x114) + 1;
        }
        else if (*pcVar7 == '4') {
          if (*(int *)(iVar3 + 0x110) == 0) {
            func_0x82c1f6a8(uVar5);
          }
          else if ((*(int *)(iVar3 + 0x110) == 1) &&
                  (*(int *)(pcVar7 + 8) != piVar6[(int)param_2 * 7 + 0xf])) {
            FUN_82b57898((double)(longlong)*(int *)(pcVar7 + 0xc),lVar4,param_2);
            *(undefined4 *)((int)((param_2 + 0x2b & 0xffffffff) << 2) + (int)piVar6) = 1;
          }
        }
      }
      fVar1 = *pfVar9;
      *pfVar9 = (float)((double)fVar1 + dVar11);
      if (2.1474836e+09 < (float)((double)fVar1 + dVar11)) {
        *pfVar9 = 2.1474836e+09;
      }
    }
  }
  return;
}

