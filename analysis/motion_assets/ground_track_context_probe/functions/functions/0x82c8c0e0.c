// rea decompile_all
// name: FUN_82c8c0e0
// address: 0x82c8c0e0
// body: available
// range: 0x82c8c0e0-0x82c8c647 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 55b13a24a84821d22f5db527c11e05cd6f3d625450028d76530897ce56515bba
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_track_context_probe/seeds.tsv (sha256 27ed2b4bac2d51cdeb7d3f7e745eb789b4cea4fba82b09f02b30b6027ec6fb7f: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c8c0e0(undefined8 param_1,ulonglong param_2,undefined8 param_3)

{
  short sVar1;
  short sVar2;
  int iVar4;
  undefined8 uVar3;
  int iVar5;
  int iVar6;
  undefined1 *puVar7;
  int iVar8;
  longlong lVar9;
  uint uVar10;
  double dVar11;
  double extraout_f1;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  undefined1 local_70 [8];
  undefined1 local_68 [4];
  undefined4 local_64 [25];
  
  FUN_82efc904();
  iVar4 = FUN_82efd1b0();
  iVar8 = (int)param_2;
  lVar9 = param_2 + 0x380;
  dVar13 = extraout_f1;
  if (*(int *)(iVar8 + 900) == 3) {
    uVar3 = func_0x82b9c7e8(iVar4,lVar9);
    iVar5 = func_0x82b97330(iVar4,uVar3);
  }
  else {
    uVar3 = func_0x82b994e8();
    iVar5 = func_0x82b99578(iVar4,uVar3);
  }
  iVar6 = func_0x82b6dfa8();
  if (((iVar6 == 0) &&
      (((iVar5 == 0 ||
        ((((*(short *)(iVar5 + 10) != 0x25e && (*(short *)(iVar5 + 10) != 0x26e)) &&
          (sVar1 = *(short *)(iVar5 + 8), sVar1 != 0x203)) &&
         (((sVar1 != 0x204 && (sVar1 != 0x201)) && ((sVar1 != 0x209 && (sVar1 != 0x202)))))))) &&
       (iVar6 = func_0x82b95fa0(iVar5), iVar6 == 0)))) &&
     ((iVar5 == 0 ||
      (((sVar1 = *(short *)(iVar5 + 4), sVar1 != 3 || (*(short *)(iVar5 + 6) == 0x12)) &&
       (((sVar2 = *(short *)(iVar5 + 8), sVar2 != 0x1fe &&
         (((((sVar1 != 4 && (sVar1 != 0x195)) && (*(short *)(iVar5 + 10) != 0x25f)) &&
           ((*(short *)(iVar5 + 10) != 0x26b && (sVar2 != 0x206)))) && (sVar2 != 0x201)))) &&
        (((sVar2 != 0x209 && (sVar2 != 0x202)) && (sVar2 != 0x203)))))))))) goto LAB_82c8c634;
  func_0x82b9cb50(&stack0x00000000 + -100,iVar4,lVar9,&stack0x00000000 + -0x68,0);
  uVar10 = 0;
  dVar15 = 0.0;
  dVar16 = dVar15;
  iVar6 = func_0x82b9c7e8(iVar4,lVar9);
  if (iVar6 != 0) {
    if (*(int *)(iVar6 + 8) == 1) {
      if (*(byte *)(iVar6 + 0x8b) != 0) {
        dVar16 = (double)((float)*(byte *)(iVar6 + 0x8b) * 0.01);
      }
      uVar10 = *(uint *)(iVar6 + 0x90) & 0x1f;
    }
    else if ((*(int *)(iVar6 + 8) == 2) && (*(byte *)(iVar6 + 0x5f) != 0)) {
      dVar16 = (double)((float)*(byte *)(iVar6 + 0x5f) * 0.01);
    }
  }
  dVar14 = 1.0;
  dVar12 = dVar14;
  if (dVar15 < dVar16) {
    if (*(int *)(iVar4 + 0x39d0) == 1) {
      func_0x82ee5d48(9);
      uVar10 = 0;
      puVar7 = &stack0x00000000 + -0x70;
    }
    else {
      puVar7 = (undefined1 *)(iVar4 + 0xdb0);
    }
    dVar12 = (double)func_0x82ede138(puVar7,iVar4,uVar10);
    dVar12 = (double)(float)(dVar12 * dVar16);
  }
  if (((param_2 & 0xffffffff) == (ulonglong)*(uint *)(iVar4 + 0x6ee4)) &&
     (iVar6 = (**(code **)(**(int **)(iVar8 + 0x278) + 0x18))
                        (*(int **)(iVar8 + 0x278),local_64[0],0), 1 < iVar6)) {
    dVar12 = dVar14;
  }
  dVar16 = 0.800000011920929;
  dVar17 = 0.20000000298023224;
  if ((param_2 & 0xffffffff) == (ulonglong)*(uint *)(iVar4 + 0x6ee4)) {
    dVar11 = dVar15;
    if (dVar15 < (double)*(float *)(iVar4 + 0xf10)) {
      dVar11 = (double)(float)((double)*(float *)(iVar4 + 0xf20) / (double)*(float *)(iVar4 + 0xf10)
                              );
    }
    if (*(int *)(iVar4 + 0xfc8) == 0) {
      if (*(int *)(iVar4 + 0x2c8c) == 0) {
        if ((*(int *)(iVar4 + 0x2c90) != 0) || (dVar11 < 0.20000000298023224)) {
          if (*(int *)(iVar4 + 0x2c90) != 0) goto LAB_82c8c3f4;
          goto LAB_82c8c444;
        }
      }
      else {
LAB_82c8c3f4:
        iVar6 = func_0x82b95cf8(iVar5);
        if ((iVar6 == 0) &&
           ((iVar5 == 0 ||
            ((((sVar1 = *(short *)(iVar5 + 2), sVar1 != 2 && (sVar1 != 6)) && (sVar1 != 7)) &&
             (((sVar1 != 8 && (sVar1 != 9)) && (sVar1 != 0xe)))))))) {
LAB_82c8c444:
          if (((*(int *)(iVar4 + 0x6c38) == 0) && (*(int *)(iVar8 + 0xbcc) == 0)) &&
             ((iVar6 = func_0x82b6dfa8(iVar5), iVar6 != 0 ||
              (((iVar5 != 0 &&
                (((((((sVar1 = *(short *)(iVar5 + 4), sVar1 == 0x17 || (sVar1 == 0x22)) ||
                     (sVar2 = *(short *)(iVar5 + 10), sVar2 == 0x25f)) ||
                    ((sVar2 == 0x26b || (sVar1 == 0xd)))) ||
                   ((sVar2 == 0x1fb || ((sVar1 == 4 || (sVar1 == 0x195)))))) ||
                  ((sVar1 == 3 && (*(short *)(iVar5 + 6) != 0x12)))) ||
                 (*(short *)(iVar5 + 8) == 0x1fe)))) ||
               (((iVar6 = func_0x82b95fa0(iVar5), iVar6 != 0 ||
                 (iVar6 = func_0x82b95fa0(iVar5), iVar6 != 0)) ||
                (iVar6 = func_0x82b95f50(iVar5), iVar6 != 0)))))))) {
            dVar12 = (double)(float)(dVar12 * dVar16);
          }
        }
      }
    }
  }
  if (((((*(int *)(iVar8 + 0x4c4) == 10) && (*(int *)(iVar4 + 0xfc8) == 0)) && (iVar5 != 0)) &&
      (((sVar1 = *(short *)(iVar5 + 2), sVar1 == 6 || (sVar1 == 7)) ||
       ((sVar1 == 8 || ((sVar1 == 9 || (sVar1 == 0xe)))))))) &&
     (iVar8 = func_0x82b6dfa8(iVar5), iVar8 != 0)) {
    dVar11 = dVar15;
    if (dVar15 < (double)*(float *)(iVar4 + 0xf10)) {
      dVar11 = (double)(float)((double)*(float *)(iVar4 + 0xf20) / (double)*(float *)(iVar4 + 0xf10)
                              );
    }
    if (((*(int *)(iVar4 + 0x2c8c) != 0) || (*(int *)(iVar4 + 0x2c90) != 0)) || (dVar11 < dVar17)) {
      dVar12 = (double)(float)(dVar12 * dVar16);
    }
  }
  iVar8 = func_0x82c5d858(iVar4,param_3);
  if (((iVar8 != 0) && (dVar15 <= (double)*(ushort *)(iVar8 + 2))) && (dVar15 < dVar12)) {
    dVar14 = (double)(float)((double)(float)((double)*(ushort *)(iVar8 + 2) - dVar13) - dVar14);
    dVar16 = (double)func_0x82f000a0((double)(float)(dVar14 / dVar12));
    dVar13 = (double)(float)((double)(float)(dVar14 - (double)(float)((double)(float)dVar16 * dVar12
                                                                     )) + dVar13);
    if (dVar14 != (double)(float)((double)(float)dVar16 * dVar12)) {
      dVar13 = (double)(float)(dVar13 + 9.999999747378752e-05);
    }
    if (dVar13 < dVar15) {
      dVar13 = dVar15;
    }
  }
LAB_82c8c634:
  FUN_82efd1fc(dVar13);
  return;
}

