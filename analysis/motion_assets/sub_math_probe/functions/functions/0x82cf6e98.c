// rea decompile_all
// name: FUN_82cf6e98
// address: 0x82cf6e98
// body: available
// range: 0x82cf6e98-0x82cf718f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1e1512da50c5e3c7ab7cc7846841073b0b9ff1cdc502b62ffab8f7775239c6bb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_math_probe/seeds.tsv (sha256 55a1701f1fca6397296ec1efd3a9cb334889f4f4ca819cdb9d52affdd8d011ef: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cf6e98(void)

{
  uint uVar1;
  float fVar2;
  int iVar3;
  int iVar5;
  ulonglong uVar4;
  int iVar6;
  int iVar7;
  undefined4 *puVar8;
  longlong lVar9;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined2 local_64;
  ushort uStack_62;
  uint local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  
  iVar5 = FUN_82efc900();
  iVar3 = DAT_8344ac98;
  if (DAT_8344ac98 == 0) goto LAB_82cf713c;
  func_0x82b93bd8(DAT_8344ac98,*(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x664));
  fVar2 = *(float *)(iVar5 + 0x18) + *(float *)(iVar5 + 0x10);
  if (*(float *)(iVar5 + 0x1c) + *(float *)(iVar5 + 0xc) + *(float *)(iVar5 + 0x24) +
      *(float *)(iVar5 + 0x14) + *(float *)(iVar5 + 0x20) <= fVar2) {
    if (*(float *)(iVar5 + 0x1c) + *(float *)(iVar5 + 0xc) + *(float *)(iVar5 + 0x24) +
        *(float *)(iVar5 + 0x14) + *(float *)(iVar5 + 0x20) < fVar2) {
      uVar4 = (ulonglong)*(uint *)(*(int *)(iVar5 + 0x128) + 0x664);
      goto LAB_82cf6f58;
    }
  }
  else {
    uVar4 = (**(code **)(**(int **)(iVar5 + 0x128) + 0xbc))();
LAB_82cf6f58:
    func_0x82b8a1c0(iVar3,uVar4);
  }
  iVar7 = DAT_835329a0;
  if (DAT_835329a0 != 0) {
    puVar8 = &local_68;
    local_68 = 0;
    lVar9 = 8;
    do {
      puVar8 = puVar8 + 1;
      *puVar8 = 0;
      lVar9 = lVar9 + -1;
    } while (lVar9 != 0);
    local_70 = 0x11;
    local_6c = *(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x664);
    iVar6 = func_0x82b994e8(*(int *)(iVar5 + 0x128),iVar5 + 0x158);
    if ((iVar6 != 0) && (*(undefined4 **)(iVar6 + 0x14) != (undefined4 *)0x0)) {
      local_68 = **(undefined4 **)(iVar6 + 0x14);
    }
    iVar6 = *(int *)(iVar5 + 0x1f8);
    uStack_62 = 0;
    local_60 = 0;
    local_5c = 0;
    local_58 = 0;
    local_54 = 0;
    local_50 = 0;
    local_4c = 0;
    local_48 = 0;
    if (((iVar6 - 1U < 7) && (iVar6 != 1)) && (iVar6 != 2)) {
      if (iVar6 == 3) {
        local_64 = 1;
      }
      else if (iVar6 == 4) {
        local_64 = 2;
      }
      else if (iVar6 == 5) {
        local_64 = 3;
      }
      else if (iVar6 == 6) {
        local_64 = 4;
      }
      else {
        local_64 = 5;
      }
    }
    else {
      local_64 = 0;
    }
    iVar6 = func_0x82b994e8(*(undefined4 *)(iVar5 + 0x128),iVar5 + 0x158);
    if ((iVar6 != 0) && (*(int *)(iVar6 + 0x14) != 0)) {
      uVar1 = *(uint *)(*(int *)(iVar6 + 0x14) + 0x3c);
      if ((uVar1 & 0xfc000000) == 0x10000000) {
        uStack_62 = (ushort)(uVar1 >> 0x14) & 0x3f;
      }
      local_60 = (*(uint *)(*(int *)(iVar6 + 0x14) + 0x1c) & 0x100) << 0x17 | local_60 & 0x7fffffff;
    }
    iVar6 = (**(code **)(**(int **)(iVar5 + 0x128) + 0xbc))();
    if (((-1 < iVar6) && (iVar6 < 10)) && (*(int *)((iVar6 + 0x5f) * 4 + DAT_83574a08) != 0)) {
      local_60 = (*(uint *)(iVar5 + 0x9c) & 1) << 0x1e | local_60 & 0xbfffffff;
    }
    func_0x82d53c70(iVar7,&local_70);
  }
  iVar7 = func_0x82b87ca8(iVar3,*(undefined4 *)(*(int *)(iVar5 + 0x128) + 0x664));
  if (iVar7 != 0) {
    func_0x82b90ab0(iVar3,0xc);
  }
  func_0x82b8c710(iVar3);
LAB_82cf713c:
  if (DAT_8344add0 != 0) {
    func_0x82bde098();
  }
  (**(code **)(**(int **)(iVar5 + 0x128) + 0xbc))();
  *(undefined4 *)(iVar5 + 0x20c) = 0;
  if (*(int *)(iVar5 + 0x1f8) == 5) {
    *(undefined4 *)(iVar5 + 0x13c) = 1;
  }
  else {
    *(undefined4 *)(iVar5 + 0x13c) = 0;
    *(undefined4 *)(iVar5 + 0x154) = 0;
  }
  return;
}

