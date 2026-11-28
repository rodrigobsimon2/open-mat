// rea decompile_all
// name: FUN_82b57c78
// address: 0x82b57c78
// body: available
// range: 0x82b57c78-0x82b57ef3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62d6050f46d011a795ae8d58c3e6683ad03ba80913213c4afb0910b08a26dfd8
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure4_probe/seeds.tsv (sha256 03e331685e061c1862db5c375b2a4a688326845b4a3879641a608f484be999f2: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Removing unreachable block (ram,0x82b57dbc) */

void FUN_82b57c78(void)

{
  byte bVar1;
  int *piVar2;
  int *piVar4;
  undefined8 uVar3;
  byte *pbVar5;
  int iVar6;
  uint uVar7;
  int *piVar8;
  double extraout_f1;
  double dVar9;
  double dVar10;
  undefined4 auStack_70 [2];
  longlong lStack_68;
  longlong lStack_60;
  
  piVar4 = (int *)FUN_82efc8f4();
  piVar2 = (int *)*piVar4;
  if (piVar2 != (int *)0x0) {
    dVar10 = extraout_f1;
    uVar3 = (**(code **)(*piVar2 + 0x120))(piVar2,piVar4[0x37]);
    piVar4[0x3a] = piVar4[0x34];
    piVar8 = piVar4 + 0x38;
    while (pbVar5 = (byte *)func_0x82235ed8(piVar8), pbVar5 != (byte *)0x0) {
      bVar1 = *pbVar5;
      if (bVar1 < 0xf0) {
        if (bVar1 == 0xef) {
          iVar6 = piVar4[0xf];
          if ((iVar6 < 700) || (0x2c3 < iVar6)) {
            if ((iVar6 == 0xc3) && (piVar2[0x3bf] != 0)) {
              FUN_82b57b50(piVar4,0x15,0x10,0,1);
            }
            else {
              (**(code **)(*piVar2 + 0x178))(piVar2,uVar3,0);
            }
          }
          else {
            uVar7 = func_0x82ecf7e8(0xb,0);
            auStack_70[0] = 0x2ee;
            auStack_70[1] = 0x2ef;
            FUN_82b57b50(piVar4,auStack_70[uVar7 & 1],0x10,0,1);
          }
        }
        else if (bVar1 == 1) {
          dVar9 = (double)func_0x82235e00(*piVar8,*(undefined4 *)(pbVar5 + 4));
          piVar4[0x34] = (int)(float)dVar9;
          func_0x82235e70(piVar8);
          piVar4[0x36] = piVar4[0x36] + 1;
          iVar6 = func_0x82bf3cb8(piVar4[0x3e],*(undefined4 *)(piVar4[0x3e] + 8));
          if ((iVar6 == 2) && (piVar4[0x41] <= piVar4[0x36])) {
            (**(code **)(*piVar2 + 0x178))(piVar2,uVar3,1);
          }
        }
        else if (bVar1 == 0x34) {
          if (*(int *)(pbVar5 + 4) == 2) {
            piVar4[3] = 0;
            piVar4[0xd] = *(int *)(pbVar5 + 8);
            lStack_68 = (longlong)*(int *)(pbVar5 + 0xc);
            piVar4[0xe] = (int)(float)lStack_68;
            piVar4[0x11] = 0;
            piVar4[0x10] = 0x100;
            piVar4[0x13] = piVar4[0x3b];
            piVar4[0x2b] = 1;
          }
          else {
            if (*(int *)(pbVar5 + 4) == 3) {
              lStack_60 = (longlong)*(int *)(pbVar5 + 0xc);
              FUN_82b57738((double)lStack_60,piVar4,*(undefined4 *)(pbVar5 + 8));
            }
            piVar4[0x2b] = 1;
          }
        }
      }
      else if (bVar1 == 0xf0) {
        if (piVar2[0x1e3] != 0) {
          *(undefined4 *)(piVar2[0x1e3] + 0x17c) = 1;
        }
      }
      else if ((bVar1 == 0xf1) && (piVar2[0x1e3] != 0)) {
        *(undefined4 *)(piVar2[0x1e3] + 0x17c) = 0;
      }
    }
    piVar4[0x34] = (int)(float)((double)(float)piVar4[0x34] + dVar10);
  }
  return;
}

