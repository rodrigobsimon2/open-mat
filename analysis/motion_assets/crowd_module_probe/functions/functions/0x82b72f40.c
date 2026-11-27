// rea decompile_all
// name: FUN_82b72f40
// address: 0x82b72f40
// body: available
// range: 0x82b72f40-0x82b7346f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: db0aacc0c603960171c2cf5eccf6d86e8792bc24c96c37a786184ee0ef118010
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_module_probe/seeds.tsv (sha256 9a13e991fa5dac8a18732877b87430cc8302aff40b371f01482f8bfa127b0a47: 94 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 93 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b72f40(void)

{
  int iVar2;
  undefined8 uVar1;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  int iVar7;
  undefined4 *puVar8;
  int iVar9;
  code *pcVar10;
  double dVar11;
  undefined4 local_290;
  int local_28c;
  float local_288;
  float local_284;
  undefined4 local_280;
  undefined4 local_27c;
  undefined4 local_278;
  undefined4 local_274;
  undefined4 local_270;
  undefined4 local_26c;
  undefined4 local_268;
  undefined4 local_264;
  undefined4 local_260;
  undefined1 auStack_25c [64];
  undefined4 local_21c;
  undefined1 auStack_218 [72];
  undefined4 local_1d0;
  undefined4 local_1cc;
  float local_1c8;
  float local_1c4;
  undefined4 local_1c0;
  undefined4 local_1bc;
  undefined4 local_1b8;
  undefined4 local_1b4;
  undefined4 local_1b0;
  undefined4 local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined1 auStack_19c [64];
  undefined4 local_15c;
  undefined1 auStack_158 [72];
  undefined1 auStack_110 [4];
  int local_10c;
  undefined4 local_108;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f4;
  undefined4 local_e0;
  
  iVar2 = FUN_82efc8f4();
  uVar1 = func_0x8279c6c8();
  func_0x8279d358(0x11);
  func_0x8274bfc8(auStack_110);
  local_f4 = 0;
  local_100 = 1;
  dVar11 = 1.0;
  local_108 = 0x3f800000;
  iVar7 = 0;
  local_e0 = 0;
  puVar8 = (undefined4 *)(iVar2 + 0x364f8);
  local_fc = 2;
  puVar6 = (undefined4 *)(iVar2 + 0x36550);
  do {
    iVar9 = 0;
    iVar4 = *(int *)(*(int *)(iVar2 + 4) + 0x70);
    if (0 < iVar4) {
      iVar5 = 0;
      do {
        if (*(int *)(*(int *)(*(int *)(iVar2 + 4) + 0x74) + iVar5) == iVar7) {
          if (-1 < iVar9) {
            local_10c = puVar6[-1] + 1;
            iVar4 = func_0x8279d3b0();
            if (iVar4 == 0) {
              iVar4 = func_0x8279dd90(0x54,1);
            }
            else {
              iVar4 = func_0x8279cf88(0x540);
            }
            if (iVar4 == 0) {
              piVar3 = (int *)0x0;
            }
            else {
              piVar3 = (int *)func_0x82d5c2b8();
            }
            puVar8[-0x14] = piVar3;
            iVar9 = iVar9 * 4;
            iVar4 = *(int *)(*(int *)(*(int *)(iVar2 + 4) + 0x78) + iVar9);
            if (iVar4 != 0) {
              (**(code **)(*piVar3 + 0x38))(piVar3,iVar4,auStack_110);
              (**(code **)(*(int *)puVar8[-0x14] + 0x8c))
                        ((int *)puVar8[-0x14],
                         *(undefined4 *)(*(int *)(*(int *)(iVar2 + 4) + 0x80) + iVar9));
              (**(code **)(*(int *)puVar8[-0x14] + 0x90))((int *)puVar8[-0x14],0);
            }
            local_10c = *puVar6;
            iVar4 = func_0x8279d3b0();
            if (iVar4 == 0) {
              iVar4 = func_0x8279dd90(0x54,1);
            }
            else {
              iVar4 = func_0x8279cf88(0x540);
            }
            if (iVar4 == 0) {
              piVar3 = (int *)0x0;
            }
            else {
              piVar3 = (int *)func_0x82d5c2b8();
            }
            *puVar8 = piVar3;
            iVar4 = *(int *)(*(int *)(*(int *)(iVar2 + 4) + 0x7c) + iVar9);
            if (iVar4 == 0) {
              pcVar10 = *(code **)(*piVar3 + 0x38);
              iVar4 = *(int *)(*(int *)(*(int *)(iVar2 + 4) + 0x78) + iVar9);
            }
            else {
              pcVar10 = *(code **)(*piVar3 + 0x38);
            }
            (*pcVar10)(piVar3,iVar4,auStack_110);
            (**(code **)(*(int *)*puVar8 + 0x8c))
                      ((int *)*puVar8,*(undefined4 *)(*(int *)(*(int *)(iVar2 + 4) + 0x80) + iVar9))
            ;
            (**(code **)(*(int *)*puVar8 + 0x90))((int *)*puVar8,0);
          }
          break;
        }
        iVar9 = iVar9 + 1;
        iVar5 = iVar5 + 4;
      } while (iVar9 < iVar4);
    }
    iVar7 = iVar7 + 1;
    puVar8 = puVar8 + 1;
    puVar6 = puVar6 + 3;
  } while (iVar7 < 0x14);
  func_0x827845f8(auStack_158);
  local_1c4 = (float)dVar11;
  local_1d0 = 0;
  local_1cc = 0;
  local_1b8 = 1;
  local_1b0 = 0;
  local_1ac = 0;
  local_1a4 = 0;
  local_1a8 = 0;
  local_15c = 1;
  FUN_82efca20(auStack_19c,0xffffffffffffffff,0x40);
  local_1c8 = (float)dVar11;
  local_1c0 = 1;
  local_1b4 = 0;
  iVar7 = 0;
  local_1a0 = 0;
  puVar8 = (undefined4 *)(iVar2 + 0x3663c);
  local_1bc = 2;
  puVar6 = (undefined4 *)(iVar2 + 0x366e0);
  do {
    iVar9 = 0;
    iVar4 = *(int *)(*(int *)(iVar2 + 4) + 0x60);
    if (0 < iVar4) {
      iVar5 = 0;
      do {
        if (*(int *)(*(int *)(*(int *)(iVar2 + 4) + 100) + iVar5) == iVar7) {
          if (-1 < iVar9) {
            local_1cc = *puVar6;
            iVar4 = func_0x8279d3b0();
            if (iVar4 == 0) {
              iVar4 = func_0x8279dd90(0x54,1);
            }
            else {
              iVar4 = func_0x8279cf88(0x540);
            }
            if (iVar4 == 0) {
              piVar3 = (int *)0x0;
            }
            else {
              piVar3 = (int *)func_0x82d5c2b8();
            }
            *puVar8 = piVar3;
            (**(code **)(*piVar3 + 0xb0))(piVar3,1);
            (**(code **)(*(int *)*puVar8 + 0x38))
                      ((int *)*puVar8,
                       *(undefined4 *)(*(int *)(*(int *)(iVar2 + 4) + 0x68) + iVar9 * 4),&local_1d0)
            ;
            (**(code **)(*(int *)*puVar8 + 0x8c))
                      ((int *)*puVar8,
                       *(undefined4 *)(*(int *)(*(int *)(iVar2 + 4) + 0x6c) + iVar9 * 4));
            (**(code **)(*(int *)*puVar8 + 0x90))((int *)*puVar8,0);
          }
          break;
        }
        iVar9 = iVar9 + 1;
        iVar5 = iVar5 + 4;
      } while (iVar9 < iVar4);
    }
    iVar7 = iVar7 + 1;
    puVar8 = puVar8 + 1;
    puVar6 = puVar6 + 3;
  } while (iVar7 < 0x14);
  func_0x827845f8(auStack_218);
  local_284 = (float)dVar11;
  local_290 = 0;
  local_278 = 1;
  local_270 = 0;
  local_26c = 0;
  local_264 = 0;
  local_268 = 0;
  local_21c = 1;
  FUN_82efca20(auStack_25c,0xffffffffffffffff,0x40);
  local_288 = (float)dVar11;
  local_280 = 1;
  iVar7 = 0;
  local_274 = 0;
  piVar3 = (int *)(iVar2 + 0x367d0);
  local_28c = 4;
  local_260 = 0;
  local_27c = 2;
  do {
    iVar9 = 0;
    iVar4 = *(int *)(*(int *)(iVar2 + 4) + 0x70);
    if (0 < iVar4) {
      iVar5 = 0;
      do {
        if (*(int *)(*(int *)(*(int *)(iVar2 + 4) + 0x74) + iVar5) == iVar7) {
          if (-1 < iVar9) {
            if (*piVar3 == 0) {
              iVar4 = func_0x8279d3b0();
              if (iVar4 == 0) {
                iVar4 = func_0x8279dd90(0x54,1);
              }
              else {
                iVar4 = func_0x8279cf88(0x540);
              }
              if (iVar4 == 0) {
                iVar4 = 0;
              }
              else {
                iVar4 = func_0x82d5c2b8();
              }
              *piVar3 = iVar4;
            }
            if (0 < local_28c) {
              (**(code **)(*(int *)*piVar3 + 0x38))
                        ((int *)*piVar3,
                         *(undefined4 *)(*(int *)(*(int *)(iVar2 + 4) + 0x78) + iVar9 * 4),
                         &local_290);
              (**(code **)(*(int *)*piVar3 + 0x8c))
                        ((int *)*piVar3,
                         *(undefined4 *)(*(int *)(*(int *)(iVar2 + 4) + 0x80) + iVar9 * 4));
              (**(code **)(*(int *)*piVar3 + 0x90))((int *)*piVar3,0);
            }
          }
          break;
        }
        iVar9 = iVar9 + 1;
        iVar5 = iVar5 + 4;
      } while (iVar9 < iVar4);
    }
    iVar7 = iVar7 + 1;
    piVar3 = piVar3 + 1;
    if (0x13 < iVar7) {
      if (*(int *)(iVar2 + 4) != 0) {
        func_0x82cc7d20();
        func_0x82cc7d80(*(undefined4 *)(iVar2 + 4));
      }
      func_0x8279d358(uVar1);
      return;
    }
  } while( true );
}

