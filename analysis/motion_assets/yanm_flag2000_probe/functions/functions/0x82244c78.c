// rea decompile_all
// name: FUN_82244c78
// address: 0x82244c78
// body: available
// range: 0x82244c78-0x82244f53 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 2d308e1c7b56ac4cd27de0408ed53b2f7c84a133ae45e7aa769dbfd9dfac6433
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/yanm_flag2000_probe/seeds.tsv (sha256 0f90c465ee22712ed1375465c4efe5d4bab174a8d256d89a089395583f1abce3: 7 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 6 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82244c78(undefined8 param_1,undefined8 param_2,short *param_3,undefined8 param_4,
                 ulonglong param_5)

{
  float fVar1;
  uint uVar2;
  uint *puVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  int iVar7;
  undefined8 *puVar8;
  longlong lVar9;
  longlong lVar10;
  ulonglong uVar11;
  longlong lVar12;
  longlong lVar13;
  ulonglong uVar14;
  double dVar15;
  short sStack_2a;
  
  iVar7 = FUN_82efc90c();
  uVar11 = (ulonglong)*param_3;
  uVar14 = 0;
  puVar3 = (uint *)param_4;
  uVar2 = puVar3[1];
  lVar13 = 0;
  fVar4 = (float)(longlong)param_3[1];
  if ((ulonglong)*(uint *)(iVar7 + 0x5c) == 0) {
    lVar13 = (ulonglong)*(uint *)(iVar7 + 100) + (param_5 & 0x7ffffff) * 0x20;
  }
  else {
    uVar14 = (param_5 & 0x3ffffff) * 0x40 + (ulonglong)*(uint *)(iVar7 + 0x5c);
  }
  fVar1 = *(float *)(iVar7 + 0x30);
  lVar9 = (uVar11 & 0x1fffffff) * 8;
  puVar8 = (undefined8 *)param_2;
  if (fVar1 < fVar4) {
    lVar12 = lVar9 + (ulonglong)*puVar3;
    if (*param_3 != 0) {
      do {
        uVar11 = uVar11 - 1;
        if ((longlong)uVar11 < 0) {
          return;
        }
        lVar9 = lVar12 + -8;
        fVar5 = (float)*(ushort *)((int)lVar12 + 6);
        fVar4 = fVar4 - fVar5;
        if (fVar4 <= fVar1) {
          dVar15 = (double)((fVar1 - fVar4) / fVar5);
          if ((int)*param_3 == (int)uVar11) goto LAB_82244dbc;
          sStack_2a = (short)(int)fVar4;
          goto LAB_82244eb4;
        }
        lVar12 = lVar9;
      } while ((int)uVar11 != 0);
      if (*param_3 != 0) {
        sStack_2a = (short)(int)fVar4;
        *param_3 = 0;
        param_3[1] = sStack_2a;
        if ((uVar14 & 0xffffffff) == 0) {
LAB_82244f30:
          func_0x8223ee48(lVar13,lVar9);
          goto LAB_82244f38;
        }
        func_0x8223ee48(uVar14 + 0x20,lVar9);
      }
    }
  }
  else {
    lVar12 = uVar11 + 1;
    lVar9 = lVar9 + (ulonglong)*puVar3;
    if ((uint)lVar12 != uVar2) {
      if ((int)uVar2 <= (int)(uint)lVar12) {
        return;
      }
      lVar10 = uVar11 + 2;
      do {
        lVar9 = lVar9 + 8;
        fVar6 = (float)*(ushort *)((int)lVar9 + 6);
        fVar5 = fVar6 + fVar4;
        if (fVar1 <= fVar5) {
          uVar11 = lVar12 - 1;
          dVar15 = (double)((fVar1 - fVar4) / fVar6);
          if ((int)*param_3 == (int)uVar11) goto LAB_82244dbc;
          sStack_2a = (short)(int)fVar4;
LAB_82244eb4:
          param_3[1] = sStack_2a;
          *param_3 = (short)uVar11;
          if ((uVar14 & 0xffffffff) == 0) {
            FUN_822442c0();
          }
          else {
            FUN_82243890(iVar7,param_4,(short)uVar11,uVar14);
LAB_82244dbc:
            if ((uVar14 & 0xffffffff) != 0) {
              func_0x827a44d0(dVar15,param_2,uVar14,uVar14 + 0x20,uVar14 + 0x30,uVar14 + 0x10);
              return;
            }
          }
          func_0x827a4488(dVar15,param_2,lVar13,lVar13 + 0x10);
          return;
        }
        if ((uint)lVar10 == uVar2) {
          if ((int)*param_3 == (int)lVar12) break;
          sStack_2a = (short)(int)fVar5;
          *param_3 = (short)lVar12;
          param_3[1] = sStack_2a;
          if ((uVar14 & 0xffffffff) == 0) goto LAB_82244f30;
          func_0x8223ee48(uVar14 + 0x20,lVar9);
          break;
        }
        lVar12 = lVar12 + 1;
        lVar10 = lVar10 + 1;
        fVar4 = fVar5;
        if ((int)uVar2 <= (int)lVar12) {
          return;
        }
      } while( true );
    }
  }
  if ((uVar14 & 0xffffffff) != 0) {
    *puVar8 = *(undefined8 *)((int)uVar14 + 0x20);
    puVar8[1] = *(undefined8 *)((int)uVar14 + 0x28);
    return;
  }
LAB_82244f38:
  *puVar8 = *(undefined8 *)lVar13;
  puVar8[1] = ((undefined8 *)lVar13)[1];
  return;
}

