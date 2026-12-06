// rea decompile_all
// name: FUN_82be4310
// address: 0x82be4310
// body: available
// range: 0x82be4310-0x82be45f7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1bf3337397b543c0ce7c4a93d7fd2af6feeb5a022a4d58830d13ea89b8403c5a
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/ragdoll_drive_probe/seeds.tsv (sha256 b265f32c989a541ccdca725428ad7709b990bcce61c9fe3db3bcbcf30ddb480d: 21 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 20 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be4310(undefined8 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  uint uVar5;
  int *piVar6;
  uint *puVar7;
  int iVar8;
  longlong lVar9;
  int *piVar10;
  uint local_c0 [4];
  int local_b0 [4];
  uint local_a0 [40];
  
  piVar3 = (int *)FUN_82efc8dc();
  if (*piVar3 != piVar3[1]) {
    *piVar3 = piVar3[1];
    local_c0[0] = 2;
    local_b0[0] = 3;
    puVar7 = local_c0;
    local_b0[1] = 4;
    lVar9 = 2;
    local_c0[1] = 3;
    do {
      uVar5 = *puVar7;
      if ((((int)uVar5 < 0) || (0x1a < (int)uVar5)) ||
         (iVar8 = *(int *)((uVar5 + 0x45) * 4 + param_2), iVar8 == -1)) {
LAB_82be43b0:
        uVar4 = 0;
      }
      else {
        iVar8 = *(int *)(*(int *)(*(int *)(param_2 + 0xc) + 0x20) + iVar8 * 4);
        if (iVar8 < 0) goto LAB_82be43b0;
        uVar4 = *(undefined4 *)(iVar8 * 4 + *(int *)(*(int *)(param_2 + 0xc) + 8));
      }
      func_0x82be4268(piVar3,uVar4,local_b0[*piVar3]);
      lVar9 = lVar9 + -1;
      puVar7 = puVar7 + 1;
    } while (lVar9 != 0);
  }
  piVar6 = local_b0;
  piVar10 = piVar3 + 4;
  lVar9 = 2;
  do {
    iVar8 = *piVar10;
    if ((iVar8 != piVar10[-2]) || (piVar10[4] != piVar10[2])) {
      local_b0[0] = 0x15;
      local_b0[1] = 0x16;
      iVar1 = *piVar6;
      piVar10[-2] = iVar8;
      piVar10[2] = piVar10[4];
      if ((iVar1 < 0) ||
         ((0x1a < iVar1 || (iVar1 = *(int *)((iVar1 + 0x45) * 4 + param_2), iVar1 == -1)))) {
LAB_82be4488:
        uVar4 = 0;
      }
      else {
        iVar1 = *(int *)(*(int *)(*(int *)(param_2 + 0xc) + 0x20) + iVar1 * 4);
        if (iVar1 < 0) goto LAB_82be4488;
        uVar4 = *(undefined4 *)(iVar1 * 4 + *(int *)(*(int *)(param_2 + 0xc) + 8));
      }
      local_c0[0] = 0;
      local_c0[1] = 0x20;
      local_c0[2] = 0x80;
      local_a0[0] = 0x4f;
      local_a0[1] = 0x52;
      local_a0[2] = 0;
      local_a0[3] = 0x47;
      local_a0[4] = 7;
      func_0x82be4268(piVar3,uVar4,local_c0[piVar10[4]] | local_a0[iVar8]);
    }
    lVar9 = lVar9 + -1;
    piVar10 = piVar10 + 1;
    piVar6 = piVar6 + 1;
  } while (lVar9 != 0);
  iVar8 = piVar3[0xb];
  if (iVar8 == piVar3[10]) goto LAB_82be454c;
  piVar3[10] = iVar8;
  local_b0[0] = 1;
  local_b0[1] = 2;
  if (*(int *)(param_2 + 0x148) == -1) {
LAB_82be4534:
    uVar4 = 0;
  }
  else {
    iVar1 = *(int *)(*(int *)(*(int *)(param_2 + 0xc) + 0x20) + *(int *)(param_2 + 0x148) * 4);
    if (iVar1 < 0) goto LAB_82be4534;
    uVar4 = *(undefined4 *)(iVar1 * 4 + *(int *)(*(int *)(param_2 + 0xc) + 8));
  }
  func_0x82be4268(piVar3,uVar4,local_b0[iVar8]);
LAB_82be454c:
  iVar8 = 0;
  piVar6 = piVar3 + 0xc;
  do {
    iVar1 = piVar6[2];
    if (iVar1 != *piVar6) {
      *piVar6 = iVar1;
      local_b0[0] = 1;
      local_b0[1] = 2;
      uVar5 = iVar8 == 0 ^ 1;
      if ((uVar5 + 10 < 0x1b) && (iVar2 = *(int *)((uVar5 + 0x4f) * 4 + param_2), iVar2 != -1)) {
        iVar2 = *(int *)(*(int *)(*(int *)(param_2 + 0xc) + 0x20) + iVar2 * 4);
        if (iVar2 < 0) goto LAB_82be45c8;
        uVar4 = *(undefined4 *)(iVar2 * 4 + *(int *)(*(int *)(param_2 + 0xc) + 8));
      }
      else {
LAB_82be45c8:
        uVar4 = 0;
      }
      func_0x82be4268(piVar3,uVar4,local_b0[iVar1]);
    }
    iVar8 = iVar8 + 1;
    piVar6 = piVar6 + 1;
    if (1 < iVar8) {
      return;
    }
  } while( true );
}

