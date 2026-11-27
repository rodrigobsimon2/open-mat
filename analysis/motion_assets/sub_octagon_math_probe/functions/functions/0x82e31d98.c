// rea decompile_all
// name: FUN_82e31d98
// address: 0x82e31d98
// body: available
// range: 0x82e31d98-0x82e3200f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 7525d0bfcebf58f46aaa85865c852f9b14a4ad94f245d355c3ab6a18b73a672b
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_octagon_math_probe/seeds.tsv (sha256 3247db60c20dee5c1f49b8edb8d7b6a98416c8cbb33a8bb76367bea5fde590b1: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82e31d98(void)

{
  float fVar1;
  float fVar2;
  int iVar3;
  undefined8 uVar4;
  int *piVar6;
  int iVar7;
  int iVar8;
  undefined8 uVar5;
  float *pfVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  undefined1 auStack_100 [44];
  undefined4 local_d4;
  float local_d0;
  float local_cc [3];
  undefined8 local_c0;
  undefined4 local_b8;
  undefined4 uStack_b4;
  undefined8 local_b0;
  undefined8 local_a8;
  undefined8 local_a0;
  undefined8 local_98;
  undefined1 auStack_90 [144];
  
  piVar6 = (int *)FUN_82efc8ec();
  iVar7 = func_0x82c8be68(piVar6[1]);
  if (*(int *)(iVar7 + 0x130) != 0) {
    iVar7 = func_0x82ea1808(piVar6[1]);
    iVar8 = FUN_82cf3490();
    if (iVar8 == 0) {
      dVar10 = (double)func_0x82cf3518(iVar7);
      dVar10 = -dVar10;
    }
    else {
      dVar10 = (double)func_0x82cf3518(iVar7);
    }
    dVar13 = (double)*(float *)(iVar7 + 0x150);
    dVar11 = (double)func_0x82cf3568(iVar7);
    dVar12 = (double)(float)piVar6[0x32];
    dVar11 = (double)(DAT_833c80f0 * DAT_8333a044 * (float)(dVar13 / dVar11));
    if ((double)(float)(dVar10 - dVar12) <= dVar11) {
      if (-dVar11 <= (double)(float)(dVar10 - dVar12)) {
        if (dVar12 != dVar10) {
          piVar6[0x32] = (int)(float)dVar10;
        }
      }
      else {
        piVar6[0x32] = (int)(float)(dVar12 - dVar11);
      }
    }
    else {
      piVar6[0x32] = (int)(float)(dVar12 + dVar11);
    }
    fVar1 = (float)piVar6[0x32];
    if (fVar1 != (float)piVar6[0x34]) {
      piVar6[0x31] = 0x41200000;
    }
    fVar2 = (float)piVar6[0x31];
    piVar6[0x34] = (int)fVar1;
    dVar10 = 0.0;
    if (0.0 < fVar2) {
      piVar6[0x33] = (int)((fVar1 - (float)piVar6[0x33]) / fVar2 + (float)piVar6[0x33]);
      piVar6[0x31] = (int)-(DAT_833c80f0 * DAT_8333a044 - fVar2);
    }
    if ((float)piVar6[0x31] <= 0.0) {
      piVar6[0x33] = (int)fVar1;
      piVar6[0x31] = 0;
    }
    if ((float)piVar6[0x33] == fVar1) {
      *(undefined4 *)(iVar7 + 0x150) = DAT_833388d8;
    }
    iVar8 = piVar6[1];
    FUN_82efcac0(&local_c0,(ulonglong)*(uint *)(iVar8 + 0x6ee4) + 0x330,0x50);
    local_b8 = 1;
    if ((double)(float)piVar6[0x33] < dVar10) {
      local_b8 = 2;
    }
    dVar10 = ABS((double)(float)piVar6[0x33]);
    local_cc[0] = (float)dVar10;
    pfVar9 = &local_d0;
    local_d0 = 1.0;
    if (dVar10 <= 1.0) {
      pfVar9 = local_cc;
    }
    dVar10 = (double)*pfVar9;
    iVar3 = *piVar6;
    local_d4 = 0;
    FUN_82efcac0(auStack_100,auStack_90,0x20);
    uVar4 = CONCAT44(local_b8,uStack_b4);
    (**(code **)(iVar3 + 0x100))
              (dVar10,piVar6,iVar8,local_c0,uVar4,local_b0,local_a8,local_a0,local_98);
    iVar8 = *piVar6;
    uVar5 = func_0x82ec55c0(piVar6);
    FUN_82efcac0(auStack_100,auStack_90,0x20);
    local_d4 = 1;
    (**(code **)(iVar8 + 0x100))
              (dVar10,piVar6,uVar5,local_c0,uVar4,local_b0,local_a8,local_a0,local_98);
    *(int *)(iVar7 + 0x210) = piVar6[0x33];
  }
  return;
}

