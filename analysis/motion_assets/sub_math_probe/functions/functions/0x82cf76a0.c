// rea decompile_all
// name: FUN_82cf76a0
// address: 0x82cf76a0
// body: available
// range: 0x82cf76a0-0x82cf7893 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1e1512da50c5e3c7ab7cc7846841073b0b9ff1cdc502b62ffab8f7775239c6bb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_math_probe/seeds.tsv (sha256 55a1701f1fca6397296ec1efd3a9cb334889f4f4ca819cdb9d52affdd8d011ef: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cf76a0(void)

{
  short sVar1;
  bool bVar2;
  bool bVar3;
  int iVar5;
  undefined8 uVar4;
  int iVar6;
  int iVar7;
  int iVar8;
  char cVar9;
  undefined1 auStack_70 [4];
  int local_6c;
  
  iVar5 = FUN_82efc90c();
  if (*(int *)(*(int *)(iVar5 + 0x6ee4) + 0x334) == 3) {
    uVar4 = func_0x82b9c7e8(iVar5,*(int *)(iVar5 + 0x6ee4) + 0x330);
    iVar6 = func_0x82b97330(iVar5,uVar4);
  }
  else {
    uVar4 = func_0x82b994e8();
    iVar6 = func_0x82b99578(iVar5,uVar4);
  }
  FUN_82efcac0(auStack_70,(ulonglong)*(uint *)(iVar5 + 0x6f14) + 0x330,0x50);
  if (local_6c == 3) {
    uVar4 = func_0x82b9c7e8(iVar5,auStack_70);
    iVar7 = func_0x82b97330(iVar5,uVar4);
  }
  else {
    uVar4 = func_0x82b994e8();
    iVar7 = func_0x82b99578(iVar5,uVar4);
  }
  iVar8 = func_0x82b9a478(iVar5,0);
  if ((iVar6 == 0) ||
     (((((*(short *)(iVar6 + 2) != 1 && (sVar1 = *(short *)(iVar6 + 4), sVar1 != 500)) &&
        (sVar1 != 600)) && ((sVar1 != 0x44c && (*(short *)(iVar6 + 2) != 5)))) &&
      ((sVar1 != 2000 && (sVar1 != 0x514)))))) {
    bVar2 = false;
  }
  else {
    bVar2 = true;
  }
  if ((iVar7 == 0) ||
     ((((*(short *)(iVar7 + 2) != 1 && (sVar1 = *(short *)(iVar7 + 4), sVar1 != 500)) &&
       ((sVar1 != 600 && (((sVar1 != 0x44c && (*(short *)(iVar7 + 2) != 5)) && (sVar1 != 2000))))))
      && (sVar1 != 0x514)))) {
    bVar3 = false;
  }
  else {
    bVar3 = true;
  }
  if (((iVar6 == 0) || (*(short *)(iVar6 + 10) != 0x26b)) || ((iVar8 == 0) != bVar2)) {
    if (((iVar7 != 0) && (*(short *)(iVar7 + 10) == 0x26b)) && ((iVar8 == 0) == bVar3)) {
      func_0x82b98d40(iVar5,10);
      cVar9 = func_0x82904660();
      if ((cVar9 != '\0') && (*(int *)(iVar5 + 0x5ddc) == 0)) {
        return 1;
      }
    }
    uVar4 = 2;
  }
  else {
    uVar4 = 0;
  }
  return uVar4;
}

