// rea decompile_all
// name: FUN_82a35588
// address: 0x82a35588
// body: available
// range: 0x82a35588-0x82a358c7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82a35588(void)

{
  undefined4 uVar1;
  int *piVar5;
  ulonglong uVar2;
  int iVar6;
  undefined8 uVar3;
  undefined8 uVar4;
  uint uVar7;
  int iVar8;
  int *piVar9;
  int *piVar10;
  longlong lVar11;
  double dVar12;
  double dVar13;
  byte bStack_8f;
  int *local_80;
  int *local_7c;
  int *local_78;
  int *local_74;
  int *local_70;
  int *local_6c;
  int *local_68;
  int *local_64;
  int *local_60;
  int *local_5c;
  
  piVar5 = (int *)FUN_82efc8f8();
  uVar2 = func_0x828fa750();
  if ((uVar2 & 0xffffffff) == 0) {
    return;
  }
  iVar6 = func_0x828fa9f8(uVar2,2);
  if (iVar6 == 0) {
    return;
  }
  uVar3 = func_0x82921838(piVar5,0xffffffff8211c238);
  uVar4 = func_0x82921838(piVar5,(&PTR_s_Eye_Caption_LIST_8332a758)[iVar6]);
  uVar4 = func_0x829218c0(piVar5,uVar4);
  func_0x829218f8(piVar5,uVar3,uVar4);
  lVar11 = 0;
  if (iVar6 - 1U < 6) {
    if (iVar6 == 2) {
      iVar8 = 8;
    }
    else if (iVar6 == 3) {
      iVar8 = 0xf;
    }
    else if (iVar6 == 4) {
      iVar8 = 0x16;
    }
    else if (iVar6 == 5) {
      iVar8 = 0x1b;
    }
    else {
      if (iVar6 == 1) {
        piVar5[0x79] = 0;
        goto LAB_82a35664;
      }
      iVar8 = 0x22;
    }
    piVar5[0x79] = iVar8;
  }
LAB_82a35664:
  uVar3 = func_0x82921838(piVar5,(&PTR_s_Eye_Caption_LIST_8332a758)[iVar6]);
  func_0x829218c0(piVar5,uVar3);
  iVar6 = func_0x829f6818();
  piVar5[0x7a] = iVar6;
  piVar9 = piVar5 + 0x88;
  func_0x827a4850(piVar9,0x50);
  uVar1 = DAT_833e0418;
  piVar10 = piVar9;
  if (0 < piVar5[0x7a]) {
    do {
      uVar7 = piVar5[0x79];
      iVar6 = func_0x827dcba8(uVar1);
      uVar3 = func_0x827ea3a8(*(undefined4 *)(iVar6 + 0xe8),(ulonglong)uVar7 + lVar11);
      func_0x8230f170(piVar10,4,0xffffffff82010330,uVar3);
      lVar11 = lVar11 + 1;
      piVar10 = piVar10 + 2;
    } while ((int)lVar11 < piVar5[0x7a]);
  }
  func_0x827a4850(&local_80,0x28);
  local_7c = piVar5 + 0x8a;
  local_78 = piVar5 + 0x8c;
  local_74 = piVar5 + 0x8e;
  local_70 = piVar5 + 0x90;
  local_6c = piVar5 + 0x92;
  local_68 = piVar5 + 0x94;
  local_64 = piVar5 + 0x96;
  local_60 = piVar5 + 0x98;
  local_5c = piVar5 + 0x9a;
  local_80 = piVar9;
  uVar3 = func_0x82921838(piVar5,0xffffffff8211c228);
  iVar6 = piVar5[0x7a];
  iVar8 = *piVar5;
  uVar3 = func_0x829218c0(piVar5,uVar3);
  (**(code **)(iVar8 + 0xd8))(piVar5,uVar3,iVar6,iVar6,&local_80,0);
  iVar6 = func_0x827dd5f0(DAT_833e0418);
  iVar6 = *(int *)(iVar6 + 0x184);
  uVar7 = func_0x82901ae8(iVar6 >> 0x16,(iVar6 << 10) >> 0x18,(iVar6 << 0x12) >> 0x18,0);
  dVar12 = 0.00390625;
  dVar13 = 1.0;
  (**(code **)(*piVar5 + 0xa0))
            (-(double)((float)(uVar7 >> 0x18) * 0.00390625 - 1.0),0x3ff0000000000000,piVar5,
             0xffffffff8211c20c,0xffffffff8211c214,0xffffffff8211c220,0,0xffffffff82120000,
             *(code **)(*piVar5 + 0xa0),0);
  bStack_8f = (byte)(uVar7 >> 0x10);
  (**(code **)(*piVar5 + 0xa0))
            (-(double)(float)((double)bStack_8f * dVar12 - dVar13),dVar13,piVar5,0xffffffff8211c204,
             0xffffffff8211c214,0xffffffff8211c220,0,*piVar5,bStack_8f,0);
  (**(code **)(*piVar5 + 0xa0))
            (-(double)(float)((double)(uVar7 >> 8 & 0xff) * dVar12 - dVar13),dVar13,piVar5,
             0xffffffff8211c1fc,0xffffffff8211c214,0xffffffff8211c220,0);
  return;
}

