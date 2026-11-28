// rea decompile_all
// name: FUN_82bcce28
// address: 0x82bcce28
// body: available
// range: 0x82bcce28-0x82bcd2b7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bcce28(void)

{
  int iVar5;
  undefined8 uVar1;
  ulonglong uVar2;
  undefined8 uVar3;
  int iVar6;
  ulonglong uVar4;
  undefined4 uVar7;
  int *piVar8;
  char *local_a0;
  char *local_9c;
  char *local_98;
  undefined1 auStack_90 [32];
  undefined1 auStack_70 [32];
  undefined1 auStack_50 [80];
  
  iVar5 = FUN_82efc904();
  uVar1 = func_0x8279c6c8();
  func_0x8279d358(0x12);
  func_0x827a8198(auStack_70,*(undefined4 *)(iVar5 + 0x3c),0);
  uVar2 = func_0x82c67238(auStack_70,0xffffffff821357cc);
  if ((uVar2 & 0xffffffff) != 0) {
    func_0x827a8198(auStack_90,uVar2,0);
    uVar2 = func_0x82c67238(auStack_90,0xffffffff821357bc);
    if (((uVar2 & 0xffffffff) != 0) &&
       (uVar3 = func_0x827a7c18(auStack_90,0xffffffff821357bc), 0 < (int)uVar3)) {
      iVar6 = func_0x8279d3b0();
      if (iVar6 == 0) {
        uVar4 = func_0x8279dd90((int)uVar3 + 0xf >> 4,0);
      }
      else {
        uVar4 = func_0x8279cf88(uVar3);
      }
      *(int *)(iVar5 + 0x48) = (int)uVar4;
      if ((uVar4 & 0xffffffff) != 0) {
        FUN_82efcac0(uVar4,uVar2,uVar3);
        uVar2 = func_0x82220188(0x1c);
        if ((uVar2 & 0xffffffff) == 0) {
          uVar7 = 0;
        }
        else {
          uVar7 = func_0x827a8198(uVar2,*(undefined4 *)(iVar5 + 0x48),0);
        }
        *(undefined4 *)(iVar5 + 0x50) = uVar7;
      }
    }
    uVar2 = func_0x82c67238(auStack_90,0xffffffff821357ac);
    if (((uVar2 & 0xffffffff) != 0) &&
       (uVar3 = func_0x827a7c18(auStack_90,0xffffffff821357ac), 0 < (int)uVar3)) {
      iVar6 = func_0x8279d3b0();
      if (iVar6 == 0) {
        uVar4 = func_0x8279dd90((int)uVar3 + 0xf >> 4,0);
      }
      else {
        uVar4 = func_0x8279cf88(uVar3);
      }
      *(int *)(iVar5 + 0x4c) = (int)uVar4;
      if ((uVar4 & 0xffffffff) != 0) {
        FUN_82efcac0(uVar4,uVar2,uVar3);
        uVar2 = func_0x82220188(0x1c);
        if ((uVar2 & 0xffffffff) == 0) {
          uVar7 = 0;
        }
        else {
          uVar7 = func_0x827a8198(uVar2,*(undefined4 *)(iVar5 + 0x4c),0);
        }
        *(undefined4 *)(iVar5 + 0x54) = uVar7;
      }
    }
    uVar2 = func_0x82c67238(auStack_90,0xffffffff8213579c);
    if ((uVar2 & 0xffffffff) != 0) {
      func_0x827a8198(auStack_50,uVar2,0);
      piVar8 = (int *)func_0x82220188(0x34);
      if (piVar8 == (int *)0x0) {
        piVar8 = (int *)0x0;
      }
      else {
        func_0x82757d48();
        *piVar8 = (int)&DAT_820e8564;
      }
      *(int **)(iVar5 + 0x58) = piVar8;
      (**(code **)(*piVar8 + 8))(piVar8,auStack_50,0,0,0,0,0,0);
      func_0x827a8250(auStack_50);
    }
    uVar2 = func_0x82c67238(auStack_90,0xffffffff8213578c);
    if ((uVar2 & 0xffffffff) != 0) {
      func_0x827a8198(auStack_50,uVar2,0);
      piVar8 = (int *)func_0x82220188(0x34);
      if (piVar8 == (int *)0x0) {
        piVar8 = (int *)0x0;
      }
      else {
        func_0x82757d48();
        *piVar8 = (int)&DAT_820e8564;
      }
      *(int **)(iVar5 + 0x5c) = piVar8;
      (**(code **)(*piVar8 + 8))(piVar8,auStack_50,0,0,0,0,0,0);
      func_0x827a8250(auStack_50);
    }
    func_0x827a8250(auStack_90);
  }
  uVar2 = func_0x82c67238(auStack_70,0xffffffff82135780);
  if ((uVar2 & 0xffffffff) != 0) {
    func_0x827a8198(auStack_50,uVar2,0);
    piVar8 = (int *)func_0x82220188(0x34);
    if (piVar8 == (int *)0x0) {
      piVar8 = (int *)0x0;
    }
    else {
      func_0x82757d48();
      *piVar8 = (int)&DAT_820e8564;
    }
    *(int **)(iVar5 + 0x60) = piVar8;
    (**(code **)(*piVar8 + 4))(piVar8,auStack_50,0,0,0,0);
    func_0x827a8250(auStack_50);
  }
  local_a0 = "glove";
  local_9c = "glove_wfa";
  local_98 = "pride_glove";
  uVar2 = func_0x82c67238(auStack_70,0xffffffff82135774);
  if ((uVar2 & 0xffffffff) != 0) {
    func_0x827a8198(auStack_50,uVar2,0);
    piVar8 = (int *)func_0x82220188(0x34);
    if (piVar8 == (int *)0x0) {
      piVar8 = (int *)0x0;
    }
    else {
      func_0x82757d48();
      *piVar8 = (int)&DAT_820e8564;
    }
    *(int **)(iVar5 + 100) = piVar8;
    (**(code **)(*piVar8 + 8))(piVar8,auStack_50,0,0,0,0,3,&local_a0);
    func_0x827a8250(auStack_50);
  }
  uVar2 = func_0x82c67238(auStack_70,0xffffffff82135768);
  if ((uVar2 & 0xffffffff) != 0) {
    uVar3 = func_0x827a7c18(auStack_70,0xffffffff82135768);
    iVar6 = func_0x82220188(0x20);
    if (iVar6 == 0) {
      piVar8 = (int *)0x0;
    }
    else {
      piVar8 = (int *)func_0x82788100();
    }
    *(int **)(iVar5 + 0x68) = piVar8;
    (**(code **)(*piVar8 + 0x14))(0x3ff0000000000000,piVar8,uVar2,uVar3,0);
  }
  func_0x827a91b0(iVar5);
  func_0x827a8250(auStack_70);
  func_0x8279d358(uVar1);
  return;
}

