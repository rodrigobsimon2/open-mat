// rea decompile_all
// name: FUN_82249c28
// address: 0x82249c28
// body: available
// range: 0x82249c28-0x82249d8f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b22f5b7901afb08f9fd5763ad0ebb14d5a7aeb2015094d4ab79f684aab17c108
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_blend_probe/seeds.tsv (sha256 65a5e2bafb7b731416bf1a1b77e82f05ae1ed14f36b9bfa30a9696cda2f113c2: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82249c28(int param_1,ulonglong param_2,int param_3,undefined1 *param_4)

{
  int iVar1;
  int iVar2;
  undefined1 *puVar3;
  
  if ((param_1 != 0) && (*(int *)(param_1 + 0x2c) != 0)) {
    iVar1 = *(int *)(param_1 + 0x2c);
    if (*(int *)(param_1 + 0x24) == 0) {
      iVar2 = (int)((param_2 + (param_2 & 0x7fffffff) * 2 & 0xffffffff) << 2) + iVar1;
      if ((-1 < param_3) && (param_3 < (int)(uint)*(ushort *)(iVar2 + 2))) {
        iVar2 = (*(int *)(iVar2 + 8) + param_3) * 0xc;
        puVar3 = (undefined1 *)(iVar2 + iVar1);
        if (*(char *)(iVar2 + iVar1) != '\0') {
          FUN_82efe108(param_4 + 8,puVar3 + 4,4);
          param_4[0xc] = 0;
          *param_4 = *puVar3;
          param_4[1] = puVar3[1];
          *(undefined2 *)(param_4 + 2) = *(undefined2 *)(puVar3 + 2);
          *(undefined4 *)(param_4 + 4) = *(undefined4 *)(puVar3 + 8);
        }
        return 1;
      }
    }
    else {
      iVar2 = (int)((param_2 + (param_2 & 0x3fffffff) * 4 & 0xffffffff) << 3) + iVar1;
      if ((-1 < param_3) && (param_3 < (int)(uint)*(ushort *)(iVar2 + 2))) {
        iVar2 = (*(int *)(iVar2 + 0x24) + param_3) * 0x28;
        puVar3 = (undefined1 *)(iVar2 + iVar1);
        if (*(char *)(iVar2 + iVar1) != '\0') {
          FUN_82efe108(param_4 + 8,puVar3 + 4,0x1f);
          param_4[0x27] = 0;
          *param_4 = *puVar3;
          param_4[1] = puVar3[1];
          *(undefined2 *)(param_4 + 2) = *(undefined2 *)(puVar3 + 2);
          *(undefined4 *)(param_4 + 4) = *(undefined4 *)(puVar3 + 0x24);
        }
        return 1;
      }
    }
  }
  return 0;
}

