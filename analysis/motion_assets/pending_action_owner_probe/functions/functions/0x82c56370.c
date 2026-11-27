// rea decompile_all
// name: FUN_82c56370
// address: 0x82c56370
// body: available
// range: 0x82c56370-0x82c563d7 inclusive
// range: 0x82c5640c-0x82c568b7 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62109bd6809abf6b59ac4a535f3bf349d0a28f4992ec69a528b65b70299375fe
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/pending_action_owner_probe/seeds.tsv (sha256 efeb2dc18eec61b843d3c97ba071e6065cceeb97edfd62d844b5c7cd32334283: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82c56370(undefined8 param_1,int param_2)

{
  bool bVar1;
  int iVar4;
  int iVar5;
  int *piVar6;
  longlong lVar2;
  undefined4 uVar7;
  int iVar8;
  undefined8 *puVar9;
  undefined8 uVar3;
  uint uVar10;
  longlong lVar11;
  uint *puVar12;
  uint local_70;
  int local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined1 auStack_60 [96];
  
  iVar4 = FUN_82efc8f0();
  iVar8 = DAT_835338b0;
  local_70 = 0x52;
  local_6c = 0x56;
  local_68 = 0x57;
  local_64 = 0x58;
  switch(*(undefined4 *)(iVar4 + 0x5bc)) {
  case 0:
    bVar1 = true;
    puVar12 = &local_70;
    lVar11 = 4;
    do {
      uVar10 = *puVar12 & 0xffff;
      iVar5 = func_0x82b4d818(DAT_83574a14,uVar10);
      if ((iVar5 != 0) && (iVar5 = func_0x82b4d818(DAT_83574a14,uVar10), iVar5 != 0)) {
        piVar6 = (int *)func_0x82b4d818(DAT_83574a14,uVar10);
        lVar2 = (**(code **)(*piVar6 + 0x90))();
        bVar1 = (bool)(lVar2 != 0 & bVar1);
      }
      lVar11 = lVar11 + -1;
      puVar12 = puVar12 + 1;
    } while (lVar11 != 0);
    if (bVar1) {
      if (param_2 == 0) {
        uVar7 = func_0x82e37810();
        *(undefined4 *)(iVar4 + 0x5ac) = uVar7;
        iVar8 = func_0x82c5a3d8(iVar4 + 0x28);
      }
      else {
        uVar7 = func_0x82e379e8(iVar8);
        *(undefined4 *)(iVar4 + 0x5ac) = uVar7;
        iVar8 = func_0x82c5a780(iVar4 + 0x28,0);
      }
      *(int *)(iVar4 + 0x5b0) = iVar8;
      if ((*(int *)(iVar4 + 0x5ac) != 0) || (iVar8 != 0)) {
        func_0x82ee8998(DAT_83574a00);
        *(undefined4 *)(iVar4 + 0x5bc) = 1;
        return 0;
      }
      uVar10 = (uint)(param_2 == 0);
      *(undefined4 *)(iVar4 + 0x5bc) = 0xb;
LAB_82c564ec:
      if (uVar10 != 0) {
        func_0x82c560e8(iVar4);
      }
    }
    goto LAB_82c564fc;
  case 1:
    iVar8 = func_0x82eceb88();
    if (iVar8 == 0) {
      func_0x82b4d460(DAT_83574a14);
      func_0x82b4c5c0(DAT_83574a10);
    }
    uVar3 = 0;
    *(undefined4 *)(iVar4 + 0x5bc) = 2;
    break;
  case 2:
    func_0x82b29f28(DAT_8344a8ac,6,0x1b);
    uVar3 = 0;
    *(undefined4 *)(iVar4 + 0x5bc) = 3;
    break;
  case 3:
    iVar8 = func_0x82b29b00(DAT_8344a8ac,6);
    if (iVar8 != 0) {
      *(undefined4 *)(iVar4 + 0x5bc) = 4;
      return 0;
    }
    goto LAB_82c564fc;
  case 4:
    uVar3 = 0;
    *(undefined4 *)(iVar4 + 0x5bc) = 5;
    break;
  case 5:
    uVar3 = 0;
    *(undefined4 *)(iVar4 + 0x5bc) = 7;
    break;
  case 6:
    if (*(int *)(iVar4 + 0x5b0) != 0) {
      *(undefined4 *)(iVar4 + 0x5bc) = 8;
      uVar10 = (uint)LZCOUNT(*(undefined4 *)(iVar4 + 0x5ac)) >> 5;
      goto LAB_82c564ec;
    }
    goto LAB_82c56684;
  case 7:
    if (*(int *)(iVar4 + 0x5ac) != 0) {
      *(undefined4 *)(iVar4 + 0x5b8) = 0x5d;
      (**(code **)(*DAT_83574a10 + 0x10))(DAT_83574a10,0x19,1);
      (**(code **)(*DAT_83574a10 + 0x34))(DAT_83574a10,0xffffffffffffffff);
      *(undefined4 *)(iVar4 + 0x5bc) = 9;
      func_0x82c55678(iVar4,*(undefined4 *)(iVar8 + 0x44));
      func_0x82c560e8();
      return 0;
    }
LAB_82c5664c:
    uVar3 = 0;
    *(undefined4 *)(iVar4 + 0x5bc) = 6;
    break;
  case 8:
    func_0x82c5a018(&local_70,iVar4 + 0x28);
    if (-1 < local_6c) {
      *(undefined4 *)(iVar4 + 0x5b8) = 0x5e;
      (**(code **)(*DAT_83574a10 + 0x10))(DAT_83574a10,0x19,1);
      (**(code **)(*DAT_83574a10 + 0x34))(DAT_83574a10,0xffffffffffffffff);
      *(undefined4 *)(iVar4 + 0x5bc) = 9;
      return 0;
    }
LAB_82c56684:
    uVar3 = 0;
    *(undefined4 *)(iVar4 + 0x5bc) = 0xb;
    break;
  case 9:
    iVar8 = (**(code **)(*DAT_83574a10 + 0x38))();
    if (iVar8 != 0) {
      iVar8 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,*(undefined4 *)(iVar4 + 0x5b8));
      if (iVar8 == 0) {
        (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,*(undefined4 *)(iVar4 + 0x5b8),0);
      }
      func_0x82c6e7b8(6);
      (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,*(undefined4 *)(iVar4 + 0x5b8),0);
      *(undefined4 *)(iVar4 + 0x5bc) = 10;
      if ((*(int *)(iVar4 + 0x5b8) == 0x5d) && (9999 < *(int *)(DAT_83577434 + 0x11780))) {
        uVar3 = func_0x82337a08();
        func_0x82337a08();
        func_0x82337ea8(uVar3,0x1b);
        return 0;
      }
    }
    goto LAB_82c564fc;
  case 10:
    iVar8 = (**(code **)(*DAT_83574a14 + 0x90))(DAT_83574a14,*(undefined4 *)(iVar4 + 0x5b8));
    if (iVar8 != 0) {
      (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,*(undefined4 *)(iVar4 + 0x5b8));
      if (*(int *)(iVar4 + 0x5b8) != 0x5d) {
        puVar9 = (undefined8 *)func_0x82c5a018(auStack_60,iVar4 + 0x28);
        func_0x82c591a8(iVar4 + 0x28,*puVar9,0);
        *(undefined4 *)(iVar4 + 0x5bc) = 8;
        return 0;
      }
      goto LAB_82c5664c;
    }
LAB_82c564fc:
    uVar3 = 0;
    break;
  case 0xb:
    func_0x82b29aa8(DAT_8344a8ac,6);
    func_0x82e36200(iVar8);
    (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,0x19,1);
    uVar3 = 0;
    *(undefined4 *)(iVar4 + 0x5bc) = 0xc;
    break;
  default:
    uVar3 = 1;
  }
  return uVar3;
}

