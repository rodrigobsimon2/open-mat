// rea decompile_all
// name: FUN_82cbcc28
// address: 0x82cbcc28
// body: available
// range: 0x82cbcc28-0x82cbcdef inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82cbcc28(void)

{
  int iVar1;
  int iVar2;
  float *pfVar3;
  int in_r0;
  int iVar5;
  undefined8 uVar4;
  int iVar6;
  undefined4 uVar7;
  undefined8 uVar8;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs37 [16];
  undefined1 in_vs39 [16];
  undefined1 in_vs40 [16];
  undefined1 in_vs58 [16];
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  float in_register_000103d0;
  float in_register_000103d4;
  float in_register_000103d8;
  float in_vr61;
  float in_register_000103e0;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  undefined1 local_60 [96];
  
  iVar5 = FUN_82efc8f8();
  iVar1 = *(int *)(iVar5 + 0x74d8);
  if (iVar1 == 0) {
    return 0;
  }
  *(undefined4 *)(iVar5 + 0x7684) = 1;
  *(undefined4 *)(iVar5 + 0x7688) = 0;
  FUN_82cbc5e8();
  iVar2 = *(int *)(*(int *)(iVar5 + 0x7728) + 0x10);
  if (*(int *)(iVar2 + 0x38) == 0) {
    iVar6 = FUN_82cba300(iVar5);
    iVar1 = *(int *)(iVar5 + 0x74d8);
    if (iVar6 == 0) {
      if (iVar1 == 3) {
        return 0;
      }
      if (*(int *)(iVar2 + 0x1c) == 1) {
        *(undefined4 *)(iVar5 + 0x74d8) = 3;
        *(undefined4 *)(iVar5 + 0x68dc) = 0x3f800000;
        *(undefined4 *)(iVar5 + 30000) = 1;
        goto LAB_82cbcdd0;
      }
      if (iVar1 == 1) {
        return 0;
      }
      *(undefined4 *)(iVar5 + 0x74d8) = 1;
    }
    else {
      if (iVar1 == 6) {
        return 0;
      }
      *(undefined4 *)(iVar5 + 0x74d8) = 6;
    }
    *(undefined4 *)(iVar5 + 0x68dc) = 0x3f800000;
LAB_82cbcdd0:
    *(undefined4 *)(iVar5 + 0x7568) = 0;
    *(undefined4 *)(iVar5 + 0x756c) = 0;
    *(undefined4 *)(iVar5 + 0x7684) = 1;
    *(undefined4 *)(iVar5 + 0x7570) = 0;
    *(undefined4 *)(iVar5 + 0x7564) = 0;
    return 0;
  }
  if (*(int *)(iVar2 + 0x3c) == 0) {
    if (*(int *)(iVar5 + 0x74d8) == 4) goto LAB_82cbcd40;
    uVar7 = 4;
  }
  else {
    iVar2 = *(int *)(iVar5 + 0x74d8);
    uVar4 = *(undefined8 *)(*(int *)(iVar5 + 0x7518) + 0x50);
    uVar8 = *(undefined8 *)(*(int *)(iVar5 + 0x7518) + 0x58);
    altv300_21(in_vs32,in_vs39);
    altv207_13(in_vs40,in_vs36);
    altv207_13(in_vs32,in_vs37);
    pfVar3 = (float *)((uint)(local_60 + in_r0) & 0xfffffff0);
    *pfVar3 = in_register_000103d0 + in_register_000103f0;
    pfVar3[1] = in_register_000103d4 + in_register_000103f4;
    pfVar3[2] = in_register_000103d8 + in_register_000103f8;
    pfVar3[3] = in_vr61 + in_vr63;
    altv207_13(in_vs32,in_vs58);
    pfVar3 = (float *)((uint)(local_60 + in_r0) & 0xfffffff0);
    *pfVar3 = in_register_000103a0 * in_register_000103e0;
    pfVar3[1] = in_register_000103a4 * in_register_000103e0;
    pfVar3[2] = in_register_000103a8 * in_register_000103e0;
    pfVar3[3] = in_vr58 * in_register_000103e0;
    *(undefined8 *)(iVar5 + 0x7630) = uVar4;
    *(undefined8 *)(iVar5 + 0x7638) = uVar8;
    if (iVar2 == 5) goto LAB_82cbcd40;
    uVar7 = 5;
  }
  *(undefined4 *)(iVar5 + 0x74d8) = uVar7;
  *(undefined4 *)(iVar5 + 0x68dc) = 0x3f800000;
  *(undefined4 *)(iVar5 + 0x7570) = 0;
  *(undefined4 *)(iVar5 + 0x7684) = 1;
  *(undefined4 *)(iVar5 + 0x756c) = 0;
  *(undefined4 *)(iVar5 + 0x7568) = 0;
  *(undefined4 *)(iVar5 + 0x7564) = 0;
LAB_82cbcd40:
  *(uint *)(iVar5 + 30000) = (uint)(*(int *)(iVar5 + 0x74d8) != iVar1);
  return 0;
}

