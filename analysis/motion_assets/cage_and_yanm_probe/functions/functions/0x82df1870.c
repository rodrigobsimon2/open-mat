// rea decompile_all
// name: entry
// address: 0x82df1870
// body: available
// range: 0x82df1870-0x82df1aa3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: e8955c3b604cc04a2a6585b056d4fe12790b60984f0e3690192c9bb1b210905a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82df1aa0 to 0x82efc940 FUN_82efc940 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/cage_and_yanm_probe/seeds.tsv (sha256 2a37ddcaeb963077828c787af6c8a87ba6114f8a8d56323462b74dd9ab03ebd4: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

{
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  undefined8 uVar1;
  undefined4 *puVar6;
  int *piVar7;
  double dVar8;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  float fStack_6c;
  undefined4 uStack_68;
  
  iVar2 = FUN_82efc8f0();
  puVar6 = (undefined4 *)&UNK_82154e58;
  piVar7 = (int *)(iVar2 + 4);
  dVar8 = -100.0;
  do {
    uStack_70 = *puVar6;
    uStack_68 = *(undefined4 *)(&UNK_82154e58 + ((int)piVar7 - iVar2));
    fStack_6c = (float)dVar8;
    iVar3 = func_0x8279d3b0();
    if (iVar3 == 0) {
      iVar3 = func_0x8279dd90(0xb,1);
    }
    else {
      iVar3 = func_0x8279cf88(0xb0);
    }
    if (iVar3 == 0) {
      iVar3 = 0;
    }
    else {
      iVar3 = func_0x82ead1c8();
    }
    iVar4 = func_0x8279d3b0();
    if (iVar4 == 0) {
      piVar5 = (int *)func_0x8279dd90(3,1);
    }
    else {
      piVar5 = (int *)func_0x8279cf88(0x30);
    }
    if (piVar5 == (int *)0x0) {
      piVar5 = (int *)0x0;
    }
    else {
      *piVar5 = (int)&UNK_82133290;
      piVar5[8] = 0;
      piVar5[9] = 0;
      func_0x8324bdc4(piVar5 + 1,0x400);
      piVar5[8] = 0;
      piVar5[9] = 1;
      piVar5[10] = 1;
      *piVar5 = (int)&UNK_8214f578;
      piVar5[0xb] = iVar3;
    }
    piVar7[-1] = iVar3;
    if (piVar5 != (int *)*piVar7) {
      if (piVar5 != (int *)0x0) {
        func_0x8324bda4(piVar5 + 1);
        piVar5[8] = 1;
        piVar5[10] = piVar5[10] + 1;
        piVar5[8] = 0;
        func_0x8324bdb4(piVar5 + 1);
      }
      if (*piVar7 != 0) {
        func_0x822c6270();
      }
      *piVar7 = (int)piVar5;
    }
    if (piVar5 != (int *)0x0) {
      func_0x8324bda4(piVar5 + 1);
      piVar5[8] = 1;
      piVar5[10] = piVar5[10] + -1;
      iVar3 = piVar5[10];
      piVar5[8] = 0;
      func_0x8324bdb4(piVar5 + 1);
      if (iVar3 == 0) {
        (**(code **)(*piVar5 + 4))(piVar5);
      }
    }
    func_0x82ead308(piVar7[-1],&uStack_70);
    puVar6 = puVar6 + 2;
    piVar7 = piVar7 + 2;
  } while ((int)puVar6 < -0x7deab168);
  if ((uRam83356230 & 1) == 0) {
    uRam83356230 = uRam83356230 | 1;
    func_0x82bd3fd8(0xffffffff83356208);
    FUN_82efd158(0xffffffff8324af78);
  }
  uVar1 = func_0x82bd31d8(0xffffffff83356208);
  uStack_80 = 0;
  uStack_7c = 0x3f800000;
  uStack_78 = 0;
  uStack_74 = 0x3f800000;
  func_0x82c44330(uVar1,0,&uStack_80);
  FUN_82efc940();
  return;
}

