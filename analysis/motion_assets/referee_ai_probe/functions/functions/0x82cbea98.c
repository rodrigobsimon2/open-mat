// rea decompile_all
// name: FUN_82cbea98
// address: 0x82cbea98
// body: available
// range: 0x82cbea98-0x82cbec0b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined8 FUN_82cbea98(void)

{
  float fVar1;
  float fVar2;
  float *pfVar3;
  undefined4 *puVar4;
  int in_r0;
  int iVar5;
  uint uVar6;
  int *piVar7;
  double dVar8;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs41 [16];
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  undefined4 in_register_00010370;
  undefined4 in_register_00010374;
  undefined4 in_register_00010378;
  undefined4 in_vr55;
  float in_register_00010390;
  float in_register_00010394;
  float in_register_00010398;
  float in_vr57;
  float in_register_000103a0;
  float in_register_000103a4;
  float in_register_000103a8;
  float in_vr58;
  undefined4 in_register_000103c0;
  undefined4 in_register_000103c4;
  undefined4 in_register_000103c8;
  undefined4 in_vr60;
  float in_register_000103e0;
  float in_register_000103e4;
  float in_register_000103e8;
  float in_vr62;
  float in_register_000103f0;
  float in_register_000103f4;
  float in_register_000103f8;
  float in_vr63;
  ulonglong local_80;
  undefined8 local_78;
  float local_70 [4];
  undefined8 local_60;
  undefined8 local_58;
  float local_50 [20];
  
  iVar5 = FUN_82efc900();
  fVar1 = *(float *)(iVar5 + 0x7654);
  *(undefined4 *)(iVar5 + 0x7564) = 1;
  uVar6 = 0;
  piVar7 = (int *)(iVar5 + 0x7518);
  auVar10 = altv207_13(in_vs32,in_vs41);
  do {
    local_60 = *(undefined8 *)(*piVar7 + 0x50);
    local_58 = *(undefined8 *)(*piVar7 + 0x58);
    altv207_13(in_vs32,in_vs38);
    pfVar3 = (float *)((int)&local_80 + in_r0 & 0xfffffff0);
    *pfVar3 = in_register_000103e0 - in_register_000103f0;
    pfVar3[1] = in_register_000103e4 - in_register_000103f4;
    pfVar3[2] = in_register_000103e8 - in_register_000103f8;
    pfVar3[3] = in_vr62 - in_vr63;
    auVar9 = altv207_13(in_vs32,in_vs36);
    puVar4 = (undefined4 *)((int)local_70 + in_r0 & 0xfffffff0);
    *puVar4 = in_register_000103c0;
    puVar4[1] = in_register_000103c4;
    puVar4[2] = in_register_000103c8;
    puVar4[3] = in_vr60;
    local_70[1] = 0.0;
    altv207_13(in_vs32,auVar9);
    fVar2 = in_register_000103f0 * in_register_000103f0 +
            in_register_000103f4 * in_register_000103f4 +
            in_register_000103f8 * in_register_000103f8;
    pfVar3 = (float *)((int)local_50 + in_r0 & 0xfffffff0);
    *pfVar3 = fVar2;
    pfVar3[1] = fVar2;
    pfVar3[2] = fVar2;
    pfVar3[3] = fVar2;
    if (local_50[0] <= fVar1 * fVar1) {
      *(undefined4 *)(iVar5 + 30000) = 1;
      break;
    }
    uVar6 = uVar6 + 1;
    piVar7 = piVar7 + 1;
  } while (uVar6 < 2);
  local_78 = *(undefined8 *)(iVar5 + 0x7638);
  local_80 = *(ulonglong *)(iVar5 + 0x7630) & 0xffffffff00000000;
  FUN_82cbde20(iVar5,&local_80,1,&local_60,&local_60,iVar5 + 0x7630);
  altv207_13(in_vs32,in_vs38);
  *(undefined8 *)(iVar5 + 0x7588) = local_78;
  *(ulonglong *)(iVar5 + 0x7580) = local_80;
  altv207_13(in_vs32,auVar10);
  pfVar3 = (float *)(in_r0 + (int)local_70 & 0xfffffff0);
  *pfVar3 = in_register_000103a0 - in_register_00010390;
  pfVar3[1] = in_register_000103a4 - in_register_00010394;
  pfVar3[2] = in_register_000103a8 - in_register_00010398;
  pfVar3[3] = in_vr58 - in_vr57;
  local_70[3] = (float)local_78._4_4_;
  altv207_13(in_vs32,in_vs36);
  puVar4 = (undefined4 *)(in_r0 + (int)local_70 & 0xfffffff0);
  *puVar4 = in_register_00010370;
  puVar4[1] = in_register_00010374;
  puVar4[2] = in_register_00010378;
  puVar4[3] = in_vr55;
  dVar8 = (double)FUN_82efda48((double)local_70[0],-(double)local_70[2],local_70,local_70,local_70,
                               &local_80);
  dVar8 = (double)func_0x827a47f8((double)(float)dVar8);
  *(undefined4 *)(iVar5 + 0x7524) = *(undefined4 *)(iVar5 + 0x7520);
  *(float *)(iVar5 + 0x7520) = (float)dVar8;
  return 0;
}

