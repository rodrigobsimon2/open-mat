// rea decompile_all
// name: FUN_822499e8
// address: 0x822499e8
// body: available
// range: 0x822499e8-0x82249b3f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: b22f5b7901afb08f9fd5763ad0ebb14d5a7aeb2015094d4ab79f684aab17c108
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_blend_probe/seeds.tsv (sha256 65a5e2bafb7b731416bf1a1b77e82f05ae1ed14f36b9bfa30a9696cda2f113c2: 10 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 9 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


longlong FUN_822499e8(int param_1,ulonglong param_2,char *param_3)

{
  char cVar1;
  char cVar2;
  int iVar3;
  longlong lVar4;
  uint uVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  
  if (*(int *)(param_1 + 0x2c) == 0) {
    return 0;
  }
  if (*(int *)(param_1 + 0x24) == 0) {
    lVar4 = 0;
    iVar3 = (int)((param_2 + (param_2 & 0x7fffffff) * 2 & 0xffffffff) << 2) +
            *(int *)(param_1 + 0x2c);
    uVar5 = (uint)*(ushort *)(iVar3 + 2);
    pcVar6 = (char *)(*(int *)(iVar3 + 8) * 0xc + *(int *)(param_1 + 0x2c));
    if (uVar5 != 0) {
      do {
        if (*pcVar6 != '\0') {
          pcVar8 = pcVar6 + 4;
          pcVar7 = param_3;
          do {
            cVar1 = *pcVar8;
            cVar2 = *pcVar7;
            if (cVar1 == '\0') break;
            pcVar8 = pcVar8 + 1;
            pcVar7 = pcVar7 + 1;
          } while (cVar1 == cVar2);
          if ((cVar1 == cVar2) && (*(int *)(pcVar6 + 8) != -1)) {
            return lVar4;
          }
        }
        lVar4 = lVar4 + 1;
        pcVar6 = pcVar6 + 0xc;
        if ((int)uVar5 <= (int)lVar4) {
          return -1;
        }
      } while( true );
    }
  }
  else {
    lVar4 = 0;
    iVar3 = (int)((param_2 + (param_2 & 0x3fffffff) * 4 & 0xffffffff) << 3) +
            *(int *)(param_1 + 0x2c);
    uVar5 = (uint)*(ushort *)(iVar3 + 2);
    pcVar6 = (char *)(*(int *)(iVar3 + 0x24) * 0x28 + *(int *)(param_1 + 0x2c));
    if (uVar5 != 0) {
      do {
        if (*pcVar6 != '\0') {
          pcVar8 = pcVar6 + 4;
          pcVar7 = param_3;
          do {
            cVar1 = *pcVar8;
            cVar2 = *pcVar7;
            if (cVar1 == '\0') break;
            pcVar8 = pcVar8 + 1;
            pcVar7 = pcVar7 + 1;
          } while (cVar1 == cVar2);
          if ((cVar1 == cVar2) && (*(int *)(pcVar6 + 0x24) != -1)) {
            return lVar4;
          }
        }
        lVar4 = lVar4 + 1;
        pcVar6 = pcVar6 + 0x28;
      } while ((int)lVar4 < (int)uVar5);
    }
  }
  return -1;
}

