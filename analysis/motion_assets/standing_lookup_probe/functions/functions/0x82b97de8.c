// rea decompile_all
// name: FUN_82b97de8
// address: 0x82b97de8
// body: available
// range: 0x82b97de8-0x82b9813f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fbfae1d891b8da7dd8fc7d544db958ba7c177f762a5cc8ba907cf3cf77288d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_lookup_probe/seeds.tsv (sha256 531dbe140b5c71a1b9d8847e1807a6b354462d484f03f8c31371101a6e115625: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82b97de8(undefined8 param_1,undefined8 param_2,int param_3,int param_4,int param_5)

{
  code *pcVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined1 auVar5 [16];
  undefined1 auVar6 [16];
  undefined1 auVar7 [16];
  undefined4 *puVar8;
  undefined8 in_r0;
  int *piVar10;
  int iVar11;
  undefined8 uVar9;
  int iVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined1 in_vs32 [16];
  undefined1 in_vs38 [16];
  undefined1 in_vs56 [16];
  undefined1 in_vs58 [16];
  undefined4 in_register_00010360;
  undefined4 in_register_00010364;
  undefined4 in_register_00010368;
  undefined4 in_vr54;
  undefined4 in_register_00010370;
  undefined4 in_register_00010374;
  undefined4 in_register_00010378;
  undefined4 in_vr55;
  undefined4 in_register_00010380;
  undefined4 in_register_00010384;
  undefined4 in_register_00010388;
  undefined4 in_vr56;
  undefined4 in_register_00010390;
  undefined4 in_register_00010394;
  undefined4 in_register_00010398;
  undefined4 in_vr57;
  undefined1 auVar15 [16];
  undefined1 auStack_130 [16];
  undefined1 auStack_120 [16];
  undefined1 auStack_110 [16];
  undefined1 auStack_100 [16];
  undefined1 auStack_f0 [64];
  undefined1 auStack_b0 [176];
  
  piVar10 = (int *)FUN_82efc8ec();
  if (piVar10[0x199] < 2) {
    piVar10[0x1553] = param_3;
    piVar10[0x1552] = param_5;
    iVar11 = func_0x82220188(0x2d0);
    if (iVar11 == 0) {
      iVar11 = 0;
    }
    else {
      iVar11 = func_0x8223eb28();
    }
    piVar10[0x154e] = iVar11;
    iVar11 = func_0x82220188(0x2d0);
    if (iVar11 == 0) {
      iVar11 = 0;
    }
    else {
      iVar11 = func_0x8223eb28();
    }
    piVar10[0x154f] = iVar11;
    iVar11 = func_0x82220188(0x2d0);
    if (iVar11 == 0) {
      iVar11 = 0;
    }
    else {
      iVar11 = func_0x8223eb28();
    }
    piVar10[0x1550] = iVar11;
    iVar11 = func_0x82220188(0x2d0);
    if (iVar11 == 0) {
      iVar11 = 0;
    }
    else {
      iVar11 = func_0x8223eb28();
    }
    piVar10[0x1551] = iVar11;
    piVar10[0x1554] = param_4;
    iVar11 = piVar10[0x1e3];
    if (iVar11 != 0) {
      func_0x82bf3c48(*(undefined4 *)(iVar11 + 0xf8),0xffffffffffffffff);
      *(undefined4 *)(iVar11 + 0x17c) = 0;
      *(undefined4 *)(iVar11 + 0xb8) = 0;
      func_0x82b5f130(iVar11);
      *(undefined4 *)(iVar11 + 0xbc) = 0;
      *(undefined4 *)(iVar11 + 0xc0) = 0;
    }
    iVar11 = 0;
    uVar13 = 0x400921fb60000000;
    uVar14 = 0;
    do {
      piVar2 = (int *)(piVar10 + 0x154c)[iVar11 + 2];
      if (iVar11 == 1) {
        if (piVar10[0x1e3] == 0) {
LAB_82b97f68:
          iVar12 = 0;
        }
        else {
          iVar12 = *(int *)(piVar10[0x1e3] + 0x24);
        }
      }
      else if (iVar11 == 2) {
        if (piVar10[0x1e3] == 0) goto LAB_82b97f68;
        iVar12 = *(int *)(piVar10[0x1e3] + 0x20);
      }
      else if (iVar11 == 3) {
        if (piVar10[0x1e3] == 0) goto LAB_82b97f68;
        iVar12 = *(int *)(piVar10[0x1e3] + 0x1c);
      }
      else {
        iVar12 = piVar10[0x2fd];
      }
      if (iVar12 != 0) {
        if (piVar2 != (int *)0x0) {
          (**(code **)(*piVar2 + 0xc))(piVar2,iVar12,0,0);
          func_0x8223c0f8(piVar2,param_2);
          func_0x8223dde0(uVar14,piVar2,piVar10[0x1552],0,1);
          (**(code **)(*piVar2 + 0x28))(uVar14,piVar2);
          func_0x822424c8(piVar2,1,0);
        }
        func_0x822489e8(iVar12);
        if (iVar11 == 0) {
          auVar15 = vectorSplatImmediateSignedWord128(0);
          auVar15 = vectorUnpackD3D128(auVar15,4);
          uVar3 = auVar15._8_4_;
          uVar4 = auVar15._12_4_;
          iVar12 = (int)in_r0;
          uVar9 = auVar15._8_8_;
          auVar7._0_8_ = uVar9;
          auVar7._8_4_ = uVar4;
          auVar7._12_4_ = uVar4;
          *(undefined1 (*) [16])((uint)(auStack_130 + iVar12) & 0xfffffff0) = auVar7;
          auVar6._0_8_ = uVar9;
          auVar6._8_4_ = uVar4;
          auVar6._12_4_ = uVar3;
          *(undefined1 (*) [16])((uint)(auStack_120 + iVar12) & 0xfffffff0) = auVar6;
          auVar5._0_8_ = uVar9;
          auVar5._8_4_ = uVar4;
          auVar5._12_4_ = uVar3;
          *(undefined1 (*) [16])((uint)(auStack_110 + iVar12) & 0xfffffff0) = auVar5;
          auVar15._0_8_ = uVar9;
          auVar15._8_4_ = uVar4;
          auVar15._12_4_ = uVar3;
          *(undefined1 (*) [16])((uint)(auStack_100 + iVar12) & 0xfffffff0) = auVar15;
          if (piVar2 != (int *)0x0) {
            (**(code **)(*piVar2 + 0x28))(uVar14,piVar2);
            func_0x822424c8(piVar2,1,0);
            uVar9 = (**(code **)(*(int *)piVar10[0x1554] + 0x1c))
                              (auStack_b0,(int *)piVar10[0x1554],piVar10[0x154e]);
            pcVar1 = *(code **)(*piVar10 + 4);
            auVar15 = altv207_13(in_vs32,in_vs38);
            in_vs56 = altv207_13(in_vs38,in_vs56);
            altv207_13(in_vs38,auVar15);
            altv207_13(in_vs38,in_vs58);
            iVar12 = (int)in_r0;
            puVar8 = (undefined4 *)((uint)(auStack_130 + iVar12) & 0xfffffff0);
            *puVar8 = in_register_00010390;
            puVar8[1] = in_register_00010394;
            puVar8[2] = in_register_00010398;
            puVar8[3] = in_vr57;
            puVar8 = (undefined4 *)((uint)(auStack_120 + iVar12) & 0xfffffff0);
            *puVar8 = in_register_00010380;
            puVar8[1] = in_register_00010384;
            puVar8[2] = in_register_00010388;
            puVar8[3] = in_vr56;
            puVar8 = (undefined4 *)((uint)(auStack_110 + iVar12) & 0xfffffff0);
            *puVar8 = in_register_00010370;
            puVar8[1] = in_register_00010374;
            puVar8[2] = in_register_00010378;
            puVar8[3] = in_vr55;
            puVar8 = (undefined4 *)((uint)(auStack_100 + iVar12) & 0xfffffff0);
            *puVar8 = in_register_00010360;
            puVar8[1] = in_register_00010364;
            puVar8[2] = in_register_00010368;
            puVar8[3] = in_vr54;
            uVar9 = (*pcVar1)(piVar10,0xffffffffffffffff,auStack_130,uVar9);
            func_0x8279e318(uVar13,auStack_f0);
            func_0x82221ea8(uVar9,auStack_f0,auStack_130);
          }
        }
      }
      iVar11 = iVar11 + 1;
    } while (iVar11 < 4);
    (**(code **)(*piVar10 + 0xb4))(piVar10);
  }
  return;
}

