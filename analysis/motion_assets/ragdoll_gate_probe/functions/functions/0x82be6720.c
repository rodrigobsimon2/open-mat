// rea decompile_all
// name: FUN_82be6720
// address: 0x82be6720
// body: available
// range: 0x82be6720-0x82be689b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c4af922da3af1591c6c0511d6991159fc9e6fc1df61d2a53acd5dd0d80dcfc6f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_gate_probe/seeds.tsv (sha256 71d41dcbc2914936ca9e75aecb9ae35c22a18a1c53e55bc335e077db265cf662: 33 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 32 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be6720(void)

{
  int iVar1;
  undefined4 *puVar2;
  int in_r0;
  int iVar3;
  longlong lVar4;
  int *piVar5;
  int iVar6;
  byte *pbVar7;
  longlong lVar8;
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs43 [16];
  undefined4 in_register_000103a0;
  undefined4 in_register_000103a4;
  undefined4 in_register_000103a8;
  undefined4 in_vr58;
  undefined4 in_register_000103b0;
  undefined4 in_register_000103b4;
  undefined4 in_register_000103b8;
  undefined4 in_vr59;
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  undefined4 in_register_000103d0;
  undefined4 in_register_000103d4;
  undefined4 in_register_000103d8;
  undefined4 in_vr61;
  undefined4 in_register_000103e0;
  undefined4 in_register_000103e4;
  undefined4 in_register_000103e8;
  undefined4 in_vr62;
  undefined4 in_register_000103f0;
  undefined4 in_register_000103f4;
  undefined4 in_register_000103f8;
  undefined4 in_vr63;
  
  iVar3 = FUN_82efc900();
  pbVar7 = (byte *)(iVar3 + 0xd414);
  if ((*pbVar7 & 0x80) != 0) {
    lVar4 = 2;
    piVar5 = (int *)(iVar3 + 0x118);
    iVar6 = iVar3 + 0xd5d0;
    lVar8 = 9;
    do {
      if (((-1 < lVar4 + -2) && ((int)(lVar4 + -2) < 0x1b)) && (piVar5[-1] != -1)) {
        iVar1 = *(int *)(*(int *)(*(int *)(iVar3 + 0xc) + 0x20) + piVar5[-1] * 4);
        if ((-1 < iVar1) && (*(int *)(iVar1 * 4 + *(int *)(*(int *)(iVar3 + 0xc) + 8)) != 0)) {
          altv207_13(in_vs43,in_vs39);
          puVar2 = (undefined4 *)(iVar6 - 0x1b0U & 0xfffffff0);
          *puVar2 = in_register_000103f0;
          puVar2[1] = in_register_000103f4;
          puVar2[2] = in_register_000103f8;
          puVar2[3] = in_vr63;
          altv207_13(in_vs43,in_vs40);
          puVar2 = (undefined4 *)(in_r0 + iVar6 & 0xfffffff0);
          *puVar2 = in_register_000103e0;
          puVar2[1] = in_register_000103e4;
          puVar2[2] = in_register_000103e8;
          puVar2[3] = in_vr62;
        }
      }
      if (((-1 < lVar4 + -1) && ((int)(lVar4 + -1) < 0x1b)) && (*piVar5 != -1)) {
        iVar1 = *(int *)(*(int *)(*(int *)(iVar3 + 0xc) + 0x20) + *piVar5 * 4);
        if ((-1 < iVar1) && (*(int *)(iVar1 * 4 + *(int *)(*(int *)(iVar3 + 0xc) + 8)) != 0)) {
          altv207_13(in_vs43,in_vs39);
          puVar2 = (undefined4 *)(iVar6 - 0x1a0U & 0xfffffff0);
          *puVar2 = in_register_000103d0;
          puVar2[1] = in_register_000103d4;
          puVar2[2] = in_register_000103d8;
          puVar2[3] = in_vr61;
          altv207_13(in_vs43,in_vs40);
          puVar2 = (undefined4 *)(iVar6 + 0x10U & 0xfffffff0);
          *puVar2 = in_register_000103c0;
          puVar2[1] = in_register_000103c4;
          puVar2[2] = in_register_000103c8;
          puVar2[3] = in_vr60;
        }
      }
      if (((-1 < (int)lVar4) && ((int)lVar4 < 0x1b)) && (piVar5[1] != -1)) {
        iVar1 = *(int *)(*(int *)(*(int *)(iVar3 + 0xc) + 0x20) + piVar5[1] * 4);
        if ((-1 < iVar1) && (*(int *)(iVar1 * 4 + *(int *)(*(int *)(iVar3 + 0xc) + 8)) != 0)) {
          altv207_13(in_vs43,in_vs39);
          puVar2 = (undefined4 *)(iVar6 - 400U & 0xfffffff0);
          *puVar2 = in_register_000103b0;
          puVar2[1] = in_register_000103b4;
          puVar2[2] = in_register_000103b8;
          puVar2[3] = in_vr59;
          altv207_13(in_vs43,in_vs40);
          puVar2 = (undefined4 *)(iVar6 + 0x20U & 0xfffffff0);
          *puVar2 = in_register_000103a0;
          puVar2[1] = in_register_000103a4;
          puVar2[2] = in_register_000103a8;
          puVar2[3] = in_vr58;
        }
      }
      piVar5 = piVar5 + 3;
      iVar6 = iVar6 + 0x30;
      lVar4 = lVar4 + 3;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
    *pbVar7 = *pbVar7 & 0x7f;
  }
  return;
}

