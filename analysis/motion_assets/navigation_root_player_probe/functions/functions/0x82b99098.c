// rea decompile_all
// name: FUN_82b99098
// address: 0x82b99098
// body: available
// range: 0x82b99098-0x82b990df inclusive
// range: 0x82b99134-0x82b9917f inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: d432542687c9a4e352db95efd92f608551191b01ba67b1e37db9de9b5d335462
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_root_player_probe/seeds.tsv (sha256 f741489211662300ff031e53017eaf98847df97bd6658155bc62d01adda65390: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b99098(undefined8 param_1,undefined4 param_2,int param_3,int param_4,undefined8 param_5,
                 undefined4 param_6)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_82efc90c();
  if (param_4 != 0) {
    switch(param_3 + -0x16) {
    case 0:
    case 3:
    case 5:
    case 7:
    case 8:
      iVar2 = (int)*(char *)(param_4 + 0x24);
      break;
    case 1:
    case 4:
    case 9:
      iVar2 = (int)(*(uint *)(param_4 + 0x24) << 8 | *(uint *)(param_4 + 0x24) >> 0x18) >> 0x18;
      break;
    case 2:
      iVar2 = (int)(*(uint *)(param_4 + 0x24) << 0x10 | *(uint *)(param_4 + 0x24) >> 0x10) >> 0x18;
      break;
    default:
      iVar2 = 0;
    }
    if (param_3 != 0x20) {
      *(int *)(iVar1 + 0x4160) = param_3;
      *(undefined4 *)(iVar1 + 0x415c) = param_2;
      *(int *)(iVar1 + 0x4158) = iVar2;
      *(undefined4 *)(iVar1 + 0x4154) = 1;
      *(undefined4 *)(iVar1 + 0x41d0) = 0;
      *(undefined4 *)(iVar1 + 0x41cc) = 0;
      *(undefined4 *)(iVar1 + 0x41bc) = 0;
      FUN_82efcac0(iVar1 + 0x4164,param_5,0x50);
      *(undefined4 *)(iVar1 + 0x41b4) = param_6;
      *(undefined4 *)(iVar1 + 0x41b8) = 0;
    }
  }
  return;
}

