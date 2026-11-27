// rea decompile_all
// name: FUN_82cc63f8
// address: 0x82cc63f8
// body: available
// range: 0x82cc63f8-0x82cc656f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6ec69310e6fa54f0c629d939c01c86740299604b78cb81859b63ddde4379abd2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82cc656c to 0x82efc958 FUN_82efc958 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stadium_camera_followup_probe/seeds.tsv (sha256 753140768fe53c22a967a85b49f947dcbe682fad66fa2a87d325e0698b9c44cb: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cc63f8(void)

{
  uint uVar1;
  uint uVar2;
  int iVar5;
  int iVar6;
  ulonglong uVar3;
  undefined4 uVar7;
  undefined8 uVar4;
  int iVar8;
  undefined1 auStack_70 [32];
  undefined1 auStack_50 [80];
  
  iVar5 = FUN_82efc908();
  func_0x8279d358(*(undefined4 *)(iVar5 + 8));
  iVar6 = func_0x8279d3b0();
  if (iVar6 == 0) {
    uVar3 = func_0x8279dd90(2,1);
  }
  else {
    uVar3 = func_0x8279cf88(0x1c);
  }
  if ((uVar3 & 0xffffffff) == 0) {
    uVar7 = 0;
  }
  else {
    uVar7 = func_0x827a8198(uVar3,*(undefined4 *)(*(int *)(iVar5 + 0x20) + 0x3c),0);
  }
  *(undefined4 *)(iVar5 + 0x24) = uVar7;
  func_0x8279c638();
  func_0x8279d358();
  uVar1 = *(uint *)(iVar5 + 0x430);
  uVar2 = (int)uVar1 / 100 + ((int)uVar1 >> 0x1f);
  FUN_82efe788(auStack_70,0xffffffff8200f49c,
               (ulonglong)uVar1 + ((longlong)(int)uVar2 + (ulonglong)(uVar2 >> 0x1f)) * -100 +
               (ulonglong)*(uint *)(iVar5 + 0x42c) * 100);
  iVar8 = 0;
  iVar6 = 0;
  do {
    FUN_82efe788(auStack_50,*(undefined4 *)((int)&PTR_s__s_ymx_83335e70 + iVar6),auStack_70);
    uVar4 = (**(code **)(**(int **)(iVar5 + 0x24) + 0xc))(*(int **)(iVar5 + 0x24),auStack_50);
    if (((int)uVar4 != -1) &&
       ((iVar8 != 0x2f ||
        (iVar6 = (**(code **)(**(int **)(iVar5 + 0x24) + 0x1c))(*(int **)(iVar5 + 0x24),uVar4),
        iVar6 == 0x124)))) {
      uVar7 = (**(code **)(**(int **)(iVar5 + 0x24) + 0x14))(*(int **)(iVar5 + 0x24),uVar4);
      *(undefined4 *)(iVar8 * 0x10 + iVar5 + 0x28) = uVar7;
      uVar7 = (**(code **)(**(int **)(iVar5 + 0x24) + 0x1c))(*(int **)(iVar5 + 0x24),uVar4);
      *(undefined4 *)((iVar8 + 3) * 0x10 + iVar5) = uVar7;
    }
    iVar8 = iVar8 + 1;
    iVar6 = iVar8 * 4;
  } while (iVar8 < 0x3b);
  FUN_82efc958(1);
  return;
}

