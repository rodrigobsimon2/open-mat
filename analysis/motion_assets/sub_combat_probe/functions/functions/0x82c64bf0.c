// rea decompile_all
// name: entry
// address: 0x82c64bf0
// body: available
// range: 0x82c64bf0-0x82c6524f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 942ebbcf1a5ab41cce315fcd996b5bcbeda9ec1023765540973b41b3d9443aab
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/sub_combat_probe/seeds.tsv (sha256 d64b20a8f839b4a45300b542d90bb1517f299274d98f0109a5977f2de52923b9: 6 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 5 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(void)

{
  int iVar1;
  int *piVar2;
  int *piVar5;
  char cVar7;
  longlong lVar3;
  longlong lVar4;
  int iVar6;
  double dVar8;
  undefined8 uVar9;
  double dVar10;
  undefined1 auStack_178 [28];
  int iStack_15c;
  undefined4 uStack_154;
  undefined4 uStack_14c;
  int iStack_140;
  int iStack_13c;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined1 auStack_108 [20];
  int iStack_f4;
  undefined4 uStack_f0;
  undefined4 uStack_ec;
  undefined4 uStack_e8;
  undefined4 uStack_e4;
  float fStack_e0;
  undefined4 uStack_dc;
  undefined4 uStack_d8;
  float fStack_d4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  undefined4 uStack_c8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  undefined4 uStack_b4;
  undefined4 uStack_b0;
  undefined4 uStack_ac;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  longlong lStack_a0;
  undefined1 auStack_90 [144];
  
  piVar5 = (int *)FUN_82efc904();
  iVar6 = piVar5[0x1b18];
  if ((((iVar6 != -1) && (-1 < iVar6)) && (iVar6 < 10)) &&
     (piVar2 = *(int **)((iVar6 + 0x5f) * 4 + DAT_83574a08), piVar2 != (int *)0x0)) {
    cVar7 = func_0x82904660(piVar5 + 0xba0);
    if (cVar7 == '\0') {
      iVar6 = piVar2[0x1bb9];
      if (*(int *)(iVar6 + 0x27c) == -1) {
        if ((*(uint *)(iVar6 + 0x7c) & 2) != 0) {
          (**(code **)(*(int *)piVar5[0x1bb9] + 0x1c))((double)*(float *)(iVar6 + 0x30));
        }
      }
      else {
        FUN_82efcac0(&iStack_140,iVar6 + 0x420,0x50);
        dVar10 = 0.0;
        if ((iStack_f4 != 0) && (iVar6 = piVar2[0x1bb3], *(int *)(iVar6 + 0x150) != 0)) {
          func_0x82c06cc0(0,piVar5[0x1bb3],&iStack_140,*(undefined4 *)(iVar6 + 0x1c),
                          *(undefined4 *)(iVar6 + 0x2c),0xffffffffffffffff,0xffffffffffffffff);
        }
        lVar3 = (**(code **)(*piVar2 + 0x17c))(piVar2);
        lVar4 = (**(code **)(*piVar5 + 0x17c))(piVar5);
        *(uint *)(piVar5[0x1bb9] + 0x56c) = (uint)(lVar3 != lVar4);
        iVar6 = func_0x82c9aa80(piVar2,*(undefined4 *)(piVar5[0x1bb9] + 0x4c4));
        if (iVar6 == 0) {
          *(undefined4 *)(piVar5[0x1bb9] + 0xce4) = 0;
          lStack_a0 = (longlong)piVar2[0x159d];
          *(float *)(piVar5[0x1bb9] + 0x1c8) = (float)lStack_a0;
        }
        func_0x82ba47a0(piVar5,&iStack_140);
        func_0x82ba4970(piVar5,&iStack_140);
        iVar6 = piVar2[0x1bb9];
        if (*(int *)(iVar6 + 0x28c) == 0) {
          iVar1 = *(int *)(iVar6 + 0x2ac);
          if (iVar1 == 0) {
            iStack_15c = piVar5[0x1b19];
            dVar8 = (double)*(float *)(iVar6 + 0x284);
            uStack_14c = 0;
            FUN_82efcac0(auStack_178,auStack_108,0x18);
            func_0x82c238a8(dVar8,piVar5[0x1bb9],CONCAT44(iStack_140,iStack_13c),uStack_138,
                            uStack_130,uStack_128,uStack_120,uStack_118,uStack_110);
          }
          else if (iVar1 == 6) {
            iStack_15c = piVar5[0x1b19];
            dVar8 = (double)*(float *)(iVar6 + 0x284);
            uStack_14c = 0;
            FUN_82efcac0(auStack_178,auStack_108,0x18);
            func_0x82c24280(dVar8,piVar5[0x1bb9],CONCAT44(iStack_140,iStack_13c),uStack_138,
                            uStack_130,uStack_128,uStack_120,uStack_118,uStack_110);
          }
          else {
            uStack_154 = *(undefined4 *)(iVar6 + 0x288);
            if (iVar1 == 2) {
              iStack_15c = piVar5[0x1b19];
              uStack_14c = 0;
              FUN_82efcac0(auStack_178,auStack_108,0x18);
              func_0x82c23bd0(piVar5[0x1bb9],CONCAT44(iStack_140,iStack_13c),uStack_138,uStack_130,
                              uStack_128,uStack_120,uStack_118,uStack_110);
            }
            else if (iVar1 == 5) {
              iStack_15c = piVar5[0x1b19];
              uStack_14c = 0;
              FUN_82efcac0(auStack_178,auStack_108,0x18);
              func_0x82c240d8(piVar5[0x1bb9],CONCAT44(iStack_140,iStack_13c),uStack_138,uStack_130,
                              uStack_128,uStack_120,uStack_118,uStack_110);
            }
            else if (iVar1 == 3) {
              iStack_15c = piVar5[0x1b19];
              uStack_14c = 0;
              FUN_82efcac0(auStack_178,auStack_108,0x18);
              func_0x82c23d78(piVar5[0x1bb9],CONCAT44(iStack_140,iStack_13c),uStack_138,uStack_130,
                              uStack_128,uStack_120,uStack_118,uStack_110);
            }
            else {
              iStack_15c = piVar5[0x1b19];
              if (iVar1 == 4) {
                uStack_14c = 0;
                FUN_82efcac0(auStack_178,auStack_108,0x18);
                func_0x82c23f28(piVar5[0x1bb9],CONCAT44(iStack_140,iStack_13c),uStack_138,uStack_130
                                ,uStack_128,uStack_120,uStack_118,uStack_110);
              }
              else {
                uStack_14c = 0;
                FUN_82efcac0(auStack_178,auStack_108,0x18);
                func_0x82c23a38(piVar5[0x1bb9],CONCAT44(iStack_140,iStack_13c),uStack_138,uStack_130
                                ,uStack_128,uStack_120,uStack_118,uStack_110);
              }
            }
          }
          cVar7 = func_0x82904660(piVar5 + 0x1874);
          if (cVar7 != '\0') {
            iVar6 = piVar5[0x1bb9];
            piVar5[0x1878] = *(int *)(iVar6 + 0x390);
            piVar5[0x1879] = *(int *)(iVar6 + 0x394);
            piVar5[0x187a] = *(int *)(iVar6 + 0x398);
            piVar5[0x187b] = *(int *)(iVar6 + 0x39c);
            piVar5[0x187e] = *(int *)(iVar6 + 0x3a8);
            piVar5[0x187f] = *(int *)(iVar6 + 0x3ac);
            piVar5[0x1880] = *(int *)(iVar6 + 0x3b0);
            piVar5[0x187c] = *(int *)(iVar6 + 0x3a0);
            piVar5[0x187d] = *(int *)(iVar6 + 0x3a4);
            piVar5[0x1886] = *(int *)(iVar6 + 0x3c8);
            piVar5[0x1887] = *(int *)(iVar6 + 0x3cc);
            piVar5[0x1883] = *(int *)(iVar6 + 0x3bc);
            piVar5[0x1884] = *(int *)(iVar6 + 0x3c0);
            piVar5[0x1885] = *(int *)(iVar6 + 0x3c4);
            FUN_82efcac0((ulonglong)(uint)piVar5[0x1bb9] + 0x380,piVar5 + 0x1874,0x50);
            piVar5[0x1875] = 0;
            piVar5[0x1877] = -1;
          }
        }
        else {
          iStack_15c = piVar5[0x1b19];
          uStack_14c = 0;
          FUN_82efcac0(auStack_178,auStack_108,0x18);
          func_0x82c238a8(dVar10,piVar5[0x1bb9],CONCAT44(iStack_140,iStack_13c),uStack_138,
                          uStack_130,uStack_128,uStack_120,uStack_118,uStack_110);
          *(int *)(piVar5[0x1bb9] + 0x290) = piVar2[0x1bb9];
        }
        fStack_e0 = (float)dVar10;
        fStack_d4 = (float)dVar10;
        uStack_f0 = 0xffffffff;
        uStack_ec = 2;
        uStack_e8 = 0;
        uStack_e4 = 0xffffffff;
        uStack_dc = 0;
        uStack_d8 = 0;
        uStack_d0 = 8;
        uStack_cc = 1;
        uStack_c8 = 0;
        uStack_c4 = 0xffffffff;
        uStack_c0 = 0;
        uStack_bc = 0;
        uStack_b8 = 0;
        uStack_b4 = 0xffffffff;
        uStack_b0 = 0xffffffff;
        uStack_ac = 0xffffffff;
        uStack_a8 = 0;
        uStack_a4 = 0;
        func_0x82b961a8(piVar5,&uStack_f0,0);
        iVar6 = piVar2[0x1bb9];
        if ((((*(int *)(iVar6 + 0x334) != 2) || (*(int *)(iVar6 + 0x330) != 0)) &&
            ((iStack_13c != 2 || (iStack_140 != 0)))) && (0 < *(int *)(iVar6 + 0x2b0))) {
          if (piVar5[0xf46] == 0) {
            *(undefined4 *)(piVar5[0x1bb9] + 0x1c8) = *(undefined4 *)(piVar2[0x1bb9] + 0x1c8);
            *(undefined4 *)(piVar5[0x1bb9] + 0x218) = *(undefined4 *)(piVar2[0x1bb9] + 0x218);
          }
          *(undefined4 *)(piVar5[0x1bb9] + 0x2b0) = *(undefined4 *)(piVar2[0x1bb9] + 0x2b0);
        }
      }
    }
    else {
      FUN_82efcac0(auStack_90,piVar5 + 0xba0,0x50);
      uStack_f0 = 0;
      uStack_ec = 0;
      uVar9 = 0;
      uStack_e8 = 0;
      fStack_e0 = 0.0;
      uStack_e4 = 0xffffffff;
      fStack_d4 = 0.0;
      uStack_dc = 0;
      uStack_d8 = 0;
      uStack_d0 = 8;
      uStack_cc = 1;
      uStack_c8 = 0;
      uStack_c4 = 0xffffffff;
      uStack_c0 = 0;
      uStack_bc = 0;
      uStack_b8 = 0;
      uStack_b4 = 0xffffffff;
      uStack_b0 = 0xffffffff;
      uStack_ac = 0xffffffff;
      uStack_a8 = 0;
      uStack_a4 = 0;
      func_0x82c64728(piVar5,1,&uStack_f0);
      piVar5[0x1079] = 0;
      func_0x82ba8618(uVar9,piVar5,auStack_90);
    }
  }
  return;
}

