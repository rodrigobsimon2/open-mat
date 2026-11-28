// rea decompile_all
// name: FUN_827f2b08
// address: 0x827f2b08
// body: available
// range: 0x827f2b08-0x827f2b4b inclusive
// range: 0x827f2b7c-0x827f2f53 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2021ddcb1ba7334a4c95735a2102f992ea40bd6731985c4c3614df5c415f1971
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_parts_probe/seeds.tsv (sha256 bdf4c5a01afd0f0fc05821bc23537849a0aa81536a01066a1cfdb736fe8d7a76: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827f2b08(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  undefined4 *puVar6;
  uint *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  undefined4 local_90;
  undefined4 local_8c;
  undefined1 auStack_80 [128];
  
  iVar3 = FUN_82efc8f0();
  func_0x827f2978();
  iVar9 = *(int *)(iVar3 + 8);
  iVar1 = *(int *)(*(int *)(iVar3 + 4) + 0x34);
  iVar8 = *(int *)(iVar1 + 0xe8);
  switch(iVar9) {
  case 0:
    iVar9 = 0;
    if (0 < *(int *)(iVar3 + 0x708)) {
      iVar10 = 0;
      iVar11 = 0;
      puVar7 = (uint *)(iVar8 + 0x1cc);
      do {
        if ((*puVar7 & 0x4000) == 0) {
          iVar8 = *(int *)(iVar3 + 0x70c);
LAB_827f2cf4:
          puVar6 = (undefined4 *)(iVar10 + iVar8);
          puVar6[6] = 0;
          puVar6[3] = 0;
          puVar6[2] = 1;
          puVar6[5] = 0xffffffff;
          puVar6[4] = 0xffffffff;
          puVar6[1] = 0xffffffff;
          *puVar6 = 0xffffffff;
        }
        else if ((puVar7[1] & 0x1000000) == 0) {
          uVar2 = *puVar7 >> 0xf;
          if (*(uint *)(iVar10 + *(int *)(iVar3 + 0x70c) + 0x10) != uVar2) {
            *(uint *)(iVar10 + *(int *)(iVar3 + 0x70c)) = uVar2;
            puVar6 = (undefined4 *)(iVar10 + *(int *)(iVar3 + 0x70c));
            puVar6[4] = *puVar6;
            piVar4 = (int *)func_0x82801fa8(*(undefined4 *)(*(int *)(iVar3 + 0x710) + iVar11));
            if (piVar4 != (int *)0x0) {
              (**(code **)(*piVar4 + 8))();
            }
            func_0x827a0878(auStack_80,0x20,0xffffffff820f2e88,
                            *(undefined4 *)(iVar10 + *(int *)(iVar3 + 0x70c)));
            iVar5 = func_0x827e2cf8(iVar1,auStack_80,&local_90);
            iVar8 = *(int *)(iVar3 + 0x70c);
            if (iVar5 == 0) goto LAB_827f2cf4;
            *(undefined4 *)(iVar10 + iVar8 + 4) = local_90;
            *(undefined4 *)(iVar10 + *(int *)(iVar3 + 0x70c) + 8) = 0;
            *(undefined4 *)(iVar10 + *(int *)(iVar3 + 0x70c) + 0x14) = local_8c;
            *(undefined4 *)(iVar10 + *(int *)(iVar3 + 0x70c) + 0xc) = 1;
            *(undefined4 *)(iVar10 + *(int *)(iVar3 + 0x70c) + 0x18) = 0;
          }
        }
        else {
          *(undefined4 *)(iVar10 + *(int *)(iVar3 + 0x70c) + 8) = 0;
          *(undefined4 *)(iVar10 + *(int *)(iVar3 + 0x70c) + 0xc) = 1;
          *(undefined4 *)(iVar10 + *(int *)(iVar3 + 0x70c) + 4) = 0xffffffff;
          *(undefined4 *)(iVar10 + *(int *)(iVar3 + 0x70c) + 0x14) = 0xffffffff;
          *(undefined4 *)(iVar10 + *(int *)(iVar3 + 0x70c) + 0x18) = 1;
          *(int *)(iVar10 + *(int *)(iVar3 + 0x70c)) = iVar9;
          puVar6 = (undefined4 *)(iVar10 + *(int *)(iVar3 + 0x70c));
          puVar6[4] = *puVar6;
        }
        iVar9 = iVar9 + 1;
        puVar7 = puVar7 + 0xa5;
        iVar11 = iVar11 + 4;
        iVar10 = iVar10 + 0x1c;
        if (*(int *)(iVar3 + 0x708) <= iVar9) {
          return;
        }
      } while( true );
    }
    break;
  case 1:
  case 9:
  case 0xb:
    if (iVar9 == 1) {
      if ((*(uint *)(iVar8 + 0x356c) & 0x40000000) == 0) {
        return;
      }
      puVar7 = (uint *)(iVar8 + 0x3570);
    }
    else if (iVar9 == 9) {
      if ((*(uint *)(iVar8 + 0x1b94) & 0x40000000) == 0) {
        return;
      }
      puVar7 = (uint *)(iVar8 + 0x1b98);
    }
    else {
      if (iVar9 != 0xb) {
        return;
      }
      if ((*(uint *)(iVar8 + 0x4f44) & 0x40000000) == 0) {
        return;
      }
      puVar7 = (uint *)(iVar8 + 0x4f48);
    }
    if ((puVar7 != (uint *)0x0) && (iVar9 = 0, 0 < *(int *)(iVar3 + 0x708))) {
      iVar11 = 0;
      iVar8 = 0;
      do {
        uVar2 = *puVar7;
        if ((uVar2 & 0x4000) == 0) {
          iVar10 = *(int *)(iVar3 + 0x70c);
LAB_827f2f10:
          puVar6 = (undefined4 *)(iVar11 + iVar10);
          puVar6[6] = 0;
          puVar6[3] = 0;
          puVar6[2] = 1;
          puVar6[5] = 0xffffffff;
          puVar6[4] = 0xffffffff;
          puVar6[1] = 0xffffffff;
          *puVar6 = 0xffffffff;
        }
        else if ((uVar2 & 1) == 0) {
          if (*(uint *)(iVar11 + *(int *)(iVar3 + 0x70c) + 0x10) != uVar2 >> 0xf) {
            *(uint *)(iVar11 + *(int *)(iVar3 + 0x70c)) = uVar2 >> 0xf;
            puVar6 = (undefined4 *)(iVar11 + *(int *)(iVar3 + 0x70c));
            puVar6[4] = *puVar6;
            piVar4 = (int *)func_0x82801fa8(*(undefined4 *)(*(int *)(iVar3 + 0x710) + iVar8));
            if (piVar4 != (int *)0x0) {
              (**(code **)(*piVar4 + 8))();
            }
            func_0x827a0878(auStack_80,0x20,0xffffffff820f2e74,
                            *(undefined4 *)(iVar11 + *(int *)(iVar3 + 0x70c)));
            iVar5 = func_0x827e2cf8(iVar1,auStack_80,&local_90);
            iVar10 = *(int *)(iVar3 + 0x70c);
            if (iVar5 == 0) goto LAB_827f2f10;
            *(undefined4 *)(iVar11 + iVar10 + 4) = local_90;
            *(undefined4 *)(iVar11 + *(int *)(iVar3 + 0x70c) + 8) = 0;
            *(undefined4 *)(iVar11 + *(int *)(iVar3 + 0x70c) + 0x14) = local_8c;
            *(undefined4 *)(iVar11 + *(int *)(iVar3 + 0x70c) + 0xc) = 1;
            *(undefined4 *)(iVar11 + *(int *)(iVar3 + 0x70c) + 0x18) = 0;
          }
        }
        else {
          *(undefined4 *)(iVar11 + *(int *)(iVar3 + 0x70c) + 8) = 0;
          *(undefined4 *)(iVar11 + *(int *)(iVar3 + 0x70c) + 0xc) = 1;
          *(undefined4 *)(iVar11 + *(int *)(iVar3 + 0x70c) + 4) = 0xffffffff;
          *(undefined4 *)(iVar11 + *(int *)(iVar3 + 0x70c) + 0x14) = 0xffffffff;
          *(undefined4 *)(iVar11 + *(int *)(iVar3 + 0x70c) + 0x18) = 1;
          *(int *)(iVar11 + *(int *)(iVar3 + 0x70c)) = iVar9;
          puVar6 = (undefined4 *)(iVar11 + *(int *)(iVar3 + 0x70c));
          puVar6[4] = *puVar6;
        }
        iVar9 = iVar9 + 1;
        puVar7 = puVar7 + 0xa5;
        iVar8 = iVar8 + 4;
        iVar11 = iVar11 + 0x1c;
      } while (iVar9 < *(int *)(iVar3 + 0x708));
    }
  }
  return;
}

