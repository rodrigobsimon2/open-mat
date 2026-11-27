// rea decompile_all
// name: FUN_822455d8
// address: 0x822455d8
// body: available
// range: 0x822455d8-0x822458cb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1fa1a38c80a3d18536f8533336437033db75e85b95a4f69ad0b18d9d66572a27
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_822455d8(undefined8 param_1,undefined8 param_2,short *param_3,undefined8 param_4,
                 ulonglong param_5)

{
  double dVar1;
  uint uVar2;
  uint *puVar3;
  int iVar4;
  undefined8 *puVar6;
  longlong lVar5;
  longlong lVar7;
  longlong lVar8;
  ulonglong uVar9;
  longlong lVar10;
  ulonglong uVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  short sStack_2a;
  
  iVar4 = FUN_82efc90c();
  uVar9 = (ulonglong)*param_3;
  uVar11 = 0;
  puVar3 = (uint *)param_4;
  uVar2 = puVar3[1];
  lVar10 = 0;
  dVar12 = (double)(longlong)param_3[1];
  if ((ulonglong)*(uint *)(iVar4 + 0x5c) == 0) {
    lVar10 = (ulonglong)*(uint *)(iVar4 + 100) + (param_5 & 0x7ffffff) * 0x20;
  }
  else {
    uVar11 = (param_5 & 0x3ffffff) * 0x40 + (ulonglong)*(uint *)(iVar4 + 0x5c);
  }
  dVar15 = (double)*(float *)(iVar4 + 0x30);
  puVar6 = (undefined8 *)param_2;
  if (dVar15 < dVar12) {
    lVar7 = (uVar9 + (uVar9 & 0x3fffffff) * 4 & 0x3fffffff) * 4 + (ulonglong)*puVar3;
    if (*param_3 != 0) {
      do {
        lVar5 = lVar7;
        uVar9 = uVar9 - 1;
        if ((longlong)uVar9 < 0) {
          return;
        }
        dVar1 = dVar12 - (double)(longlong)*(short *)lVar5;
        dVar12 = (double)(float)dVar1;
        if (dVar12 <= dVar15) {
          dVar15 = (double)(float)((double)(float)(dVar15 - dVar12) /
                                  (double)(longlong)*(short *)lVar5);
          if ((int)*param_3 == (int)uVar9) goto LAB_82245728;
          sStack_2a = (short)(int)dVar1;
          goto LAB_8224582c;
        }
        lVar7 = lVar5 + -0x14;
      } while ((int)uVar9 != 0);
      if (*param_3 != 0) {
        sStack_2a = (short)(int)dVar1;
        *param_3 = 0;
        param_3[1] = sStack_2a;
        lVar5 = lVar5 + -0x12;
        if ((uVar11 & 0xffffffff) == 0) {
LAB_822458a8:
          func_0x8223ee48(lVar10,lVar5);
          goto LAB_822458b0;
        }
        func_0x8223ee48(uVar11 + 0x20,lVar5);
      }
    }
  }
  else {
    lVar7 = uVar9 + 1;
    if ((uint)lVar7 != uVar2) {
      if ((int)uVar2 <= (int)(uint)lVar7) {
        return;
      }
      lVar8 = uVar9 + 2;
      lVar5 = (uVar9 + (uVar9 & 0x3fffffff) * 4 & 0x3fffffff) * 4 + (ulonglong)*puVar3;
      do {
        dVar14 = (double)(longlong)*(short *)(lVar5 + 0x14);
        dVar1 = dVar14 + dVar12;
        dVar13 = (double)(float)dVar1;
        if (dVar15 <= dVar13) {
          uVar9 = lVar7 - 1;
          dVar15 = (double)(float)((double)(float)(dVar15 - dVar12) / dVar14);
          if ((int)*param_3 == (int)uVar9) goto LAB_82245728;
          sStack_2a = (short)(int)dVar12;
LAB_8224582c:
          param_3[1] = sStack_2a;
          *param_3 = (short)uVar9;
          if ((uVar11 & 0xffffffff) == 0) {
            func_0x822443f8();
          }
          else {
            func_0x82244028(iVar4,param_4,(short)uVar9,uVar11);
LAB_82245728:
            if ((uVar11 & 0xffffffff) != 0) {
              func_0x827a44d0(dVar15,param_2,uVar11,uVar11 + 0x20,uVar11 + 0x30,uVar11 + 0x10);
              return;
            }
          }
          func_0x827a4488(dVar15,param_2,lVar10,lVar10 + 0x10);
          return;
        }
        if ((uint)lVar8 == uVar2) {
          if ((int)*param_3 == (int)lVar7) break;
          *param_3 = (short)lVar7;
          lVar5 = lVar5 + 0x16;
          sStack_2a = (short)(int)dVar1;
          param_3[1] = sStack_2a;
          if ((uVar11 & 0xffffffff) == 0) goto LAB_822458a8;
          func_0x8223ee48(uVar11 + 0x20,lVar5);
          break;
        }
        lVar7 = lVar7 + 1;
        lVar8 = lVar8 + 1;
        dVar12 = dVar13;
        lVar5 = lVar5 + 0x14;
        if ((int)uVar2 <= (int)lVar7) {
          return;
        }
      } while( true );
    }
  }
  if ((uVar11 & 0xffffffff) != 0) {
    *puVar6 = *(undefined8 *)((int)uVar11 + 0x20);
    puVar6[1] = *(undefined8 *)((int)uVar11 + 0x28);
    return;
  }
LAB_822458b0:
  *puVar6 = *(undefined8 *)lVar10;
  puVar6[1] = ((undefined8 *)lVar10)[1];
  return;
}

