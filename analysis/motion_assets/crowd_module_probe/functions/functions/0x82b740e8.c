// rea decompile_all
// name: FUN_82b740e8
// address: 0x82b740e8
// body: available
// range: 0x82b740e8-0x82b74487 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b740e8(void)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined8 *puVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  uint uVar9;
  undefined8 uVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  longlong local_310;
  undefined1 auStack_308 [8];
  undefined1 auStack_300 [16];
  undefined1 auStack_2f0 [16];
  undefined1 auStack_2e0 [48];
  int local_2b0;
  int local_2ac;
  int local_2a8;
  int local_2a4;
  float local_230;
  float local_22c;
  undefined4 local_200;
  undefined4 local_1f8;
  undefined1 auStack_1c0 [48];
  int local_190;
  int local_18c;
  int local_188;
  int local_184;
  float local_110;
  float local_10c;
  undefined4 local_e0;
  undefined4 local_d8;
  
  FUN_82efc8f0();
  iVar4 = FUN_82efd1a8();
  if (*(uint *)(DAT_833c80b4 + 0x18) < 4) {
    uVar7 = 0;
  }
  else {
    uVar7 = *(undefined4 *)(*(int *)(DAT_833c80b4 + 0x1c) + 0xc);
  }
  piVar1 = *(int **)(iVar4 + 0x1654);
  dVar16 = (double)*(float *)(iVar4 + 0x1630);
  dVar15 = (double)*(float *)(iVar4 + 0x1638);
  dVar12 = (double)*(float *)(iVar4 + 0x1640);
  dVar11 = (double)*(float *)(iVar4 + 0x1648);
  dVar17 = 255.0;
  uVar10 = 0;
  dVar14 = (double)*(uint *)(DAT_833b98b8 + 0xa4);
  dVar13 = (double)*(uint *)(DAT_833b98b8 + 0xa8);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 8))(piVar1,uVar7,1,0);
    func_0x8275a728(auStack_2e0);
    uVar2 = *(undefined4 *)(iVar4 + 0x1650);
    func_0x827a0568(auStack_2f0,0xffffffff820f3b50);
    puVar5 = (undefined8 *)func_0x827591c0(&local_310,uVar2,auStack_2f0);
    func_0x82759f58(auStack_2e0,*puVar5);
    local_230 = (float)dVar14;
    local_22c = (float)dVar13;
    local_1f8 = 0xffffffff;
    local_200 = 5;
    func_0x82759e08((double)(float)((double)(float)((double)(float)(-1.0 / dVar16) * dVar12) *
                                   dVar14),
                    (double)(float)((double)(float)((double)(float)(-1.0 / dVar15) * dVar11) *
                                   dVar13),uVar10,auStack_2e0);
    local_2a4 = (int)((double)*(float *)(iVar4 + 0x13c) * dVar17);
    local_2b0 = (int)((double)(*(float *)(iVar4 + 0x5b0) * *(float *)(iVar4 + 0x130)) * dVar17);
    local_2a8 = (int)((double)(*(float *)(iVar4 + 0x5b8) * *(float *)(iVar4 + 0x138)) * dVar17);
    local_2ac = (int)((double)(*(float *)(iVar4 + 0x5b4) * *(float *)(iVar4 + 0x134)) * dVar17);
    func_0x8275a308(auStack_2e0,uVar7);
    func_0x8275a3f8(auStack_2e0);
    (**(code **)(**(int **)(iVar4 + 0x1654) + 0xc))(*(int **)(iVar4 + 0x1654),uVar7);
  }
  if ((*(int *)(iVar4 + 0x165c) != 0) && (DAT_8333a0d8 != 0)) {
    (**(code **)(**(int **)(iVar4 + 0x165c) + 8))(*(int **)(iVar4 + 0x165c),uVar7,1,0);
    uVar9 = 0;
    iVar3 = *(int *)(iVar4 + 0x608);
    if (0 < iVar3) {
      iVar8 = 0;
      dVar11 = 0.5;
      dVar12 = 100.0;
      do {
        func_0x8275a728(auStack_1c0);
        uVar2 = *(undefined4 *)(iVar4 + 0x1650);
        func_0x827a0568(auStack_300,0xffffffff82134ff0);
        puVar5 = (undefined8 *)func_0x827591c0(auStack_308,uVar2,auStack_300);
        func_0x82759f58(auStack_1c0,*puVar5);
        local_e0 = 7;
        local_d8 = 0xffffffff;
        if (uVar9 < *(uint *)(iVar4 + 0x608)) {
          iVar6 = iVar8 + iVar4;
          if ((float *)(iVar6 + 0x610) != (float *)0x0) {
            local_110 = (float)((double)(*(float *)(iVar6 + 0x630) * (float)(dVar14 / dVar16)) *
                               dVar12);
            local_10c = (float)((double)(*(float *)(iVar6 + 0x638) * (float)(dVar13 / dVar15)) *
                               dVar12);
            func_0x82759e08((double)((float)(dVar16 * dVar11 + (double)*(float *)(iVar6 + 0x610)) *
                                    (float)(dVar14 / dVar16)),
                            (double)((float)(dVar15 * dVar11 + (double)*(float *)(iVar6 + 0x618)) *
                                    (float)(dVar13 / dVar15)),uVar10,auStack_1c0);
            local_188 = (int)((double)*(float *)(iVar6 + 0x628) * dVar17);
            local_184 = (int)((double)*(float *)(iVar6 + 0x62c) * dVar17);
            local_190 = (int)((double)*(float *)(iVar6 + 0x620) * dVar17);
            local_310 = (longlong)local_190;
            local_18c = (int)((double)*(float *)(iVar6 + 0x624) * dVar17);
            func_0x8275a308(auStack_1c0,uVar7);
          }
        }
        func_0x8275a3f8(auStack_1c0);
        uVar9 = uVar9 + 1;
        iVar8 = iVar8 + 0x40;
      } while ((int)uVar9 < iVar3);
    }
    (**(code **)(**(int **)(iVar4 + 0x165c) + 0xc))(*(int **)(iVar4 + 0x165c),uVar7);
  }
  FUN_82efd1f4();
  return;
}

