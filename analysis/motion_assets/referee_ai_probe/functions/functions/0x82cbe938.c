// rea decompile_all
// name: FUN_82cbe938
// address: 0x82cbe938
// body: available
// range: 0x82cbe938-0x82cbea97 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cbe938(void)

{
  undefined4 uVar1;
  int iVar3;
  longlong lVar2;
  undefined2 uVar6;
  int iVar4;
  undefined4 uVar5;
  undefined8 uVar7;
  undefined4 local_30 [12];
  
  iVar3 = FUN_82efc90c();
  func_0x82cb6650();
  FUN_82cb7c78();
  FUN_82cb7f58(iVar3);
  FUN_82cb9d78(iVar3);
  func_0x82cb66e8();
  FUN_82cb6b70();
  lVar2 = func_0x82b9a478(*(undefined4 *)(iVar3 + 0x7518),0);
  uVar1 = DAT_83576fe8;
  uVar5 = *(undefined4 *)((0x1d47 - (uint)(lVar2 == 0)) * 4 + iVar3);
  uVar6 = func_0x82c5d3e8(uVar5);
  func_0x82edb008(uVar1,local_30,uVar6,uVar5,0);
  func_0x82cb6368(iVar3 + 0x74ec,local_30[0]);
  if (*(int *)(DAT_83574a08 + 0x3a48) == 5) {
    *(undefined4 *)(iVar3 + 0x74e0) = 6;
  }
  if (*(int *)(iVar3 + 0x74e0) == 1) {
    if (*(int *)(iVar3 + 0x74d4) != 2) {
      iVar4 = func_0x82b7b3a8(DAT_83574a08,*(undefined4 *)(iVar3 + 0x2efc));
      if ((*(int *)(iVar4 + 0x250) == 1) || (uVar7 = 0, *(int *)(iVar4 + 0x250) == 2)) {
        uVar7 = 1;
      }
      uVar7 = func_0x82cbcbd8(iVar3,uVar7);
      uVar5 = FUN_82cbe080(uVar7,0);
      *(undefined4 *)(iVar3 + 0x768c) = uVar5;
      uVar5 = func_0x82cb6940(iVar3);
      *(undefined4 *)(iVar3 + 0x7544) = uVar5;
      FUN_82cbca00(iVar3);
    }
  }
  else if ((*(int *)(iVar3 + 0x74d4) != 3) &&
          (*(undefined4 *)(iVar3 + 0x74d4) = 3, *(int *)(iVar3 + 0x74d8) != 0)) {
    *(undefined4 *)(iVar3 + 0x74d8) = 0;
    *(undefined4 *)(iVar3 + 0x7564) = 0;
    *(undefined4 *)(iVar3 + 0x7568) = 0;
    *(undefined4 *)(iVar3 + 0x68dc) = 0x3f800000;
    *(undefined4 *)(iVar3 + 0x756c) = 0;
    *(undefined4 *)(iVar3 + 0x7684) = 1;
    *(undefined4 *)(iVar3 + 0x7570) = 0;
  }
  return;
}

