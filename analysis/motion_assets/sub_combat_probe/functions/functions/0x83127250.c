// rea decompile_all
// name: FUN_83127250
// address: 0x83127250
// body: available
// range: 0x83127250-0x8312743f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 942ebbcf1a5ab41cce315fcd996b5bcbeda9ec1023765540973b41b3d9443aab
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_combat_probe/seeds.tsv (sha256 d64b20a8f839b4a45300b542d90bb1517f299274d98f0109a5977f2de52923b9: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ulonglong FUN_83127250(undefined8 param_1,int param_2,undefined8 param_3,undefined8 param_4,
                      int param_5,int param_6,undefined8 param_7)

{
  byte bVar1;
  undefined8 uVar2;
  int iVar3;
  undefined8 uVar4;
  ulonglong uVar5;
  uint uVar6;
  int *piVar7;
  
  uVar2 = FUN_82efc90c();
  uVar4 = param_4;
  iVar3 = func_0x83126f60(param_4);
  if (iVar3 != 0x180000) {
    iVar3 = func_0x83126bb8(uVar4);
    if (iVar3 != 0) {
      return 7;
    }
    if (param_5 == 5) {
      if (param_6 == 2) {
        iVar3 = func_0x83126f60(param_4);
        if (iVar3 == 0x800000) {
          return 8;
        }
        return 5;
      }
      iVar3 = func_0x831259d0(uVar2,param_3);
      if ((iVar3 != 0) && (*(char *)((int)param_4 + 3) == '9')) {
        return 0xc;
      }
    }
    else {
      if (param_5 == 7) {
        bVar1 = *(byte *)((int)param_4 + 3);
        uVar5 = (ulonglong)bVar1;
        if (((char)bVar1 < '0') || ('9' < (char)bVar1)) {
          if (((char)bVar1 < 'A') || ('Z' < (char)bVar1)) goto LAB_83127340;
          uVar6 = (int)(char)bVar1 - 0x37;
        }
        else {
          uVar6 = (int)(char)bVar1 - 0x30;
        }
        if (((9 < uVar6) && (uVar6 < 0x12)) && (iVar3 = func_0x83127000(param_4), iVar3 != 0)) {
          return 4;
        }
LAB_83127340:
        func_0x83126190(uVar5);
        return 0xfffffffffffffffe;
      }
      if (param_5 == 6) {
        if (*(char *)param_3 == 'S') {
          return 10;
        }
        if (param_6 == 3) {
          return 0xb;
        }
        if ((*(int *)((int)uVar2 + 0x3f90) == -1) && (*(char *)(param_2 + 3) == '1')) {
          return 0xc;
        }
      }
    }
    iVar3 = func_0x827a0308(param_7,0xffffffff820fa01c,6);
    if (iVar3 != 0) {
      uVar6 = 0;
      piVar7 = &DAT_821ab854;
      do {
        if (*piVar7 == param_5) {
          return (ulonglong)*(uint *)(&UNK_821ab858 + uVar6 * 8);
        }
        uVar6 = uVar6 + 1;
        piVar7 = piVar7 + 2;
      } while (uVar6 < 7);
    }
  }
  return 0xffffffffffffffff;
}

