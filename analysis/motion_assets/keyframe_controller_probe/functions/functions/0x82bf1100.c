// rea decompile_all
// name: FUN_82bf1100
// address: 0x82bf1100
// body: available
// range: 0x82bf1100-0x82bf12eb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 414f5bb2cff220bad540e39d9f638deebefcf12271b43b1f0bd0e322c999faf7
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/keyframe_controller_probe/seeds.tsv (sha256 efee268fa5ad8eba37fea0df6a03969a18dc3529ff56bc7a7461cba72c2610e2: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82bf1100(undefined8 param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4,
                 int param_5,longlong param_6)

{
  int iVar1;
  int iVar2;
  longlong lVar3;
  longlong lVar4;
  longlong lVar5;
  undefined4 *puVar6;
  longlong lVar7;
  longlong lVar8;
  longlong lVar9;
  double dVar10;
  
  lVar3 = FUN_82efc908();
  if ((((int)(uint)param_6 < 2) && (0.0 < DAT_8333a044)) &&
     (dVar10 = (double)(DAT_8333a044 / DAT_833c80d4), dVar10 != 0.0)) {
    iVar2 = (int)lVar3;
    iVar1 = *(int *)(*(int *)(iVar2 + 0xe8) + 0xbc);
    *(undefined4 *)(iVar2 + 0xdce0) = param_2;
    *(undefined4 *)(iVar2 + 0xdce4) = param_3;
    *(undefined4 *)(iVar2 + 0xdce8) = *param_4;
    *(undefined4 *)(iVar2 + 0xdcec) = param_4[1];
    *(undefined4 *)(iVar2 + 0xdcf0) = param_4[2];
    *(undefined4 *)(iVar2 + 0xdcf4) = param_4[3];
    FUN_82efcac0(param_6 * 0x508 + lVar3 + 0xdcf8,param_6 * 0x3094 + lVar3 + 0x5a14,0x508);
    *(float *)(iVar2 + 0xe774) = (float)dVar10;
    FUN_82efcac0(lVar3 + 0xe708,lVar3 + 0x180,0x6c);
    lVar8 = lVar3 + 0x110;
    lVar7 = lVar3 + 0xe798;
    lVar4 = 9;
    do {
      lVar5 = lVar7 + -0x24;
      lVar9 = 8;
      puVar6 = (undefined4 *)(*(int *)((int)lVar8 + 4) * 0x20 + *(int *)(iVar2 + 0x34) + -4);
      do {
        puVar6 = puVar6 + 1;
        lVar5 = lVar5 + 4;
        *(undefined4 *)lVar5 = *puVar6;
        lVar9 = lVar9 + -1;
      } while (lVar9 != 0);
      lVar5 = lVar7 + -4;
      lVar9 = 8;
      puVar6 = (undefined4 *)(*(int *)((int)lVar8 + 8) * 0x20 + *(int *)(iVar2 + 0x34) + -4);
      do {
        puVar6 = puVar6 + 1;
        lVar5 = lVar5 + 4;
        *(undefined4 *)lVar5 = *puVar6;
        lVar9 = lVar9 + -1;
      } while (lVar9 != 0);
      lVar8 = lVar8 + 0xc;
      lVar5 = lVar7 + 0x1c;
      lVar9 = 8;
      puVar6 = (undefined4 *)(*(int *)lVar8 * 0x20 + *(int *)(iVar2 + 0x34) + -4);
      do {
        puVar6 = puVar6 + 1;
        lVar5 = lVar5 + 4;
        *(undefined4 *)lVar5 = *puVar6;
        lVar9 = lVar9 + -1;
      } while (lVar9 != 0);
      lVar4 = lVar4 + -1;
      lVar7 = lVar7 + 0x60;
    } while (lVar4 != 0);
    func_0x827a4840(*(undefined4 *)((int)((param_6 + 0x3fU & 0xffffffff) << 2) + iVar2),
                    *(undefined4 *)(iVar2 + 0xf8),iVar1 << 5);
    *(uint *)(iVar2 + 0x110) = 1 << ((uint)param_6 & 0x3f) | *(uint *)(iVar2 + 0x110);
    if ((param_5 == 0) || (DAT_83532804 == 0)) {
      func_0x82bedf60(lVar3);
    }
    else {
      func_0x82ce5118(DAT_83532804,lVar3);
    }
  }
  return;
}

