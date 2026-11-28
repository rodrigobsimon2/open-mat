// rea decompile_all
// name: FUN_827e3cd0
// address: 0x827e3cd0
// body: available
// range: 0x827e3cd0-0x827e3f7b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62d6050f46d011a795ae8d58c3e6683ad03ba80913213c4afb0910b08a26dfd8
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure4_probe/seeds.tsv (sha256 03e331685e061c1862db5c375b2a4a688326845b4a3879641a608f484be999f2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827e3cd0(void)

{
  undefined4 uVar1;
  int iVar2;
  bool bVar3;
  int iVar5;
  undefined8 uVar4;
  int iVar6;
  bool bVar7;
  bool bVar8;
  bool bVar9;
  
  iVar5 = FUN_82efc900();
  iVar6 = *(int *)(iVar5 + 0x10) * 0x50;
  if ((*(int *)(iVar6 + -0x7cc1fbd0) == 0) || (bVar7 = true, *(int *)(iVar6 + -0x7cc1fbcc) == 0)) {
    bVar7 = false;
  }
  if ((*(int *)(iVar6 + -0x7cc1fbc0) == 0) || (bVar8 = true, *(int *)(iVar6 + -0x7cc1fbbc) == 0)) {
    bVar8 = false;
  }
  if ((*(int *)(iVar6 + -0x7cc1fbc8) == 0) || (bVar9 = true, *(int *)(iVar6 + -0x7cc1fbc4) == 0)) {
    bVar9 = false;
  }
  if (*(int *)(iVar6 + -0x7cc1fbb8) == 0) {
LAB_827e3d98:
    bVar3 = false;
  }
  else {
    bVar3 = true;
    if (*(int *)(iVar6 + -0x7cc1fbb4) == 0) goto LAB_827e3d98;
  }
  if (((bVar7) && (bVar8)) || ((bVar9 && (bVar3)))) {
    bVar7 = true;
  }
  else {
    bVar7 = false;
  }
  uVar1 = *(undefined4 *)(iVar5 + 0xf8);
  uVar4 = func_0x8279c6c8();
  func_0x8279d358(uVar1);
  if (bVar7) {
    if (*(int *)(iVar5 + 0xc0) == 0) {
      iVar2 = *(int *)(iVar5 + 0x10) * 0x50;
      iVar6 = *(int *)(iVar2 + -0x7cc1fbd0);
      if (iVar6 == 0) {
        if (*(int *)(iVar2 + -0x7cc1fbc8) == 0) {
          iVar6 = 0;
        }
        else {
          iVar6 = func_0x827e2db8(iVar5);
        }
      }
      *(int *)(iVar5 + 200) = iVar6;
      iVar2 = *(int *)(iVar5 + 0x10) * 0x50;
      iVar6 = *(int *)(iVar2 + -0x7cc1fbcc);
      if (iVar6 == 0) {
        if (*(int *)(iVar2 + -0x7cc1fbc4) == 0) {
          iVar6 = 0;
        }
        else {
          iVar6 = func_0x827e2db8(iVar5);
        }
      }
      *(int *)(iVar5 + 0xcc) = iVar6;
      iVar2 = *(int *)(iVar5 + 0x10) * 0x50;
      iVar6 = *(int *)(iVar2 + -0x7cc1fbc0);
      if (iVar6 == 0) {
        if (*(int *)(iVar2 + -0x7cc1fbb8) == 0) {
          iVar6 = 0;
        }
        else {
          iVar6 = func_0x827e2db8(iVar5);
        }
      }
      *(int *)(iVar5 + 0xd0) = iVar6;
      iVar2 = *(int *)(iVar5 + 0x10) * 0x50;
      iVar6 = *(int *)(iVar2 + -0x7cc1fbbc);
      if (iVar6 == 0) {
        if (*(int *)(iVar2 + -0x7cc1fbb4) == 0) {
          *(undefined4 *)(iVar5 + 0xd4) = 0;
          *(undefined4 *)(iVar5 + 0xc0) = 1;
          goto LAB_827e3f2c;
        }
        iVar6 = func_0x827e2db8(iVar5);
      }
      *(int *)(iVar5 + 0xd4) = iVar6;
      *(undefined4 *)(iVar5 + 0xc0) = 1;
    }
  }
  else {
    *(undefined4 *)(iVar5 + 0xc0) = 0;
  }
LAB_827e3f2c:
  iVar6 = *(int *)(iVar5 + 0x10) * 0x50;
  *(undefined4 *)(iVar6 + -0x7cc1fbd0) = 0;
  *(undefined4 *)(iVar6 + -0x7cc1fbcc) = 0;
  iVar5 = *(int *)(iVar5 + 0x10) * 0x50;
  *(undefined4 *)(iVar5 + -0x7cc1fbc0) = 0;
  *(undefined4 *)(iVar5 + -0x7cc1fbbc) = 0;
  func_0x8279d358(uVar4);
  return;
}

