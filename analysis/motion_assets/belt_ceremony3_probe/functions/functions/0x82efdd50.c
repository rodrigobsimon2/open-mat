// rea decompile_all
// name: FUN_82efdd50
// address: 0x82efdd50
// body: available
// range: 0x82efdd50-0x82efe0d3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fe2ba02461b74a62f24140ac6efa9dae9546ff3271985f80a529fdc46f11b1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/belt_ceremony3_probe/seeds.tsv (sha256 0ffff83ca71440801dcb31c7811f6b9fd7430c270f4df386006e64dec8708524: 18 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 17 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82efdd50(undefined4 param_1,undefined4 param_2,uint param_3,code *param_4)

{
  undefined1 uVar1;
  undefined4 *puVar2;
  int iVar3;
  uint uVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  int iVar8;
  undefined4 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  undefined8 uVar13;
  undefined4 local_154 [32];
  undefined4 local_d4 [53];
  
  uVar13 = FUN_82efc8f0();
  puVar10 = (undefined1 *)((ulonglong)uVar13 >> 0x20);
  uVar4 = (uint)uVar13;
  if ((((puVar10 == (undefined1 *)0x0) && (uVar4 != 0)) || (param_3 == 0)) ||
     (param_4 == (code *)0x0)) {
    puVar2 = (undefined4 *)func_0x82f03c60();
    *puVar2 = 0x16;
    FUN_82efe360();
  }
  else if (1 < uVar4) {
    iVar8 = 0;
    puVar9 = local_154;
    puVar2 = local_d4;
    puVar11 = puVar10 + (uVar4 - 1) * param_3;
LAB_82efddc8:
    while( true ) {
      trapWord(6,param_3,0);
      uVar4 = (uint)((int)puVar11 - (int)puVar10) / param_3 + 1;
      if (uVar4 < 9) break;
      puVar5 = puVar10 + (uVar4 >> 1) * param_3;
      iVar3 = (*param_4)(puVar10,puVar5);
      if ((0 < iVar3) && (puVar10 != puVar5)) {
        puVar6 = puVar5;
        uVar4 = param_3;
        do {
          uVar1 = puVar6[(int)puVar10 - (int)puVar5];
          puVar6[(int)puVar10 - (int)puVar5] = *puVar6;
          *puVar6 = uVar1;
          puVar6 = puVar6 + 1;
          uVar4 = uVar4 - 1;
        } while (uVar4 != 0);
      }
      iVar3 = (*param_4)(puVar10,puVar11);
      if ((0 < iVar3) && (puVar10 != puVar11)) {
        puVar6 = puVar11;
        uVar4 = param_3;
        do {
          uVar1 = puVar6[(int)puVar10 - (int)puVar11];
          puVar6[(int)puVar10 - (int)puVar11] = *puVar6;
          *puVar6 = uVar1;
          puVar6 = puVar6 + 1;
          uVar4 = uVar4 - 1;
        } while (uVar4 != 0);
      }
      iVar3 = (*param_4)(puVar5,puVar11);
      puVar6 = puVar11;
      puVar12 = puVar10;
      if ((0 < iVar3) && (puVar5 != puVar11)) {
        puVar7 = puVar11;
        uVar4 = param_3;
        do {
          uVar1 = puVar7[(int)puVar5 - (int)puVar11];
          puVar7[(int)puVar5 - (int)puVar11] = *puVar7;
          *puVar7 = uVar1;
          puVar7 = puVar7 + 1;
          uVar4 = uVar4 - 1;
        } while (uVar4 != 0);
      }
LAB_82efdf5c:
      if (puVar12 < puVar5) {
        do {
          puVar12 = puVar12 + param_3;
          if (puVar5 <= puVar12) goto LAB_82efdf90;
          iVar3 = (*param_4)(puVar12,puVar5);
        } while (iVar3 < 1);
        if (puVar5 <= puVar12) goto LAB_82efdf90;
      }
      else {
LAB_82efdf90:
        do {
          puVar12 = puVar12 + param_3;
          if (puVar11 < puVar12) break;
          iVar3 = (*param_4)(puVar12,puVar5);
        } while (iVar3 < 1);
      }
      do {
        puVar6 = puVar6 + -param_3;
        if (puVar6 <= puVar5) break;
        iVar3 = (*param_4)(puVar6,puVar5);
      } while (0 < iVar3);
      if (puVar12 <= puVar6) {
        if (puVar12 != puVar6) {
          puVar7 = puVar6;
          uVar4 = param_3;
          do {
            uVar1 = puVar7[(int)puVar12 - (int)puVar6];
            puVar7[(int)puVar12 - (int)puVar6] = *puVar7;
            *puVar7 = uVar1;
            puVar7 = puVar7 + 1;
            uVar4 = uVar4 - 1;
          } while (uVar4 != 0);
        }
        if (puVar5 == puVar6) {
          puVar5 = puVar12;
        }
        goto LAB_82efdf5c;
      }
      puVar6 = puVar6 + param_3;
      if (puVar5 < puVar6) {
        do {
          puVar6 = puVar6 + -param_3;
          if (puVar6 <= puVar5) goto LAB_82efe050;
          iVar3 = (*param_4)(puVar6,puVar5);
        } while (iVar3 == 0);
        if (puVar6 <= puVar5) goto LAB_82efe050;
      }
      else {
LAB_82efe050:
        do {
          puVar6 = puVar6 + -param_3;
          if (puVar6 <= puVar10) break;
          iVar3 = (*param_4)(puVar6,puVar5);
        } while (iVar3 == 0);
      }
      if ((int)puVar6 - (int)puVar10 < (int)puVar11 - (int)puVar12) goto LAB_82efe0b0;
      if (puVar10 < puVar6) {
        puVar2[1] = puVar10;
        iVar8 = iVar8 + 1;
        puVar9[1] = puVar6;
        puVar2 = puVar2 + 1;
        puVar9 = puVar9 + 1;
      }
      puVar10 = puVar12;
      if (puVar11 <= puVar12) goto LAB_82efde60;
    }
    for (; puVar6 = puVar10, puVar5 = puVar10, puVar10 < puVar11; puVar11 = puVar11 + -param_3) {
      while (puVar5 = puVar5 + param_3, puVar5 <= puVar11) {
        iVar3 = (*param_4)(puVar5,puVar6);
        if (0 < iVar3) {
          puVar6 = puVar5;
        }
      }
      if (puVar6 != puVar11) {
        puVar5 = puVar11;
        uVar4 = param_3;
        do {
          uVar1 = puVar5[(int)puVar6 - (int)puVar11];
          puVar5[(int)puVar6 - (int)puVar11] = *puVar5;
          *puVar5 = uVar1;
          puVar5 = puVar5 + 1;
          uVar4 = uVar4 - 1;
        } while (uVar4 != 0);
      }
    }
    goto LAB_82efde60;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
LAB_82efe0b0:
  if (puVar12 < puVar11) {
    puVar2 = puVar2 + 1;
    *puVar2 = puVar12;
    iVar8 = iVar8 + 1;
    puVar9 = puVar9 + 1;
    *puVar9 = puVar11;
  }
  puVar11 = puVar6;
  if (puVar6 <= puVar10) {
LAB_82efde60:
    iVar8 = iVar8 + -1;
    if (iVar8 < 0) {
      halt_baddata();
    }
    puVar10 = (undefined1 *)*puVar2;
    puVar11 = (undefined1 *)*puVar9;
    puVar9 = puVar9 + -1;
    puVar2 = puVar2 + -1;
  }
  goto LAB_82efddc8;
}

