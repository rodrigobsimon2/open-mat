// rea decompile_all
// name: FUN_82d3a3e8
// address: 0x82d3a3e8
// body: available
// range: 0x82d3a3e8-0x82d3a7fb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d60c6bdddbe77d14acb212547b2ddbcb382d2c7271258e398a725e1b26ca81cc
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/sfx_referee_probe/seeds.tsv (sha256 1909ffe39fb02f0c00b9624aad1b67a2a946e366d100de6f3e7256a3cbbe0948: 114 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 113 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d3a3e8(undefined8 param_1,undefined8 param_2)

{
  undefined2 *puVar1;
  code *pcVar2;
  undefined4 uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  undefined8 uVar8;
  ulonglong uVar9;
  int *piVar10;
  undefined8 uVar11;
  undefined1 auStack_90 [144];
  
  piVar4 = (int *)FUN_82efc8fc();
  uVar3 = DAT_8344a8ac;
  func_0x82b29b88(DAT_8344a8ac,1);
  func_0x82b29c10(uVar3,0x687720ac);
  iVar5 = func_0x82b29cb0(uVar3,0xffffffffa43c5ef4,0);
  iVar6 = piVar4[0x49];
  puVar1 = *(undefined2 **)(iVar6 + 0x23c);
  *(undefined4 *)(iVar6 + 0x1f8) = 6;
  if (puVar1 == (undefined2 *)0x0) {
    *(undefined4 *)(iVar6 + 0x248) = 0;
  }
  else {
    if (iVar5 == 0) {
      *puVar1 = 0;
    }
    else {
      func_0x827a0a78(puVar1,*(undefined2 *)(iVar6 + 0x240));
    }
    *(undefined4 *)(iVar6 + 0x248) = 1;
  }
  iVar5 = func_0x82b29cb0(uVar3,0xffffffffa43c5ef5,0);
  iVar6 = piVar4[0x49];
  puVar1 = *(undefined2 **)(iVar6 + 0x290);
  *(undefined4 *)(iVar6 + 0x24c) = 7;
  if (puVar1 == (undefined2 *)0x0) {
    *(undefined4 *)(iVar6 + 0x29c) = 0;
  }
  else {
    if (iVar5 == 0) {
      *puVar1 = 0;
    }
    else {
      func_0x827a0a78(puVar1,*(undefined2 *)(iVar6 + 0x294));
    }
    *(undefined4 *)(iVar6 + 0x29c) = 1;
  }
  iVar5 = func_0x82b29cb0(uVar3,0xffffffffed7885e5,0);
  iVar6 = piVar4[0x49];
  puVar1 = *(undefined2 **)(iVar6 + 0x38c);
  *(undefined4 *)(iVar6 + 0x348) = 10;
  if (puVar1 == (undefined2 *)0x0) {
    *(undefined4 *)(iVar6 + 0x398) = 0;
  }
  else {
    if (iVar5 == 0) {
      *puVar1 = 0;
    }
    else {
      func_0x827a0a78(puVar1,*(undefined2 *)(iVar6 + 0x390));
    }
    *(undefined4 *)(iVar6 + 0x398) = 1;
  }
  iVar6 = func_0x82ecea00(DAT_835748f4);
  if (iVar6 != 0) {
    iVar5 = func_0x82b29cb0(uVar3,0xffffffffed7885e5,0);
    iVar6 = piVar4[0x49];
    puVar1 = *(undefined2 **)(iVar6 + 0xec);
    *(undefined4 *)(iVar6 + 0xa8) = 2;
    if (puVar1 == (undefined2 *)0x0) {
      *(undefined4 *)(iVar6 + 0xf8) = 0;
    }
    else {
      if (iVar5 == 0) {
        *puVar1 = 0;
      }
      else {
        func_0x827a0a78(puVar1,*(undefined2 *)(iVar6 + 0xf0));
      }
      *(undefined4 *)(iVar6 + 0xf8) = 1;
    }
  }
  iVar6 = func_0x82ecea20(DAT_835748f4);
  if (iVar6 != 0) {
    iVar5 = func_0x82b29cb0(uVar3,0xffffffffa43c5ef4,0);
    iVar6 = piVar4[0x49];
    puVar1 = *(undefined2 **)(iVar6 + 0x584);
    *(undefined4 *)(iVar6 + 0x540) = 0x10;
    if (puVar1 == (undefined2 *)0x0) {
      *(undefined4 *)(iVar6 + 0x590) = 0;
    }
    else {
      if (iVar5 == 0) {
        *puVar1 = 0;
      }
      else {
        func_0x827a0a78(puVar1,*(undefined2 *)(iVar6 + 0x588));
      }
      *(undefined4 *)(iVar6 + 0x590) = 1;
    }
    iVar5 = func_0x82b29cb0(uVar3,0xffffffffa43c5ef5,0);
    iVar6 = piVar4[0x49];
    puVar1 = *(undefined2 **)(iVar6 + 0x5d8);
    *(undefined4 *)(iVar6 + 0x594) = 0x11;
    if (puVar1 == (undefined2 *)0x0) {
      *(undefined4 *)(iVar6 + 0x5e4) = 0;
    }
    else {
      if (iVar5 == 0) {
        *puVar1 = 0;
      }
      else {
        func_0x827a0a78(puVar1,*(undefined2 *)(iVar6 + 0x5dc));
      }
      *(undefined4 *)(iVar6 + 0x5e4) = 1;
    }
  }
  (**(code **)(*piVar4 + 0x130))(piVar4,0xffffffffffffffff,0xffffffffffffffff,1);
  (**(code **)(*piVar4 + 0x130))(piVar4,1,0xffffffffffffffff,1);
  pcVar2 = *(code **)(*piVar4 + 0x44);
  uVar11 = 0;
  if (piVar4[0x94] == 0) {
    (*pcVar2)(0,piVar4,0xffffffffffffffff,0xffffffff8201091c,pcVar2,1,0);
    uVar8 = 0xffffffff82125d94;
  }
  else {
    (*pcVar2)(0,piVar4,0xffffffffffffffff,0xffffffff82125da0,pcVar2,1,0);
    uVar8 = 0xffffffff820108e4;
  }
  (**(code **)(*piVar4 + 0x44))(uVar11,piVar4,0xffffffffffffffff,uVar8);
  func_0x82d3c480(piVar4,param_2);
  uVar9 = 0;
  piVar10 = piVar4 + 0x96;
  do {
    piVar7 = (int *)func_0x8279f778(uVar9);
    if (*piVar7 == 0) {
      piVar10[1] = 0;
      uVar8 = 0xffffffff82106a18;
      *piVar10 = 0;
    }
    else {
      piVar10[1] = 1;
      *piVar10 = 1;
      uVar8 = 0xffffffff821069bc;
    }
    func_0x827a0878(auStack_90,0x40,uVar8,uVar9);
    (**(code **)(*piVar4 + 0x44))(uVar11,piVar4,0xffffffffffffffff,auStack_90);
    uVar9 = uVar9 + 1;
    piVar10 = piVar10 + 3;
  } while ((uVar9 & 0xffffffff) < 4);
  FUN_827d26f8(DAT_833dfa84,0x388e8c70,3);
  return;
}

