// rea decompile_all
// name: FUN_822bee30
// address: 0x822bee30
// body: available
// range: 0x822bee30-0x822bef3f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822bee30(undefined8 param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4,
                 int param_5)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined1 auStack_130 [304];
  
  iVar1 = FUN_82efc908();
  if (((((param_2 & 0xffffffff) != 0) && ((param_3 & 0xffffffff) != 0)) && (-1 < (int)param_4)) &&
     (((int)param_4 < *(int *)(iVar1 + 0xc) && (-1 < param_5)))) {
    uVar2 = func_0x822bb478((ulonglong)*(uint *)(iVar1 + 0x444) + (param_4 & 0x1fffffff) * 8);
    if ((param_5 < (int)(uVar2 & 0xffff)) && (iVar1 = (int)param_3, -1 < *(int *)(iVar1 + 0x814))) {
      func_0x827a0878(auStack_130,0x100,0xffffffff8200f48c);
      uVar3 = (**(code **)(*(int *)param_2 + 0xc))
                        (param_2,6,auStack_130,0xffffffffffffffff,0x7fffffff,
                         (ulonglong)*(uint *)(iVar1 + 0xc) - 1,1,0xffffffffffffffff);
      *(undefined4 *)(iVar1 + 0x758) = uVar3;
      uVar3 = (**(code **)(*(int *)param_2 + 0xc))
                        (param_2,7,0xffffffff8200f47c,0xffffffffffffffff,0x7fffffff,
                         (ulonglong)*(uint *)(iVar1 + 0xc) - 1,1,0xffffffffffffffff);
      *(undefined4 *)(iVar1 + 0x75c) = uVar3;
    }
  }
  return;
}

