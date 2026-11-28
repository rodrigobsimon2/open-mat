// rea decompile_all
// name: FUN_82d67a08
// address: 0x82d67a08
// body: available
// range: 0x82d67a08-0x82d67c1f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 371def5403a640e74cc7d984e22e05cf26d85fb18290b2a9658c33b742ae0e70
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/body_cylinder_helpers_probe/seeds.tsv (sha256 9d83f48ea9c110742b65dafa817f4f9e53050788059c074c70bea92d4d4ea31f: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82d67a08(void)

{
  ushort uVar1;
  uint uVar2;
  bool bVar3;
  float fVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  
  piVar5 = (int *)FUN_82efc908();
  iVar6 = func_0x82b9c7e8(piVar5,(ulonglong)(uint)piVar5[0x1bb9] + 0x330);
  if (iVar6 != 0) {
    bVar3 = false;
    iVar7 = (**(code **)(*piVar5 + 0xbc))(piVar5);
    if ((((-1 < iVar7) && (iVar7 < 10)) &&
        (iVar7 = *(int *)((iVar7 + 0x5f) * 4 + DAT_83574a08), iVar7 != 0)) &&
       (iVar7 = func_0x82b9c8e0(iVar7,(ulonglong)*(uint *)(iVar7 + 0x6ee4) + 0x330), iVar7 == 1)) {
      bVar3 = true;
    }
    if (*(int *)(iVar6 + 8) == 1) {
      if (bVar3) {
        uVar1 = *(ushort *)(iVar6 + 0x98);
      }
      else {
        uVar1 = *(ushort *)(iVar6 + 0x84);
      }
      if (uVar1 != 0xffff) {
        if ((piVar5[0xf38] & 0xfU) != 0) {
          return 1.0;
        }
        return (double)((float)uVar1 * 0.01);
      }
    }
    else if (*(int *)(iVar6 + 8) == 2) {
      if (bVar3) {
        uVar1 = *(ushort *)(iVar6 + 0x4e);
      }
      else {
        uVar1 = *(ushort *)(iVar6 + 0x58);
      }
      if (uVar1 != 0xffff) {
        if ((piVar5[0xf38] & 0xfU) != 0) {
          return 1.0;
        }
        return (double)((float)uVar1 * 0.01);
      }
    }
  }
  iVar6 = (**(code **)(*piVar5 + 0xbc))(piVar5);
  if ((-1 < iVar6) && (iVar6 < 10)) {
    uVar2 = *(uint *)((iVar6 + 0x5f) * 4 + DAT_83574a08);
    if (((ulonglong)uVar2 != 0) &&
       ((((ulonglong)uVar2 != 0xffffffffffffa9c2 && (*(short *)(uVar2 + 0x5640) == 5)) ||
        ((*(int *)(uVar2 + 0x3d04) != 0 &&
         (iVar6 = func_0x82c1e6d8(*(undefined4 *)(uVar2 + 0x3d0c)), iVar6 != 0)))))) {
      if (piVar5[0xe6c] != 0) {
        return (double)DAT_8333aa60;
      }
      return (double)DAT_8333aa5c;
    }
  }
  iVar6 = func_0x82b96990(piVar5);
  fVar4 = DAT_8333aa54;
  if (iVar6 != 0) {
    fVar4 = DAT_8333aa58;
  }
  return (double)fVar4;
}

