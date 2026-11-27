// rea decompile_all
// name: FUN_829844c8
// address: 0x829844c8
// body: available
// range: 0x829844c8-0x8298488b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_829844c8(undefined8 param_1,int param_2)

{
  uint uVar1;
  bool bVar2;
  int *piVar6;
  ulonglong uVar3;
  int iVar7;
  int iVar8;
  undefined8 uVar4;
  undefined8 uVar5;
  longlong lVar9;
  longlong lVar10;
  longlong lVar11;
  undefined1 local_60;
  undefined1 local_5f;
  undefined1 local_5e;
  undefined1 local_5d;
  undefined1 local_5c;
  undefined1 local_5b;
  undefined1 local_5a;
  undefined1 local_59;
  undefined1 local_58;
  
  piVar6 = (int *)FUN_82efc8f8();
  uVar3 = func_0x82921780(piVar6,1);
  if ((uVar3 & 0xffffffff) == 0) {
    iVar7 = 0;
  }
  else {
    iVar7 = func_0x82921030(uVar3,0);
  }
  iVar8 = 0;
  if (iVar7 != 0) {
    iVar8 = func_0x829741b0();
  }
  iVar7 = func_0x82982478(piVar6,iVar8);
  func_0x829218f8(piVar6,piVar6[0x1b780],piVar6[iVar7 + (iVar8 + 0xdbc1) * 2]);
  if (param_2 == 0) goto LAB_82984870;
  uVar4 = func_0x82921780(piVar6,3);
  if ((uVar3 & 0xffffffff) == 0) {
    uVar4 = 0;
  }
  else {
    uVar4 = func_0x82921030(uVar4,0);
  }
  uVar5 = func_0x82982f68(piVar6);
  if (piVar6[99] != 0) {
    iVar7 = piVar6[0x65];
    if (((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
       ((iVar7 < 0 || (*(int *)(DAT_8357498c + 4) <= iVar7)))) {
      iVar7 = 0;
    }
    else {
      iVar7 = iVar7 * 8 + *(int *)(DAT_8357498c + 8);
    }
    func_0x8279ff18(&local_5c,5,iVar7,4);
    if ((*(byte *)(iVar7 + 6) & 4) == 0) {
      func_0x82980960(&local_5c);
    }
    FUN_82906bb0(&local_5c,&local_5c,piVar6[0x66] != 0);
    lVar10 = 0;
    iVar7 = func_0x829f6818(uVar5);
    if (0 < iVar7) {
      do {
        iVar7 = func_0x82969588(uVar5,lVar10);
        iVar8 = iVar7 + -4;
        if (iVar7 == 0) {
          iVar8 = 0;
        }
        uVar1 = *(uint *)(iVar8 + 0x150);
        if ((((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
            ((int)uVar1 < 0)) || (*(int *)(DAT_8357498c + 4) <= (int)uVar1)) {
          lVar9 = 0;
        }
        else {
          lVar9 = ((ulonglong)uVar1 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
        }
        iVar7 = func_0x827a0308(&local_5c,lVar9,4);
        if (iVar7 == 0) goto LAB_82984864;
        lVar10 = lVar10 + 1;
        iVar7 = func_0x829f6818(uVar5);
      } while ((int)lVar10 < iVar7);
    }
    goto LAB_82984870;
  }
  iVar7 = FUN_82908678(iVar8);
  if (((DAT_83574a08 == 0) || (iVar7 < 0)) || (9 < iVar7)) {
    iVar7 = 0;
  }
  else {
    iVar7 = *(int *)((iVar7 + 0x5f) * 4 + DAT_83574a08);
  }
  if (iVar7 == 0) goto LAB_82984870;
  func_0x82ca0470(&local_60,iVar7);
  lVar9 = func_0x82ca0570(iVar7,0);
  local_58 = 0;
  local_5c = local_60;
  local_5b = local_5f;
  local_5a = local_5e;
  local_59 = local_5d;
  FUN_82906bb0(&local_5c,&local_5c,lVar9 != 0);
  func_0x82980960(&local_5c);
  bVar2 = false;
  lVar9 = -1;
  lVar10 = 0;
  iVar7 = func_0x829f6818(uVar5);
  if (iVar7 < 1) {
LAB_82984860:
    lVar10 = 0;
  }
  else {
    do {
      iVar7 = func_0x82969588(uVar5,lVar10);
      iVar8 = iVar7 + -4;
      if (iVar7 == 0) {
        iVar8 = 0;
      }
      uVar1 = *(uint *)(iVar8 + 0x150);
      if (((*(int *)(DAT_8357498c + 8) == 0) || (*(int *)(DAT_8357498c + 4) == 0)) ||
         (((int)uVar1 < 0 || (*(int *)(DAT_8357498c + 4) <= (int)uVar1)))) {
        lVar11 = 0;
      }
      else {
        lVar11 = ((ulonglong)uVar1 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
      }
      iVar7 = func_0x827a0308(&local_5c,lVar11,4);
      if (iVar7 == 0) {
        if ((int)lVar10 != -1) goto LAB_82984864;
        goto LAB_82984840;
      }
      iVar7 = func_0x827a0308(&local_5c,lVar11,3);
      if (iVar7 == 0) {
        bVar2 = true;
        lVar9 = lVar10;
      }
      lVar10 = lVar10 + 1;
      iVar7 = func_0x829f6818(uVar5);
    } while ((int)lVar10 < iVar7);
    if (!bVar2) goto LAB_82984860;
LAB_82984840:
    lVar10 = lVar9;
    if ((int)lVar10 == -1) goto LAB_82984870;
  }
LAB_82984864:
  func_0x82926d10(uVar4,lVar10,1);
LAB_82984870:
  (**(code **)(*piVar6 + 0xf4))(piVar6);
  return;
}

