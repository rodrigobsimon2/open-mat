// rea decompile_all
// name: FUN_82d63148
// address: 0x82d63148
// body: available
// range: 0x82d63148-0x82d631ff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ee2722f7270572a97a7a9d3ea8d2a63d2fa3a03296b9497cec0faf7c9b4049be
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ik_point2_probe/seeds.tsv (sha256 5acc66f1e74851eb84a8a23c824384cf9ffc65a01c4ce784cd97e8ca9e753cf5: 2 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 1 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d63148(undefined8 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  longlong lVar7;
  longlong lVar8;
  
  iVar4 = FUN_82efc90c();
  iVar5 = 0;
  iVar1 = *(int *)(param_2 + 4);
  iVar2 = *(int *)(param_2 + 8);
  if (0 < *(int *)(iVar4 + 0x10)) {
    iVar6 = 0;
    lVar7 = 0;
    do {
      iVar3 = *(int *)(iVar4 + 0xc);
      lVar8 = 0;
      do {
        if (*(int *)((int)((lVar7 + 10 + lVar8 & 0xffffffffU) << 2) + iVar3) == iVar1) {
          if (*(int *)((int)(((lVar8 - 1U & 1) + lVar7 + 10 & 0xffffffff) << 2) + iVar3) == iVar2) {
            *(byte *)(iVar6 + iVar3 + 0x30) = *(byte *)(iVar6 + iVar3 + 0x30) & 0x1f | 0x60;
          }
          break;
        }
        lVar8 = lVar8 + 1;
      } while ((int)lVar8 < 2);
      iVar5 = iVar5 + 1;
      lVar7 = lVar7 + 0x10;
      iVar6 = iVar6 + 0x40;
    } while (iVar5 < *(int *)(iVar4 + 0x10));
  }
  func_0x830d6a58();
  return;
}

