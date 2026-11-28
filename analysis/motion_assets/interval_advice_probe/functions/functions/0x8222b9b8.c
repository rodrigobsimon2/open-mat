// rea decompile_all
// name: FUN_8222b9b8
// address: 0x8222b9b8
// body: available
// range: 0x8222b9b8-0x8222b9eb inclusive
// range: 0x8222ba30-0x8222bd83 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b4b334ddb92f3ab7dd330e8d3bf40b0fab72d3100779fbfc0c22ca398261d64
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/interval_advice_probe/seeds.tsv (sha256 0865b84aafef04f5827ae0dbe638dacef07c9a5c34b77d6b5872616959ec307a: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8222b9b8(void)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  int *piVar5;
  longlong lVar6;
  int local_60;
  int local_5c;
  int local_58;
  
  piVar1 = (int *)FUN_82efc8f8();
  switch(piVar1[0x4a]) {
  case 0:
    (**(code **)(*piVar1 + 200))(piVar1);
    piVar1[0x4a] = 1;
    break;
  case 1:
    (**(code **)(*piVar1 + 0x50))(piVar1);
    piVar1[0x4a] = 2;
    break;
  case 2:
    iVar3 = (**(code **)(*piVar1 + 0x54))(piVar1);
    if (iVar3 != 0) {
      piVar1[0x4a] = 3;
    }
    break;
  case 3:
    (**(code **)(*piVar1 + 0x58))(piVar1);
    piVar1[0x4a] = 4;
    break;
  case 4:
    iVar3 = (**(code **)(*piVar1 + 0x5c))(piVar1);
    if (iVar3 == 0) {
      return;
    }
    if (piVar1[0x5c] == 0) {
      lVar6 = func_0x82ed1320();
      piVar1[0x4a] = (-(uint)(lVar6 != 0) & 0xfffffffe) + 7;
      return;
    }
  case 0xd:
switchD_8222b9e8_caseD_d:
    piVar1[0x4a] = 0xe;
    break;
  case 5:
    (**(code **)(*piVar1 + 0x60))(piVar1);
    piVar1[0x4a] = 6;
    break;
  case 6:
    iVar3 = (**(code **)(*piVar1 + 100))(piVar1);
    if (iVar3 != 0) {
      piVar1[0x4a] = 7;
    }
    break;
  case 7:
    (**(code **)(*piVar1 + 0x2c))(&local_60,piVar1);
    if (local_60 != 0x11) {
      piVar1[0x4a] = local_60;
      if (local_60 == 0xf) {
        piVar1[0x4b] = local_5c;
      }
      else if (local_60 == 0x10) {
        piVar1[0x4c] = local_58;
      }
    }
    break;
  case 8:
    func_0x82ed4f28();
    piVar1[0x4a] = 9;
    break;
  case 9:
    uVar2 = (**(code **)(*piVar1 + 0x74))(piVar1);
    piVar1[0x4a] = ((uint)LZCOUNT(uVar2) >> 5) + 10;
    break;
  case 10:
    piVar5 = &DAT_83541fe0;
    lVar6 = 0;
    puVar4 = &DAT_833e0428;
    do {
      if ((*piVar5 / 100 < 0x4b0) || (0x4d7 < *piVar5 / 100)) {
        *puVar4 = 0;
      }
      else if (((DAT_83574a0c == 0) || (iVar3 = func_0x82228230(DAT_83574a0c,lVar6), iVar3 == 0)) ||
              (iVar3 = func_0x82bcdec8(), iVar3 == 0)) {
        uVar2 = func_0x827e6e90(lVar6,lVar6 + 0x13,0xffffffffffffffff);
        *puVar4 = uVar2;
      }
      piVar5 = piVar5 + 0x143a;
      lVar6 = lVar6 + 1;
      puVar4 = puVar4 + 0x14;
    } while ((int)piVar5 < -0x7cab3e50);
    piVar1[0x4a] = 0xb;
    break;
  case 0xb:
    if (piVar1[0x5c] == 0) {
      (**(code **)(*piVar1 + 0x68))(piVar1);
      piVar1[0x4a] = 0xc;
      return;
    }
    goto switchD_8222b9e8_caseD_d;
  case 0xc:
    iVar3 = (**(code **)(*piVar1 + 0x6c))(piVar1);
    if (iVar3 != 0) {
      piVar1[0x4a] = 0xd;
    }
    break;
  case 0xe:
    (**(code **)(*piVar1 + 0x30))(&local_60,piVar1);
    if (local_60 != 0x11) {
      piVar1[0x4a] = local_60;
      piVar1[0x4b] = local_5c;
      piVar1[0x4c] = local_58;
    }
    break;
  case 0xf:
    piVar1[0x56] = 1;
    piVar1[0x4d] = piVar1[0x4b];
    break;
  case 0x10:
    piVar1[0x56] = 2;
    piVar1[0x4f] = piVar1[0x4c];
  }
  return;
}

