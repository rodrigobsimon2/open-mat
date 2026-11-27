// rea decompile_all
// name: entry
// address: 0x82cf1a18
// body: available
// range: 0x82cf1a18-0x82cf1cef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 681294ed3f6a79f7ff3c7bb5e395d5f4217630a6c8e367528cca2b6a5cafe2c3
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/submission_minigame_probe/seeds.tsv (sha256 7bbb13b22fa1bd96b9b75c6f1125c9d2ba8c10dd9418b042ec02c667af2075bc: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,undefined8 param_2)

{
  float fVar1;
  bool bVar2;
  int *piVar4;
  int iVar5;
  longlong lVar3;
  
  piVar4 = (int *)FUN_82efc90c();
  if (piVar4[1] != 0) {
    func_0x82cf22f0();
  }
  if (iRam8333a564 == 0) {
    fVar1 = *(float *)(*piVar4 + 0x3d1c);
    if (0.0 < fVar1) {
      *(float *)(*piVar4 + 0x3d1c) = -(fRam833c80f0 * fRam8333a044 - fVar1);
    }
    if (*(float *)(*piVar4 + 0x3d1c) < 0.0) {
      *(undefined4 *)(*piVar4 + 0x3d1c) = 0;
    }
  }
  bVar2 = true;
  iVar5 = func_0x82ed0da8();
  if (iVar5 != 0) {
    lVar3 = func_0x82b43f30(*piVar4);
    bVar2 = lVar3 != 0;
  }
  iVar5 = (**(code **)(*piRam83574a10 + 0x38))();
  if ((iVar5 != 0) && (bVar2)) {
    iVar5 = (int)param_2;
    if (iVar5 == -1) {
      func_0x82cef770(piVar4,0xffffffffffffffff);
      func_0x82ceb8a0(piVar4,param_2);
      return;
    }
    if ((99 < iVar5) && (iVar5 < 0x75)) {
      func_0x82cf1420(piVar4,param_2);
      func_0x82ceb8a0(piVar4,param_2);
      return;
    }
    if ((199 < iVar5) && (iVar5 < 0xdc)) {
      func_0x82cf1548(piVar4,param_2);
      func_0x82ceb8a0(piVar4,param_2);
      return;
    }
    if ((299 < iVar5) && (iVar5 < 0x140)) {
      func_0x82cf1690(piVar4,param_2);
      func_0x82ceb8a0(piVar4,param_2);
      return;
    }
    if ((499 < iVar5) && (iVar5 < 0x1fb)) {
      func_0x82cf17d8(piVar4,param_2);
      func_0x82ceb8a0(piVar4,param_2);
      return;
    }
    if ((399 < iVar5) && (iVar5 < 0x196)) {
      func_0x82cefc90(piVar4,param_2);
      func_0x82ceb8a0(piVar4,param_2);
      return;
    }
    if ((999 < iVar5) && (iVar5 < 0x3ef)) {
      func_0x82cefd40(piVar4,param_2);
      func_0x82ceb8a0(piVar4,param_2);
      return;
    }
    if ((1999 < iVar5) && (iVar5 < 0x7d4)) {
      func_0x82cefe58(piVar4,param_2);
      func_0x82ceb8a0(piVar4,param_2);
      return;
    }
    if ((9999 < iVar5) && (iVar5 < 0x2717)) {
      func_0x82cf1898(piVar4,param_2);
      func_0x82ceb8a0(piVar4,param_2);
      return;
    }
    if ((0x2773 < iVar5) && (iVar5 < 0x277b)) {
      func_0x82cf1958(piVar4,param_2);
      func_0x82ceb8a0(piVar4,param_2);
      return;
    }
    if ((0x2b5b < iVar5) && (iVar5 < 0x2b60)) {
      func_0x82cefef0(piVar4,param_2);
    }
  }
  func_0x82ceb8a0(piVar4,param_2);
  return;
}

