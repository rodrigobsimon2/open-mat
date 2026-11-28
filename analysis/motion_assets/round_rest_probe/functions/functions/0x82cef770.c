// rea decompile_all
// name: FUN_82cef770
// address: 0x82cef770
// body: available
// range: 0x82cef770-0x82cefc8b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2b4895d64b3263dd4592e38dc557eaafa2ba2b7eeb106e303d0a6e94041c315f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82cefc88 to 0x82efc934 FUN_82efc934 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest_probe/seeds.tsv (sha256 046195926b4c22ac094930d73c667c68c6adc7e696e5b35323b420adfaf24d85: 28 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 27 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cef770(void)

{
  float fVar1;
  short sVar2;
  int iVar3;
  bool bVar4;
  bool bVar5;
  int *piVar7;
  int iVar8;
  undefined8 uVar6;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined4 *puVar12;
  int *piVar13;
  undefined4 *puVar14;
  longlong lVar15;
  int iVar16;
  longlong lVar17;
  undefined4 local_a0;
  int local_9c;
  undefined4 local_98 [38];
  
  piVar7 = (int *)FUN_82efc8e4();
  func_0x82cebdf8();
  iVar16 = -1;
  bVar4 = false;
  iVar8 = func_0x82b44680(*piVar7);
  if (iVar8 == -1) {
    if (*(int *)(*piVar7 + 0x3a48) != 0) {
      iVar8 = func_0x82ecf7c0();
      if (iVar8 == 0) {
        bVar5 = true;
      }
      else {
        iVar8 = func_0x82322688();
        bVar4 = true;
        bVar5 = true;
        if (*(int *)(iVar8 + 0x18) != 0) {
          iVar16 = -1;
          lVar15 = 0;
          do {
            iVar8 = func_0x82cf2420(piVar7[1],lVar15);
            if (iVar8 != 0) {
              func_0x82cf2068(piVar7[1],lVar15);
            }
            lVar15 = lVar15 + 1;
          } while ((int)lVar15 < 0xb);
          goto LAB_82cef884;
        }
      }
LAB_82cef880:
      bVar4 = bVar5;
      iVar16 = 200;
    }
  }
  else {
    bVar5 = false;
    if (*(int *)(*piVar7 + 0x3a48) != 0) goto LAB_82cef880;
    iVar16 = 500;
    iVar8 = func_0x82ecf7c0();
    if (iVar8 != 0) {
      uVar6 = func_0x82322688();
      iVar8 = func_0x82325740();
      if (iVar8 != 0) {
        func_0x8233c778(uVar6,1);
      }
    }
    iVar8 = func_0x82ecf7c0();
    if (iVar8 == 0) {
      func_0x82eee2f8(1);
      func_0x82eee318(0);
    }
    *(undefined4 *)(*piVar7 + 0x340) = 1;
    *(undefined4 *)(*piVar7 + 0x344) = 1;
    *(undefined4 *)(*piVar7 + 0x348) = 1;
  }
LAB_82cef884:
  if ((DAT_8333a6c4 == 0) && (iVar16 != -1)) {
    iVar8 = func_0x82cef120(piVar7);
    if ((iVar8 == 0) &&
       (((bVar4 && (iVar8 = func_0x82b7baa8(*piVar7,0), iVar8 != 0)) &&
        (iVar8 = func_0x82b44780(*piVar7), iVar8 == 0)))) {
      fVar1 = *(float *)(*piVar7 + 0x3d80);
      if (fVar1 < DAT_833c80d4 * 5.0) {
        *(float *)(*piVar7 + 0x3d80) = DAT_833c80f0 * DAT_8333a044 + fVar1;
        goto LAB_82cef974;
      }
    }
    iVar8 = iVar16;
    if (((iVar16 == 100) || (iVar16 == 300)) && ((3 < DAT_83574900 && (DAT_83574900 < 6)))) {
      iVar8 = 0x2774;
    }
    iVar11 = *piVar7;
    *(int *)(iVar11 + 0x3d10) = iVar8;
    *(undefined4 *)(iVar11 + 0x3d14) = 0;
    *(undefined4 *)(*piVar7 + 0x3d80) = 0;
  }
LAB_82cef974:
  if ((*(int *)(*piVar7 + 0x3d10) != -1) && (iVar16 != 500)) {
    *(undefined4 *)(*piVar7 + 0x340) = 2;
    *(undefined4 *)(*piVar7 + 0x344) = 0;
  }
  if ((piVar7[1] == 0) || (iVar8 = func_0x82cf1ed0(), iVar8 == 0)) {
    iVar8 = DAT_8344ac98;
    if (DAT_8344ac98 != 0) {
      lVar15 = 0;
      iVar16 = 0x17c;
      puVar14 = (undefined4 *)(DAT_8344ac98 + 0x4218);
      piVar13 = (int *)(DAT_8344ac98 + 0x4ed8);
      do {
        iVar11 = (int)lVar15;
        if (((-1 < iVar11) && (iVar11 < 10)) && (iVar3 = *(int *)(iVar16 + *piVar7), iVar3 != 0)) {
          if (*(int *)(*(int *)(iVar3 + 0x6ee4) + 0x334) == 3) {
            uVar6 = func_0x82b9c7e8(iVar3,*(int *)(iVar3 + 0x6ee4) + 0x330);
            iVar9 = func_0x82b97330(iVar3,uVar6);
          }
          else {
            uVar6 = func_0x82b994e8();
            iVar9 = func_0x82b99578(iVar3,uVar6);
          }
          if (iVar9 == 0) {
LAB_82cefae0:
            func_0x82b8c008(iVar8,lVar15);
          }
          else {
            sVar2 = *(short *)(iVar9 + 2);
            if ((sVar2 == 8) || (sVar2 == 9)) {
              iVar10 = func_0x82b9a478(iVar3,0);
              func_0x82b8c178(iVar8,lVar15,iVar10 == 0);
            }
            else if ((sVar2 == 6) || (sVar2 == 7)) {
              iVar10 = func_0x82b9a478(iVar3,0);
              func_0x82b8c0f0(iVar8,lVar15,iVar10 == 0);
            }
            else {
              if (sVar2 != 0xe) goto LAB_82cefae0;
              iVar10 = func_0x82b9a478(iVar3,0);
              func_0x82b8c178(iVar8,lVar15,iVar10 == 0);
            }
          }
          if ((iVar9 != 0) &&
             ((((*(short *)(iVar9 + 2) == 2 || (*(short *)(iVar9 + 2) == 3)) ||
               (*(short *)(iVar9 + 4) == 8)) ||
              ((*(short *)(iVar9 + 8) == 0x1f5 || (*(short *)(iVar9 + 10) == 0x259)))))) {
            func_0x8324bda4(iVar8);
            *(undefined4 *)(iVar8 + 0x1c) = 1;
            *piVar13 = *piVar13 + 1;
            *(undefined4 *)(iVar8 + 0x1c) = 0;
            func_0x8324bdb4(iVar8);
          }
          if (*(int *)(iVar3 + 0x3994) == 0) {
            func_0x8324bda4(iVar8);
            *puVar14 = 0;
            *(undefined4 *)(iVar8 + 0x1c) = 0;
            func_0x8324bdb4(iVar8);
          }
          else if ((iVar9 != 0) &&
                  ((((sVar2 = *(short *)(iVar9 + 6), sVar2 == 0x192 || (sVar2 == 0x19e)) ||
                    (sVar2 == 0x19f)) && (puVar14[-0xe] == 0)))) {
            func_0x8324bda4(iVar8);
            *puVar14 = 1;
            *(undefined4 *)(iVar8 + 0x1c) = 0;
            func_0x8324bdb4(iVar8);
            func_0x82b89ea8(iVar8,lVar15);
            iVar9 = DAT_835329a0;
            if (DAT_835329a0 != 0) {
              puVar12 = local_98;
              local_98[0] = 0;
              lVar17 = 8;
              do {
                puVar12 = puVar12 + 1;
                *puVar12 = 0;
                lVar17 = lVar17 + -1;
              } while (lVar17 != 0);
              local_a0 = 0x31;
              local_9c = iVar11;
              iVar11 = func_0x82b994e8(iVar3,(ulonglong)*(uint *)(iVar3 + 0x6ee4) + 0x330);
              if ((iVar11 != 0) && (*(undefined4 **)(iVar11 + 0x14) != (undefined4 *)0x0)) {
                local_98[0] = **(undefined4 **)(iVar11 + 0x14);
              }
              func_0x82d53c70(iVar9,&local_a0);
            }
          }
        }
        iVar16 = iVar16 + 4;
        lVar15 = lVar15 + 1;
        piVar13 = piVar13 + 0x11;
        puVar14 = puVar14 + 7;
      } while (iVar16 < 0x184);
      func_0x82b8c220(iVar8);
    }
    iVar8 = DAT_8344add0;
    if ((DAT_8344add0 != 0) && (*(undefined4 *)(DAT_8344add0 + 0x8c) = 1, DAT_8344ac98 != 0)) {
      func_0x82b8cc58(DAT_8344ac98,*(undefined4 *)(iVar8 + 0x40));
    }
  }
  FUN_82efc934();
  return;
}

