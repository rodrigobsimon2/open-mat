// rea decompile_all
// name: FUN_82244f58
// address: 0x82244f58
// body: available
// range: 0x82244f58-0x82245297 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 77fa4e92cdb1c2e9e33cff14d99b878fe5a35717cfa72bf5a8e25cc8518516e2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_yanm_probe/seeds.tsv (sha256 086f1654ff798ccf01f417884ca15830f9df7b034d4cfb566641a87bbe79c1a9: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82244f58(int param_1,undefined8 *param_2,short *param_3,uint *param_4,int param_5)

{
  float fVar1;
  uint uVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  longlong lVar6;
  longlong lVar7;
  ulonglong uVar8;
  longlong lVar9;
  short sVar10;
  int iVar11;
  double dVar12;
  short sStack_6a;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  
  uVar8 = (ulonglong)*param_3;
  iVar11 = 0;
  uVar2 = param_4[1];
  fVar3 = (float)(longlong)param_3[1];
  if (*(int *)(param_1 + 0x60) != 0) {
    iVar11 = param_5 * 0x40 + *(int *)(param_1 + 0x60);
  }
  fVar1 = *(float *)(param_1 + 0x30);
  if (fVar1 < fVar3) {
    lVar7 = (uVar8 & 0x3fffffff) * 4 + (ulonglong)*param_4;
    lVar9 = lVar7;
    if (*param_3 == 0) {
      if (iVar11 != 0) {
        *param_2 = *(undefined8 *)(iVar11 + 0x20);
        param_2[1] = *(undefined8 *)(iVar11 + 0x28);
        return;
      }
    }
    else {
      do {
        uVar8 = uVar8 - 1;
        if ((longlong)uVar8 < 0) {
          return;
        }
        lVar7 = lVar9 + -4;
        fVar4 = (float)*(byte *)((int)lVar9 + 3);
        fVar3 = fVar3 - fVar4;
        if (fVar3 <= fVar1) {
          *param_3 = (short)uVar8;
          dVar12 = (double)((fVar1 - fVar3) / fVar4);
          sStack_6a = (short)(int)fVar3;
          param_3[1] = sStack_6a;
          if (iVar11 == 0) {
            local_40 = 0;
            local_3c = 0;
            local_38 = 0;
            local_34 = 0x3f800000;
            local_30 = 0;
            local_2c = 0;
            local_28 = 0;
            local_24 = 0x3f800000;
            func_0x82244328(param_1,param_4,(short)uVar8,&local_40);
            func_0x827a4488(dVar12,param_2,&local_40,&local_30);
            return;
          }
          goto LAB_82245080;
        }
        lVar9 = lVar7;
      } while ((int)uVar8 != 0);
      *param_3 = 0;
      sStack_6a = (short)(int)fVar3;
      param_3[1] = sStack_6a;
      if (iVar11 != 0) {
        func_0x8223eec8((undefined8 *)(iVar11 + 0x20),lVar7);
        *param_2 = *(undefined8 *)(iVar11 + 0x20);
        param_2[1] = *(undefined8 *)(iVar11 + 0x28);
        return;
      }
    }
  }
  else {
    lVar9 = uVar8 + 1;
    lVar7 = (uVar8 & 0x3fffffff) * 4 + (ulonglong)*param_4;
    if ((uint)lVar9 != uVar2) {
      if ((int)uVar2 <= (int)(uint)lVar9) {
        return;
      }
      lVar6 = uVar8 + 2;
      do {
        lVar7 = lVar7 + 4;
        fVar5 = (float)*(byte *)((int)lVar7 + 3);
        fVar4 = fVar5 + fVar3;
        if (fVar1 <= fVar4) {
          sVar10 = (short)lVar9 + -1;
          sStack_6a = (short)(int)fVar3;
          param_3[1] = sStack_6a;
          *param_3 = sVar10;
          dVar12 = (double)((fVar1 - fVar3) / fVar5);
          if (iVar11 == 0) {
            local_60 = 0;
            local_5c = 0;
            local_58 = 0;
            local_54 = 0x3f800000;
            local_50 = 0;
            local_4c = 0;
            local_48 = 0;
            local_44 = 0x3f800000;
            func_0x82244328(param_1,param_4,sVar10,&local_60);
            func_0x827a4488(dVar12,param_2,&local_60,&local_50);
            return;
          }
LAB_82245080:
          func_0x82243b18();
          func_0x827a44d0(dVar12,param_2,iVar11,iVar11 + 0x20,iVar11 + 0x30,iVar11 + 0x10);
          return;
        }
        if ((uint)lVar6 == uVar2) {
          sStack_6a = (short)(int)fVar4;
          *param_3 = (short)lVar9;
          param_3[1] = sStack_6a;
          if (iVar11 != 0) {
            func_0x8223eec8((undefined8 *)(iVar11 + 0x20),lVar7);
            *param_2 = *(undefined8 *)(iVar11 + 0x20);
            param_2[1] = *(undefined8 *)(iVar11 + 0x28);
            return;
          }
          goto LAB_82245274;
        }
        lVar9 = lVar9 + 1;
        lVar6 = lVar6 + 1;
        fVar3 = fVar4;
        if ((int)uVar2 <= (int)lVar9) {
          return;
        }
      } while( true );
    }
    if (iVar11 != 0) {
      *param_2 = *(undefined8 *)(iVar11 + 0x20);
      param_2[1] = *(undefined8 *)(iVar11 + 0x28);
      return;
    }
  }
LAB_82245274:
  func_0x8223eec8(param_2,lVar7);
  return;
}

