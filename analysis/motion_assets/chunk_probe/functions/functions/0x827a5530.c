// rea decompile_all
// name: FUN_827a5530
// address: 0x827a5530
// body: available
// range: 0x827a5530-0x827a56ef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7bb623cc2a825b2d05612cc9008058a2653ce900825780e17d109e4106715a94
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/chunk_probe/seeds.tsv (sha256 e2822244b32ac1f746e023128cf0eadbf962ef5db0f29cbc347cf45efab895e2: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int * FUN_827a5530(undefined8 param_1,ulonglong param_2,undefined4 param_3,int param_4)

{
  int *piVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar1;
  int *piVar5;
  ulonglong uVar6;
  longlong lVar7;
  undefined4 local_50;
  code *local_4c;
  int local_48;
  undefined4 local_44;
  char *local_40;
  
  piVar2 = (int *)FUN_82efc900();
  piVar2[0x17] = 0;
  piVar2[0x18] = 0;
  func_0x8224b0d0(piVar2 + 0x10);
  piVar2[0x20] = 0;
  piVar2[0x21] = 0;
  func_0x8224b0d0(piVar2 + 0x19);
  DAT_833deea8 = piVar2;
  *piVar2 = 0;
  piVar2[9] = 0;
  piVar2[7] = param_4;
  iVar3 = func_0x823c3018(0,1,0,0xffffffff820ec098);
  piVar2[0x56] = iVar3;
  iVar3 = func_0x823c3018(0,1,0,0xffffffff820ec080);
  local_48 = 0;
  piVar2[0x57] = iVar3;
  lVar7 = 6;
  local_44 = 0xffffffff;
  local_40 = "UtilThread";
  local_4c = FUN_827a5460;
  piVar5 = piVar2;
  do {
    piVar5 = piVar5 + 1;
    *piVar5 = 0;
    lVar7 = lVar7 + -1;
  } while (lVar7 != 0);
  iVar3 = 0;
  uVar6 = 1;
  local_50 = param_3;
  do {
    if ((uVar6 & param_2) != 0) {
      local_48 = iVar3;
      iVar4 = func_0x8279d3b0();
      if (iVar4 == 0) {
        uVar1 = func_0x8279dd90(3,1);
      }
      else {
        uVar1 = func_0x8279cf88(0x28);
      }
      if ((uVar1 & 0xffffffff) == 0) {
        iVar4 = 0;
      }
      else {
        iVar4 = FUN_827a5318(uVar1,piVar2,*piVar2,&local_50);
      }
      piVar2[*piVar2 + 1] = iVar4;
      *piVar2 = *piVar2 + 1;
    }
    iVar3 = iVar3 + 1;
    uVar6 = (uVar6 & 0x7fffffff) << 1 | uVar6 >> 0x1f;
  } while (iVar3 < 6);
  piVar2[0x22] = 0;
  piVar5 = piVar2 + 0x23;
  piVar2[0x23] = 0;
  lVar7 = 10;
  do {
    piVar5[1] = 0;
    piVar5[2] = 0;
    piVar5[3] = 0;
    iVar3 = func_0x8279df38(piVar2[7],0x80,0);
    piVar5[4] = iVar3;
    lVar7 = lVar7 + -1;
    piVar5 = piVar5 + 5;
    *piVar5 = -1;
  } while (lVar7 != 0);
  if (piVar2[0x56] != 0) {
    func_0x823c2f98();
  }
  if (piVar2[0x57] != 0) {
    func_0x823c2f98();
  }
  return piVar2;
}

