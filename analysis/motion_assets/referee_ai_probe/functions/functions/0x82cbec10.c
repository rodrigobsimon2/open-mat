// rea decompile_all
// name: FUN_82cbec10
// address: 0x82cbec10
// body: available
// range: 0x82cbec10-0x82cbeddf inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

undefined8 FUN_82cbec10(void)

{
  float fVar1;
  int iVar2;
  float fVar3;
  float *pfVar4;
  undefined4 *puVar5;
  int in_r0;
  int iVar6;
  int iVar7;
  uint uVar8;
  int *piVar9;
  double dVar10;
  undefined1 in_vs32 [16];
  undefined1 in_vs36 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs61 [16];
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
  ulonglong local_70;
  undefined8 local_68;
  undefined1 auStack_60 [4];
  undefined4 local_5c;
  undefined8 local_50;
  undefined8 local_48;
  float local_40 [16];
  
  iVar6 = FUN_82efc904();
  iVar2 = *(int *)(*(int *)(iVar6 + 0x7728) + 0x10);
  iVar7 = *(int *)(iVar2 + 0x10);
  if ((((iVar7 < 0) || (*(int *)(iVar2 + 0xc) <= iVar7)) ||
      (iVar7 = iVar7 * 0x40 + *(int *)(iVar2 + 8), iVar7 == 0)) || (*(int *)(iVar2 + 0x1c) == 0)) {
    *(undefined4 *)(iVar6 + 0x7524) = *(undefined4 *)(iVar6 + 0x7520);
    *(undefined4 *)(iVar6 + 0x7520) = 0xc2c80000;
    if (*(int *)(iVar6 + 0x74d8) != 1) {
      *(undefined4 *)(iVar6 + 0x74d8) = 1;
      *(undefined4 *)(iVar6 + 0x68dc) = 0x3f800000;
      *(undefined4 *)(iVar6 + 0x7564) = 0;
      *(undefined4 *)(iVar6 + 0x7568) = 0;
      *(undefined4 *)(iVar6 + 0x756c) = 0;
      *(undefined4 *)(iVar6 + 0x7684) = 1;
      *(undefined4 *)(iVar6 + 0x7570) = 0;
    }
  }
  else if (*(int *)(iVar2 + 0x1c) == 1) {
    fVar1 = *(float *)(iVar6 + 0x7654);
    uVar8 = 0;
    piVar9 = (int *)(iVar6 + 0x7518);
    altv207_13(in_vs32,in_vs41);
    do {
      local_50 = *(undefined8 *)(*piVar9 + 0x50);
      local_48 = *(undefined8 *)(*piVar9 + 0x58);
      altv207_13(in_vs32,in_vs38);
      pfVar4 = (float *)((int)&local_70 + in_r0 & 0xfffffff0);
      *pfVar4 = in_register_000103e0 - in_register_000103f0;
      pfVar4[1] = in_register_000103e4 - in_register_000103f4;
      pfVar4[2] = in_register_000103e8 - in_register_000103f8;
      pfVar4[3] = in_vr62 - in_vr63;
      altv207_13(in_vs32,in_vs36);
      puVar5 = (undefined4 *)((uint)(auStack_60 + in_r0) & 0xfffffff0);
      *puVar5 = in_register_000103c0;
      puVar5[1] = in_register_000103c4;
      puVar5[2] = in_register_000103c8;
      puVar5[3] = in_vr60;
      local_5c = 0;
      altv207_13(in_vs32,in_vs61);
      fVar3 = in_register_000103f0 * in_register_000103f0 +
              in_register_000103f4 * in_register_000103f4 +
              in_register_000103f8 * in_register_000103f8;
      pfVar4 = (float *)((int)local_40 + in_r0 & 0xfffffff0);
      *pfVar4 = fVar3;
      pfVar4[1] = fVar3;
      pfVar4[2] = fVar3;
      pfVar4[3] = fVar3;
      if (local_40[0] <= fVar1 * fVar1) {
        *(undefined4 *)(iVar6 + 30000) = 1;
        break;
      }
      uVar8 = uVar8 + 1;
      piVar9 = piVar9 + 1;
    } while (uVar8 < 2);
    local_68 = *(undefined8 *)(iVar7 + 0x18);
    local_70 = *(ulonglong *)(iVar7 + 0x10) & 0xffffffff00000000;
    FUN_82cbde20(iVar6,&local_70,1,&local_50,&local_50,iVar7 + 0x10);
    *(ulonglong *)(iVar6 + 0x7580) = local_70;
    *(undefined8 *)(iVar6 + 0x7588) = local_68;
    dVar10 = (double)FUN_82cb7a50(iVar6);
    *(undefined4 *)(iVar6 + 0x7524) = *(undefined4 *)(iVar6 + 0x7520);
    *(float *)(iVar6 + 0x7520) = (float)dVar10;
  }
  return 0;
}

