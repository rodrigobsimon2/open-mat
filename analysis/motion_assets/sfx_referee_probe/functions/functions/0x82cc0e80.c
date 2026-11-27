// rea decompile_all
// name: FUN_82cc0e80
// address: 0x82cc0e80
// body: available
// range: 0x82cc0e80-0x82cc1177 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82cc0e80(void)

{
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  ulonglong uVar1;
  undefined8 uVar5;
  int in_r6;
  int iVar6;
  undefined4 *puVar7;
  int iVar8;
  longlong lVar9;
  undefined1 auStack_70 [112];
  
  puVar2 = (undefined4 *)FUN_82efc8fc();
  func_0x82ca13f8();
  *puVar2 = &DAT_8213c9b0;
  puVar2[0x1d3b] = 0;
  puVar2[0x1d3c] = 0;
  puVar7 = puVar2 + 0x1d3c;
  lVar9 = 9;
  do {
    puVar7 = puVar7 + 1;
    *puVar7 = 0;
    lVar9 = lVar9 + -1;
  } while (lVar9 != 0);
  puVar2[0x1d3d] = 0;
  *(undefined2 *)(puVar2 + 0x1d3e) = 0;
  *(undefined2 *)((int)puVar2 + 0x74fa) = 0;
  *(undefined2 *)(puVar2 + 0x1d3f) = 0;
  *(undefined2 *)((int)puVar2 + 0x74fe) = 0;
  *(undefined1 *)(puVar2 + 0x1d40) = 0;
  *(undefined1 *)((int)puVar2 + 0x7501) = 0;
  *(undefined1 *)((int)puVar2 + 0x7502) = 0;
  *(undefined1 *)((int)puVar2 + 0x7503) = 0;
  *(undefined2 *)(puVar2 + 0x1d41) = 0xfa;
  *(undefined2 *)((int)puVar2 + 0x7506) = 0x32;
  *(undefined2 *)(puVar2 + 0x1d42) = 300;
  puVar2[0x1d95] = 0x43480000;
  puVar2[0x1db8] = 0;
  puVar2[0x1db9] = 0;
  puVar2[0x1dbe] = 0;
  puVar2[0x1dbd] = 0;
  puVar2[0x1dbc] = 0;
  puVar2[0x1dbf] = 0x3f800000;
  puVar2[0x1dc2] = 4;
  puVar2[0x1dc0] = 0;
  puVar2[0x1dba] = 0;
  puVar2[0x1dc1] = 0;
  puVar2[0x1dc3] = 0;
  puVar2[0x1dca] = 0;
  puVar2[0x1dcc] = 0;
  puVar2[0x1dd2] = 0;
  puVar2[0x1dd1] = 0;
  puVar2[0x1dd0] = 0;
  puVar2[0x1dd3] = 0x3f800000;
  func_0x82cb8478(puVar2 + 0x1dd4);
  lVar9 = 0;
  puVar2[0x19c] = 0xffffffff;
  iVar4 = 0x17c;
  puVar2[0x19d] = 0xffffffff;
  do {
    if (((int)lVar9 < 0) || (9 < (int)lVar9)) {
      iVar6 = 0;
    }
    else {
      iVar6 = *(int *)(iVar4 + DAT_83574a08);
    }
    lVar9 = lVar9 + 1;
    if ((lVar9 < 0) || (9 < (int)lVar9)) {
      iVar8 = 0;
    }
    else {
      iVar8 = *(int *)(iVar4 + DAT_83574a08 + 4);
    }
    if ((iVar6 != 0) && (iVar8 != 0)) {
      iVar8 = *(int *)(iVar8 + 0x2efc);
      iVar6 = *(int *)(iVar6 + 0x2efc);
      if (iVar6 < iVar8) {
        if (iVar8 == -1) {
          uVar3 = func_0x82ed0768();
          puVar2[0xbbf] = uVar3;
        }
        else {
          puVar2[0xbbf] = iVar8;
        }
      }
      else if (iVar6 == -1) {
        uVar3 = func_0x82ed0768();
        puVar2[0xbbf] = uVar3;
      }
      else {
        puVar2[0xbbf] = iVar6;
      }
    }
    uVar3 = DAT_835749f0;
    iVar4 = iVar4 + 4;
  } while (iVar4 < 0x1a0);
  if ((DAT_835748fc == 2) || (DAT_835748fc == 3)) {
    uVar5 = 0xffffffff8213cbe4;
  }
  else {
    uVar5 = 0xffffffff8213cbf4;
  }
  iVar4 = func_0x8224a5b8(DAT_835749f0,uVar5,auStack_70);
  if ((iVar4 != 0) && (uVar1 = func_0x8224c598(uVar3,auStack_70,0), (uVar1 & 0xffffffff) != 0)) {
    uVar3 = func_0x82249e18();
    puVar2[0x1d3b] = uVar3;
    func_0x8224bc88(DAT_835749f0,uVar1);
  }
  if (-1 < in_r6) {
    puVar2[0x19c] = in_r6;
    puVar2[0x19d] = in_r6;
  }
  puVar2[0x1db6] = 0;
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    uVar1 = func_0x8279dd90(3,1);
  }
  else {
    uVar1 = func_0x8279cf88(0x28);
  }
  if ((uVar1 & 0xffffffff) == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = func_0x82e80570(uVar1,puVar2);
  }
  puVar2[0x1dca] = uVar3;
  func_0x82cc0910(puVar2);
  iVar4 = func_0x8279d3b0();
  if (iVar4 == 0) {
    uVar1 = func_0x8279dd90(1,1);
  }
  else {
    uVar1 = func_0x8279cf88(0xc);
  }
  if ((uVar1 & 0xffffffff) == 0) {
    puVar2[0x1df4] = 0;
  }
  else {
    uVar3 = func_0x82c4fa60(uVar1,puVar2);
    puVar2[0x1df4] = uVar3;
  }
  return puVar2;
}

