// rea decompile_all
// name: FUN_82cba080
// address: 0x82cba080
// body: available
// range: 0x82cba080-0x82cba2fb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 00bb922991a46df12e053ae814979544f5ed50f900464ffbf5ea8cb73ae2fac0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/referee_ai_probe/seeds.tsv (sha256 eb44254a51fc271237755b45df1f0193c075f5d49185b505d4f915989c24c93f: 89 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 88 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cba080(void)

{
  float fVar1;
  int iVar2;
  float fVar3;
  float *pfVar4;
  undefined4 *puVar5;
  bool bVar6;
  undefined4 uVar7;
  int in_r0;
  int iVar8;
  int iVar9;
  uint uVar10;
  int *piVar11;
  uint uVar12;
  double dVar13;
  undefined1 in_vs32 [16];
  undefined1 in_vs35 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs41 [16];
  undefined1 in_vs55 [16];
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
  undefined1 local_a0 [8];
  undefined8 local_98;
  undefined1 auStack_90 [4];
  undefined4 local_8c;
  undefined1 local_80 [8];
  undefined8 local_78;
  undefined8 local_70;
  undefined8 local_68;
  
  iVar8 = FUN_82efc8ec();
  iVar9 = *(int *)(iVar8 + 0x74d8);
  *(undefined4 *)(iVar8 + 0x7570) = 0;
  uVar12 = 0;
  if ((iVar9 == 1) || (uVar10 = *(uint *)(iVar8 + 0x74d4), 3 < uVar10)) goto LAB_82cba280;
  if (uVar10 == 1) {
    uVar12 = 0;
    goto LAB_82cba280;
  }
  if (uVar10 == 2) {
    uVar12 = -(uint)(iVar9 == 5) & 2;
    goto LAB_82cba280;
  }
  if (uVar10 != 0) {
    uVar12 = (uint)(iVar9 == 4);
    goto LAB_82cba280;
  }
  local_98 = *(undefined8 *)(iVar8 + 0x58);
  fVar1 = *(float *)(iVar8 + 0x7654);
  bVar6 = false;
  uVar10 = 0;
  uVar7 = local_98._4_4_;
  piVar11 = (int *)(iVar8 + 0x7518);
  altv207_13(in_vs32,in_vs41);
  do {
    local_78 = *(undefined8 *)(*piVar11 + 0x58);
    altv207_13(in_vs32,in_vs38);
    pfVar4 = (float *)((uint)(local_a0 + in_r0) & 0xfffffff0);
    *pfVar4 = in_register_000103e0 - in_register_000103f0;
    pfVar4[1] = in_register_000103e4 - in_register_000103f4;
    pfVar4[2] = in_register_000103e8 - in_register_000103f8;
    pfVar4[3] = in_vr62 - in_vr63;
    local_98 = CONCAT44(local_98._0_4_,uVar7);
    altv207_13(in_vs32,in_vs35);
    puVar5 = (undefined4 *)((uint)(auStack_90 + in_r0) & 0xfffffff0);
    *puVar5 = in_register_000103c0;
    puVar5[1] = in_register_000103c4;
    puVar5[2] = in_register_000103c8;
    puVar5[3] = in_vr60;
    local_8c = 0;
    altv207_13(in_vs32,in_vs55);
    fVar3 = in_register_000103f0 * in_register_000103f0 +
            in_register_000103f4 * in_register_000103f4 +
            in_register_000103f8 * in_register_000103f8;
    pfVar4 = (float *)((int)&local_70 + in_r0 & 0xfffffff0);
    *pfVar4 = fVar3;
    pfVar4[1] = fVar3;
    pfVar4[2] = fVar3;
    pfVar4[3] = fVar3;
    if (local_70._0_4_ <= fVar1 * fVar1) {
      bVar6 = true;
      break;
    }
    uVar10 = uVar10 + 1;
    piVar11 = piVar11 + 1;
  } while (uVar10 < 2);
  if (iVar9 == 4) {
    uVar12 = 2;
    if (*(float *)(iVar8 + 0x77a0) < *(float *)(iVar8 + 0x766c)) {
      uVar12 = 0;
    }
LAB_82cba234:
    if (bVar6) {
LAB_82cba23c:
      uVar12 = 2;
    }
  }
  else {
    if (iVar9 == 5) goto LAB_82cba23c;
    if (iVar9 == 3) {
      uVar12 = 0;
      iVar9 = *(int *)(*(int *)(iVar8 + 0x7728) + 0x10);
      if ((((iVar9 != 0) && (iVar2 = *(int *)(iVar9 + 0x10), -1 < iVar2)) &&
          (iVar2 < *(int *)(iVar9 + 0xc))) &&
         (iVar9 = iVar2 * 0x40 + *(int *)(iVar9 + 8), iVar9 != 0)) {
        local_70 = *(undefined8 *)(iVar9 + 0x10);
        local_68 = *(undefined8 *)(iVar9 + 0x18);
        dVar13 = (double)func_0x8279e090(&local_70,iVar8 + 0x50,local_a0,local_80,local_68,
                                         iVar9 + 0x10);
        if ((double)*(float *)(iVar8 + 0x779c) < dVar13) {
          uVar12 = 2;
        }
      }
      goto LAB_82cba234;
    }
  }
  if (*(int *)(iVar8 + 0x7690) != 0) {
    uVar12 = 2;
    *(undefined4 *)(iVar8 + 0x7570) = 1;
  }
LAB_82cba280:
  if (*(int *)(iVar8 + 0x76e0) != 0) {
    uVar12 = 2;
  }
  *(uint *)(iVar8 + 0x7560) = uVar12;
  *(uint *)(iVar8 + 0x7570) = (uint)(uVar12 != 0);
  if (-1 < *(int *)(iVar8 + 0x670)) {
    iVar9 = func_0x8279f778();
    if ((*(uint *)(iVar9 + 4) & 0x800) == 0) {
      if ((*(uint *)(iVar9 + 4) & 0x2000) == 0) {
        *(undefined4 *)(iVar8 + 0x7560) = 0;
        *(undefined4 *)(iVar8 + 0x7570) = 0;
      }
      else {
        *(undefined4 *)(iVar8 + 0x7560) = 2;
        *(undefined4 *)(iVar8 + 0x7570) = 1;
      }
    }
    else {
      *(undefined4 *)(iVar8 + 0x7560) = 1;
      *(undefined4 *)(iVar8 + 0x7570) = 1;
    }
  }
  return;
}

