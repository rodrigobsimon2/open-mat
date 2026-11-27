// rea decompile_all
// name: FUN_829b3588
// address: 0x829b3588
// body: available
// range: 0x829b3588-0x829b396f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_829b3588(undefined8 param_1,int param_2)

{
  uint uVar1;
  bool bVar2;
  bool bVar3;
  int *piVar6;
  ulonglong uVar4;
  int iVar7;
  undefined8 uVar5;
  undefined2 *puVar8;
  longlong lVar9;
  int iVar10;
  longlong lVar11;
  ulonglong uVar12;
  undefined **ppuVar14;
  longlong lVar13;
  undefined4 local_60;
  int local_5c;
  undefined1 local_58;
  undefined1 local_57;
  undefined1 local_56;
  undefined1 local_55;
  undefined1 local_54;
  
  piVar6 = (int *)FUN_82efc8f4();
  uVar4 = func_0x82921780(piVar6,0);
  if (((uVar4 & 0xffffffff) != 0) && (iVar7 = func_0x82921030(uVar4,0), iVar7 != 0)) {
    iVar7 = func_0x829741b0();
    if (iVar7 == 0) {
      iVar7 = piVar6[0xe9];
    }
    else {
      iVar7 = piVar6[0xea];
    }
    func_0x829218f8(piVar6,piVar6[0xe8],iVar7);
  }
  if (param_2 != 0) {
    uVar5 = func_0x829b2200(piVar6);
    if ((uVar4 & 0xffffffff) == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = func_0x82921030(uVar4,1);
    }
    iVar7 = (**(code **)(*piVar6 + 0xd0))(piVar6);
    if (iVar7 == 0) {
      func_0x829b4840(piVar6);
      iVar7 = FUN_829086b8();
      if (iVar7 != 0) {
        func_0x82ca0470(&local_60,iVar7);
        puVar8 = (undefined2 *)func_0x822c2840(iVar7);
        if (puVar8 != (undefined2 *)0x0) {
          if (puVar8[4] == 0x204) {
LAB_829b37e0:
            local_5c = 0;
            if (DAT_83576fe8 != 0) {
              func_0x82edb008(DAT_83576fe8,&local_5c,*puVar8,iVar7,0);
              local_60 = local_5c;
            }
          }
          else {
            iVar10 = *(int *)(*(int *)(iVar7 + 0x6ee4) + 0x294);
            if ((DAT_8335645c & 1) == 0) {
              DAT_8335645c = DAT_8335645c | 1;
              DAT_83356458 = -1;
            }
            local_5c = DAT_83356458;
            uVar12 = 0;
            ppuVar14 = &PTR_s_CG501_833293c4;
            do {
              func_0x8223a598(&local_5c,*ppuVar14);
              if (iVar10 == local_5c) goto LAB_829b37e0;
              uVar12 = uVar12 + 4;
              ppuVar14 = ppuVar14 + 1;
            } while ((uVar12 & 0xffffffff) < 0xc);
          }
        }
        local_54 = 0;
        local_58 = local_60._0_1_;
        local_57 = local_60._1_1_;
        local_56 = local_60._2_1_;
        local_55 = (undefined1)local_60;
        iVar7 = func_0x82ca0570(iVar7,0);
        FUN_82906bb0(&local_58,&local_58,iVar7 != 0);
        bVar2 = false;
        lVar9 = -1;
        lVar11 = -1;
        lVar13 = 0;
        iVar7 = func_0x829f6818(uVar5);
        bVar3 = false;
        if (0 < iVar7) {
          do {
            bVar2 = bVar3;
            iVar7 = func_0x82969588(uVar5,lVar13);
            iVar10 = iVar7 + -4;
            if (iVar7 == 0) {
              iVar10 = 0;
            }
            iVar7 = func_0x827a0308(*(undefined4 *)(*(int *)(iVar10 + 0x50) + 0x104),&local_58,4);
            if (iVar7 == 0) {
              bVar2 = true;
              lVar9 = lVar13;
              break;
            }
            iVar7 = func_0x827a0308(*(undefined4 *)(*(int *)(iVar10 + 0x50) + 0x104),&local_58,3);
            if (iVar7 == 0) {
              bVar2 = true;
              lVar11 = lVar13;
            }
            lVar13 = lVar13 + 1;
            iVar7 = func_0x829f6818(uVar5);
            bVar3 = bVar2;
          } while ((int)lVar13 < iVar7);
        }
        if ((uVar4 & 0xffffffff) != 0) {
          if (bVar2) {
            if (((int)lVar9 == -1) && (lVar9 = lVar11, (int)lVar11 == -1)) goto LAB_829b393c;
          }
          else {
            lVar9 = 0;
          }
LAB_829b3930:
          func_0x82926d10(uVar4,lVar9,1);
        }
      }
    }
    else {
      uVar1 = piVar6[0x1aad];
      if ((*(int *)(DAT_8357498c + 8) == 0) ||
         (((*(int *)(DAT_8357498c + 4) == 0 || ((int)uVar1 < 0)) ||
          (*(int *)(DAT_8357498c + 4) <= (int)uVar1)))) {
        lVar9 = 0;
      }
      else {
        lVar9 = ((ulonglong)uVar1 & 0x1fffffff) * 8 + (ulonglong)*(uint *)(DAT_8357498c + 8);
      }
      func_0x8279ff18(&local_58,5,lVar9,4);
      FUN_82906bb0(&local_58,&local_58,piVar6[0x1aae] != 0);
      local_54 = 0;
      lVar9 = 0;
      iVar7 = func_0x829f6818(uVar5);
      if (0 < iVar7) {
        do {
          iVar7 = func_0x82969588(uVar5,lVar9);
          iVar10 = iVar7 + -4;
          if (iVar7 == 0) {
            iVar10 = 0;
          }
          iVar7 = func_0x827a0308(*(undefined4 *)(*(int *)(iVar10 + 0x50) + 0x104),&local_58,4);
          if (iVar7 == 0) {
            if ((uVar4 & 0xffffffff) != 0) goto LAB_829b3930;
            break;
          }
          lVar9 = lVar9 + 1;
          iVar7 = func_0x829f6818(uVar5);
        } while ((int)lVar9 < iVar7);
      }
    }
  }
LAB_829b393c:
  (**(code **)(*piVar6 + 0xc0))(piVar6,0);
  (**(code **)(*piVar6 + 0xc4))(piVar6);
  return;
}

