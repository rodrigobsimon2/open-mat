// rea decompile_all
// name: FUN_82cc7490
// address: 0x82cc7490
// body: available
// range: 0x82cc7490-0x82cc7957 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c96ec0ed23d82c36cc7e39de3df30c79e86ca29667c7b68cd5493e54bfb32635
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/callers_probe/seeds.tsv (sha256 deeb3770b87e611811d1e40cb95427e34f4d83e9fe3062536e9ec0cd2a87a16e: 43 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 42 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cc7490(void)

{
  int iVar4;
  undefined8 uVar1;
  int iVar5;
  int *piVar6;
  undefined4 uVar7;
  int iVar8;
  ulonglong uVar2;
  int iVar9;
  longlong lVar3;
  longlong lVar10;
  undefined4 *puVar11;
  int *piVar12;
  undefined8 uVar13;
  undefined1 auStack_b0 [32];
  undefined1 auStack_90 [144];
  
  iVar4 = FUN_82efc8e8();
  func_0x82cc63f8();
  uVar7 = *(undefined4 *)(iVar4 + 8);
  uVar1 = func_0x8279c6c8();
  func_0x8279d358(uVar7);
  puVar11 = (undefined4 *)(iVar4 + 0x438);
  piVar12 = (int *)(iVar4 + 0x28);
  lVar10 = 0x1c;
  uVar13 = 0x3ff0000000000000;
  do {
    if (*piVar12 != 0) {
      iVar5 = func_0x8279d3b0();
      if (iVar5 == 0) {
        iVar5 = func_0x8279dd90(2,1);
      }
      else {
        iVar5 = func_0x8279cf88(0x20);
      }
      if (iVar5 == 0) {
        piVar6 = (int *)0x0;
      }
      else {
        piVar6 = (int *)func_0x82788100();
      }
      *puVar11 = piVar6;
      (**(code **)(*piVar6 + 0x14))(uVar13,piVar6,*piVar12,piVar12[2],0);
    }
    lVar10 = lVar10 + -1;
    puVar11 = puVar11 + 1;
    piVar12 = piVar12 + 4;
  } while (lVar10 != 0);
  func_0x82cc67e0(iVar4);
  if (*(int *)(iVar4 + 0x1e8) != 0) {
    iVar5 = func_0x8279d3b0();
    if (iVar5 == 0) {
      iVar5 = func_0x8279dd90(4,1);
    }
    else {
      iVar5 = func_0x8279cf88(0x34);
    }
    if (iVar5 == 0) {
      uVar7 = 0;
    }
    else {
      uVar7 = func_0x82785de0();
    }
    *(undefined4 *)(iVar4 + 0x4a8) = uVar7;
    func_0x827a8198(auStack_90,*(undefined4 *)(iVar4 + 0x1e8),0);
    (**(code **)(**(int **)(iVar4 + 0x4a8) + 4))(*(int **)(iVar4 + 0x4a8),auStack_90,0,0,0,0);
    if (DAT_833c8bd8 != 0) {
      func_0x82cc7388(iVar4,*(undefined8 *)(DAT_833c8bd8 + 8));
    }
    func_0x827a8250(auStack_90);
  }
  if (*(int *)(iVar4 + 0x328) != 0) {
    iVar5 = func_0x8279d3b0();
    if (iVar5 == 0) {
      iVar5 = func_0x8279dd90(1,1);
    }
    else {
      iVar5 = func_0x8279cf88(0x10);
    }
    if (iVar5 == 0) {
      uVar13 = 0;
    }
    else {
      uVar13 = func_0x8232df18();
    }
    *(int *)(iVar4 + 0x524) = (int)uVar13;
    func_0x82c7f830(uVar13,*(undefined4 *)(iVar4 + 0x328));
  }
  puVar11 = (undefined4 *)(iVar4 + 0x4ac);
  piVar12 = (int *)(iVar4 + 0x1f8);
  lVar10 = 0x1e;
  do {
    if (*piVar12 != 0) {
      iVar5 = piVar12[2];
      iVar8 = func_0x8279d3b0();
      if (iVar8 == 0) {
        uVar13 = func_0x8279dd90(iVar5 + 0xfU >> 4,2);
      }
      else {
        uVar13 = func_0x8279cf88(iVar5);
      }
      *puVar11 = (int)uVar13;
      thunk_EXT_FUN_823c81f8(uVar13,*piVar12,piVar12[2]);
    }
    lVar10 = lVar10 + -1;
    puVar11 = puVar11 + 1;
    piVar12 = piVar12 + 4;
  } while (lVar10 != 0);
  iVar5 = *(int *)(iVar4 + 0x510);
  if ((*(int *)(iVar4 + 0x50c) != 0) && (iVar5 != 0)) {
    func_0x827a8198(auStack_b0,*(int *)(iVar4 + 0x50c),0);
    func_0x827a8198(auStack_90,iVar5,0);
    uVar2 = func_0x827a7b28(auStack_b0);
    func_0x827a7b28(auStack_90);
    if ((uVar2 & 0xffffffff) < 0x15555556) {
      lVar10 = (uVar2 + (uVar2 & 0x7fffffff) * 2 & 0x3fffffff) << 2;
    }
    else {
      lVar10 = -1;
    }
    iVar5 = func_0x8279d3b0();
    if (iVar5 == 0) {
      uVar7 = func_0x8279dd90((lVar10 + 0xfU & 0xffffffff) >> 4,2);
    }
    else {
      uVar7 = func_0x8279cf88(lVar10);
    }
    iVar5 = (int)uVar2;
    *(int *)(iVar4 + 0x52c) = iVar5;
    lVar10 = 0;
    *(undefined4 *)(iVar4 + 0x528) = uVar7;
    if (0 < iVar5) {
      iVar8 = 0;
      do {
        piVar12 = (int *)(iVar8 + *(int *)(iVar4 + 0x528));
        uVar13 = func_0x827a7e90(auStack_b0,lVar10);
        iVar9 = FUN_827a4b28(uVar13,0,0,0);
        piVar12[1] = iVar9;
        uVar13 = func_0x827a7e90(auStack_90,lVar10);
        iVar9 = FUN_827a4b28(uVar13,0,0,0);
        piVar12[2] = iVar9;
        uVar13 = func_0x827a7b40(auStack_b0,lVar10);
        iVar9 = func_0x82248750(uVar13,0xffffffff82142e0c);
        if (iVar9 == 0) {
          *piVar12 = 0;
        }
        else {
          iVar9 = func_0x82248750(uVar13,0xffffffff82142e14);
          if (iVar9 == 0) {
            *piVar12 = 1;
          }
          else {
            lVar3 = func_0x82248750(uVar13,0xffffffff82142e1c);
            *piVar12 = (-(uint)(lVar3 != 0) & 0xfffffffd) + 2;
          }
        }
        lVar10 = lVar10 + 1;
        iVar8 = iVar8 + 0xc;
      } while ((int)lVar10 < iVar5);
    }
    func_0x827a8250(auStack_90);
    func_0x827a8250(auStack_b0);
  }
  if (*(int *)(iVar4 + 0x504) != 0) {
    if ((DAT_83356230 & 1) == 0) {
      DAT_83356230 = DAT_83356230 | 1;
      func_0x82bd3fd8(0xffffffff83356208);
      FUN_82efd158(0xffffffff8324af78);
    }
    func_0x82bd40a0(0xffffffff83356208);
    uVar7 = *(undefined4 *)(iVar4 + 0x504);
    if ((DAT_83356230 & 1) == 0) {
      DAT_83356230 = DAT_83356230 | 1;
      func_0x82bd3fd8(0xffffffff83356208);
      FUN_82efd158(0xffffffff8324af78);
    }
    func_0x82bd36b0(0xffffffff83356208,uVar7,iVar4);
  }
  piVar12 = *(int **)(iVar4 + 0x24);
  if (piVar12 != (int *)0x0) {
    (**(code **)(*piVar12 + 4))(piVar12,1);
  }
  puVar11 = *(undefined4 **)(iVar4 + 0x20);
  *(undefined4 *)(iVar4 + 0x24) = 0;
  if (puVar11 != (undefined4 *)0x0) {
    (**(code **)*puVar11)(puVar11,1);
  }
  puVar11 = *(undefined4 **)(iVar4 + 0x53c);
  *(undefined4 *)(iVar4 + 0x20) = 0;
  if (puVar11 != (undefined4 *)0x0) {
    (**(code **)*puVar11)(puVar11,1);
  }
  *(undefined4 *)(iVar4 + 0x53c) = 0;
  *(undefined4 *)(iVar4 + 0x3dc) = 4;
  func_0x8279d358(uVar1);
  return;
}

