// rea decompile_all
// name: FUN_82dcb1e8
// address: 0x82dcb1e8
// body: available
// range: 0x82dcb1e8-0x82dcb677 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 664c325d7d5728f5b5a884a7f867376f37603bc6075abf63684c8455aaf139b0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/ground_action_dispatch_probe/seeds.tsv (sha256 b3ec1602aa97b661d71d62ed2ebfdee315c9fcc6b7aa8a768681afb6a413310d: 9 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 8 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_82dcb1e8(undefined8 param_1,longlong param_2)

{
  code *pcVar1;
  int *piVar2;
  ulonglong uVar3;
  undefined4 *puVar5;
  char cVar9;
  int iVar6;
  int iVar7;
  undefined8 uVar4;
  int *piVar8;
  longlong lVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  undefined8 local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 local_148;
  undefined8 local_140;
  
  uVar3 = ZEXT48(&stack0x00000000);
  puVar5 = (undefined4 *)FUN_82efc8f4();
  lVar10 = param_2 + 0x1f0;
  dVar12 = 0.0;
  cVar9 = func_0x82904660(lVar10);
  if (cVar9 == '\0') {
    piVar2 = (int *)param_2;
    if (*(int *)(piVar2[1] + 0x6c38) == 0) {
      piVar8 = (int *)func_0x82ba4bd8();
      if (((*(int *)(*(int *)(piVar2[1] + 0x6ee4) + 0x580) == 0) &&
          (*(int *)(*(int *)(piVar2[1] + 0x6ee4) + 0x57c) == 0)) && (piVar8 != (int *)0x0)) {
        dVar13 = (double)(float)piVar8[0xc];
        dVar11 = (double)(**(code **)(*piVar8 + 0x30))(piVar8,0x21);
        if (dVar13 < dVar11) goto LAB_82dcb550;
      }
      uVar4 = (**(code **)(*piVar2 + 0x18c))(uVar3 - 0x110,param_2,piVar2[1]);
      FUN_82efcac0(uVar3 - 0x210,uVar4,0x50);
      if ((piVar8 != (int *)0x0) && (piVar8[0x131] == 10)) {
        piVar8[0x2ec] = 0x41000000;
        func_0x82baa568(piVar2[1],10,0);
      }
    }
    else {
      iVar6 = func_0x82b9a478(piVar2[1],0);
      if (((iVar6 == 0) && (iVar6 = piVar2[1], iVar6 != 0)) &&
         ((iVar7 = func_0x82b44780(DAT_83574a08), iVar7 != 0 ||
          ((iVar7 = func_0x82b446c0(DAT_83574a08), iVar7 != 0 || (*(int *)(iVar6 + 0x39ec) != 0)))))
         ) {
        func_0x82dca260(puVar5,param_2);
        return puVar5;
      }
      iVar6 = func_0x82b9a478(piVar2[1],0);
      pcVar1 = *(code **)(*piVar2 + 0x188);
      if (iVar6 == 0) {
        piVar2[0x79] = 1;
        uVar4 = (*pcVar1)(uVar3 - 0x160,param_2,piVar2[1]);
        FUN_82efcac0(uVar3 - 0x1b0,uVar4,0x50);
        cVar9 = func_0x82904660(uVar3 - 0x1b0);
        if (cVar9 != '\0') {
          FUN_82efcac0(uVar3 - 0x210,uVar3 - 0x1b0,0x50);
        }
        iVar6 = func_0x82ec55c0(param_2);
        if ((iVar6 != 0) && (piVar2[0x79] != 0)) {
          iVar6 = func_0x82ec55c0(param_2);
          uVar4 = func_0x82dbee28(uVar3 - 0xc0,*(undefined4 *)(iVar6 + 0x5528));
          FUN_82efcac0(uVar3 - 0x160,uVar4,0x50);
          uVar4 = func_0x82ec55c0(param_2);
          FUN_82efcac0(uVar3 - 0x238,uVar3 - 0x138,0x28);
          uVar4 = FUN_82dc3d60(uVar3 - 0x110,param_2,uVar4,local_160,local_158,local_150,local_148,
                               local_140);
          FUN_82efcac0(uVar3 - 0x1b0,uVar4,0x50);
          cVar9 = func_0x82904660(uVar3 - 0x1b0);
          if (cVar9 != '\0') {
            FUN_82efcac0(uVar3 - 0x210,uVar3 - 0x1b0,0x50);
            func_0x82ec55c0(param_2);
            iVar6 = piVar2[1];
            func_0x82b9a478(iVar6,1);
            func_0x82b9a478(iVar6,0);
          }
        }
      }
      else {
        uVar4 = (*pcVar1)(uVar3 - 0x160,param_2,piVar2[1]);
        FUN_82efcac0(uVar3 - 0x1b0,uVar4,0x50);
        cVar9 = func_0x82904660(uVar3 - 0x1b0);
        if (cVar9 != '\0') {
          FUN_82efcac0(uVar3 - 0x210,uVar3 - 0x1b0,0x50);
        }
      }
      if ((*(int *)(piVar2[1] + 0x7324) == 0) && (iVar6 = func_0x82ba4bd8(), iVar6 != 0)) {
        dVar13 = (double)*(float *)(iVar6 + 0x30);
        dVar11 = (double)func_0x822427c0();
        if ((*(int *)(iVar6 + 0x24) != 0) &&
           (iVar6 = func_0x8223a410(*(int *)(iVar6 + 0x24),0,0x21), iVar6 != 0)) {
          dVar11 = (double)*(ushort *)(iVar6 + 2);
        }
        *(float *)(*(int *)(piVar2[1] + 0xbf4) + 0x210) =
             (float)((double)(float)(dVar11 - dVar13) / dVar11);
      }
      if (((ulonglong)(uint)piVar2[1] != 0xffffffffffffa9c2) &&
         (*(short *)(piVar2[1] + 0x5648) == 0x1fa)) {
LAB_82dcb550:
        puVar5[4] = (float)dVar12;
        *puVar5 = 0xffffffff;
        puVar5[7] = (float)dVar12;
        puVar5[1] = 2;
        puVar5[2] = 0;
        puVar5[3] = 0xffffffff;
        puVar5[5] = 0;
        puVar5[6] = 0;
        puVar5[8] = 8;
        puVar5[9] = 1;
        puVar5[10] = 0;
        puVar5[0xb] = 0xffffffff;
        puVar5[0xc] = 0;
        puVar5[0xd] = 0;
        puVar5[0xe] = 0;
        puVar5[0xf] = 0xffffffff;
        puVar5[0x10] = 0xffffffff;
        puVar5[0x11] = 0xffffffff;
        puVar5[0x12] = 0;
        puVar5[0x13] = 0;
        return puVar5;
      }
    }
    lVar10 = uVar3 - 0x210;
  }
  FUN_82efcac0(puVar5,lVar10,0x50);
  return puVar5;
}

