// rea decompile_all
// name: FUN_82ee6520
// address: 0x82ee6520
// body: available
// range: 0x82ee6520-0x82ee673f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 175a53b2fc4bfe54f477f67159b847f3707254aa823333f5507da532d5dc1e84
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sub_meter2_probe/seeds.tsv (sha256 321791dcb4a2dcab2007bad8a87a577d41f50b11468be88d9289d17b5262aa66: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ee6520(undefined8 param_1,float *param_2,undefined8 param_3,float *param_4)

{
  undefined8 uVar1;
  int iVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  
  uVar1 = FUN_82efc904();
  if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
    iVar2 = DAT_83576fd0[1];
  }
  else {
    iVar2 = *DAT_83576fd0;
  }
  dVar7 = (double)(longlong)*(int *)(iVar2 + 0xeb4);
  dVar4 = (double)FUN_82ee6390((double)*param_2,uVar1);
  *param_2 = (float)dVar4;
  dVar4 = (double)FUN_82ee6390((double)*param_4,param_3);
  dVar8 = 185.0;
  iVar2 = (int)uVar1;
  *param_4 = (float)dVar4;
  dVar4 = dVar8;
  if (((iVar2 < 0x4b0) || (0x4d7 < iVar2)) && ((iVar2 < 0x56e || (0x56f < iVar2)))) {
    dVar8 = (double)func_0x82bcc9c0(uRam83574a7c,uVar1);
  }
  iVar2 = (int)param_3;
  if (((iVar2 < 0x4b0) || (0x4d7 < iVar2)) && ((iVar2 < 0x56e || (0x56f < iVar2)))) {
    dVar4 = (double)func_0x82bcc9c0(uRam83574a7c,param_3);
  }
  dVar5 = (double)*param_4;
  dVar3 = (double)*param_2;
  dVar6 = (double)(float)(dVar5 - dVar3);
  if ((dVar7 < dVar6) || (dVar6 < -dVar7)) {
    if ((dVar8 <= dVar3) || (dVar4 <= dVar5)) {
      if ((dVar3 <= dVar8) || (dVar5 <= dVar4)) {
        *param_2 = (float)((double)(float)(dVar3 - dVar8) * (double)(float)(dVar7 / ABS(dVar6)) +
                          dVar8);
        *param_4 = (float)((double)(float)((double)*param_4 - dVar4) *
                           (double)(float)(dVar7 / ABS(dVar6)) + dVar4);
      }
      else if (dVar6 <= 0.0) {
        *param_2 = (float)(dVar5 + dVar7);
      }
      else {
        *param_4 = (float)(dVar3 + dVar7);
      }
    }
    else if (dVar6 <= 0.0) {
      *param_4 = (float)(dVar3 - dVar7);
    }
    else {
      *param_2 = (float)(dVar5 - dVar7);
    }
  }
  return;
}

