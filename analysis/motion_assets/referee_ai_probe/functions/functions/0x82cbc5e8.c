// rea decompile_all
// name: FUN_82cbc5e8
// address: 0x82cbc5e8
// body: available
// range: 0x82cbc5e8-0x82cbc7af inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cbc5e8(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  bool bVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  undefined1 local_80 [8];
  undefined8 local_78;
  undefined1 local_70 [8];
  undefined8 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 local_50;
  undefined8 local_48;
  undefined1 local_40 [8];
  undefined8 local_38;
  
  iVar3 = FUN_82efc90c();
  func_0x82e7cef0(*(undefined4 *)(iVar3 + 0x7728),1);
  iVar1 = *(int *)(*(int *)(iVar3 + 0x7728) + 0x10);
  if (*(int *)(iVar3 + 0x74d8) == 4) {
    return;
  }
  if (*(int *)(iVar1 + 0x38) == 0) {
LAB_82cbc79c:
    *(undefined4 *)(iVar1 + 0x3c) = 0;
    return;
  }
  if (*(int *)(iVar1 + 0x3c) != 0) {
    iVar2 = *(int *)(iVar3 + 0x751c);
    local_38 = *(undefined8 *)(*(int *)(iVar3 + 0x7518) + 0x58);
    local_50 = *(undefined8 *)(iVar2 + 0x50);
    local_48 = *(undefined8 *)(iVar2 + 0x58);
    dVar6 = (double)func_0x8279e090(local_40,&local_50,iVar2 + 0x50);
    if ((double)*(float *)(iVar3 + 0x77a8) <= dVar6) {
      return;
    }
    goto LAB_82cbc79c;
  }
  uVar4 = 1;
  dVar7 = (double)FUN_82cbbe08(iVar3,0);
  dVar8 = (double)FUN_82cbbe08(iVar3,1);
  dVar6 = (double)*(float *)(iVar3 + 0x77a4);
  bVar5 = dVar6 <= dVar7;
  if (bVar5) {
    if (dVar6 <= dVar8) {
      local_78 = *(undefined8 *)(iVar3 + 0x58);
      local_68 = *(undefined8 *)(*(int *)(iVar3 + 0x7518) + 0x58);
      local_60 = *(undefined8 *)(*(int *)(iVar3 + 0x751c) + 0x50);
      local_58 = *(undefined8 *)(*(int *)(iVar3 + 0x751c) + 0x58);
      dVar6 = (double)func_0x8279e0f0(local_70,local_80);
      dVar7 = (double)func_0x8279e0f0(&local_60,local_80);
      if (dVar7 <= dVar6) {
        bVar5 = false;
      }
      else {
        bVar5 = true;
      }
    }
  }
  else if (dVar6 > dVar8) goto LAB_82cbc73c;
  iVar3 = *(int *)(*(int *)(iVar3 + 0x7728) + 0xc);
  func_0x82e7f450(iVar3,!bVar5);
  uVar4 = -(uint)(*(int *)(iVar3 + 0x28) == 0) & 1;
LAB_82cbc73c:
  *(uint *)(iVar1 + 0x3c) = uVar4;
  return;
}

