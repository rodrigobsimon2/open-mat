// rea decompile_all
// name: FUN_82ce8b40
// address: 0x82ce8b40
// body: available
// range: 0x82ce8b40-0x82ce8beb inclusive
// range: 0x82ce8c68-0x82ce983b inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 787abc749b955b34d91e24c0d14196444a998cd8d50a7fadf20fa8ab543009fa
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/round_rest3_probe/seeds.tsv (sha256 c9d11a3e4a23987bf29c686f38ac4fdb84692c9f7a04359b9de8fa724c180478: 27 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 26 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ce8b40(void)

{
  int iVar1;
  float fVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int *piVar7;
  int iVar8;
  int iVar9;
  undefined8 uVar6;
  ulonglong uVar10;
  ulonglong uVar11;
  int *piVar12;
  int iVar13;
  double dVar14;
  double dVar15;
  undefined *local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined *local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined *local_50;
  undefined4 local_4c;
  int local_48;
  int local_44;
  
  piVar7 = (int *)FUN_82efc904();
  piVar12 = piVar7 + 0x7e;
  dVar14 = 32.0;
  dVar15 = 0.0;
  if ((piVar7[0xc0] != 0) &&
     (fVar2 = (float)piVar7[0xbe] + DAT_833c80f0, piVar7[0xbe] = (int)fVar2,
     (float)piVar7[0xbf] <= fVar2)) {
    piVar7[0xbf] = 0;
    *(undefined1 *)piVar12 = 0;
    piVar7[0xbe] = 0;
    piVar7[0xc0] = 0;
    piVar7[0xc2] = 0;
    piVar7[0xc3] = -1;
    piVar7[0xc1] = 0;
    piVar7[0xc4] = 0x42000000;
  }
  iVar9 = DAT_8344ac7c;
  switch(piVar7[4]) {
  case 1:
    iVar9 = func_0x82eceae8();
    if (iVar9 != 0) {
      local_68 = 0;
      local_64 = 0xffffffff;
      local_70 = &DAT_82143cec;
      local_6c = 1;
      (**(code **)(*DAT_83574a14 + 0xa4))(DAT_83574a14,0x4f,&local_70);
      local_70 = &DAT_82001168;
    }
    piVar7[4] = 2;
    func_0x82c6e7b8(2);
    break;
  case 2:
    iVar9 = func_0x82b4e0d0(DAT_83574a14,0x4f);
    if (iVar9 == 1) {
      piVar7[4] = 3;
    }
    break;
  case 3:
    iVar9 = (**(code **)(*DAT_83574a14 + 0x80))(DAT_83574a14,0x51);
    if (iVar9 == 0) {
      (**(code **)(*DAT_83574a14 + 0x7c))(DAT_83574a14,0x51,0);
    }
    local_4c = 0;
    local_48 = piVar7[1];
    local_44 = piVar7[2];
    local_50 = &DAT_82134fb4;
    (**(code **)(*DAT_83574a14 + 0x88))(DAT_83574a14,0x51,&local_50);
    piVar7[5] = (int)(float)dVar15;
    piVar7[4] = 4;
    break;
  case 4:
    iVar9 = (**(code **)(*DAT_83574a14 + 0x90))(DAT_83574a14,0x51);
    if ((iVar9 != 0) && (iVar9 = (**(code **)(*DAT_83574a14 + 0x90))(DAT_83574a14,0x4f), iVar9 != 0)
       ) {
      iVar9 = func_0x82b4e0d0(DAT_83574a14,0x51);
      if (iVar9 == 0) {
        uVar10 = func_0x82b4d818(DAT_83574a14,0x51);
        if ((uVar10 & 0xffffffff) != 0) {
          FUN_82efcac0(piVar7 + 0x1a,uVar10 + 0x29c,0x18c);
        }
        (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,0x51);
        iVar9 = *(int *)(*piVar7 + 0x3edc);
        if ((iVar9 != 0) && (*(undefined4 *)(iVar9 + 8) = 0, *(int *)(iVar9 + 4) != 0)) {
          func_0x82cf20b0();
        }
        if (DAT_8344ac48 != 0) {
          func_0x82b42700(DAT_8344ac48,1);
        }
        piVar7[4] = 5;
        if (DAT_83574a08 != 0) {
          iVar9 = 0;
          iVar13 = 0x17c;
          do {
            if ((((-1 < iVar9) && (iVar9 < 10)) &&
                (iVar1 = *(int *)(iVar13 + DAT_83574a08), iVar1 != 0)) &&
               (iVar8 = func_0x82c8be68(iVar1), *(int *)(iVar8 + 300) != 8)) {
              uVar6 = func_0x82c8be68(iVar1);
              func_0x82cf9a00(uVar6,0);
              uVar6 = func_0x82c8be68(iVar1);
              func_0x82cf74a8(uVar6,0,0);
            }
            iVar13 = iVar13 + 4;
            iVar9 = iVar9 + 1;
          } while (iVar13 < 0x184);
        }
        func_0x827d9238((ulonglong)*(uint *)(DAT_833dfa84 + 0x48) + 0x848);
        func_0x82c6e7b8(3);
      }
      else if (iVar9 == 1) {
        (**(code **)(*DAT_83574a14 + 0x84))(DAT_83574a14,0x51);
        local_58 = 0;
        local_5c = 2;
        local_60 = &DAT_82143cec;
        local_54 = 0xffffffff;
        local_54 = func_0x82b44100(DAT_83574a08);
        (**(code **)(*DAT_83574a14 + 0xa4))(DAT_83574a14,0x4f,&local_60);
        piVar7[1] = -1;
        piVar7[2] = -1;
        piVar7[3] = 0xff;
        if (piVar7[0xc5] == 0) {
          func_0x82b46e20(*piVar7,0);
          if (DAT_833dfa84 != 0) {
            func_0x827d27a0(DAT_833dfa84,0);
          }
        }
        else {
          piVar12 = *(int **)(DAT_83574a08 + 0x3aa4);
          if (piVar12 != (int *)0x0) {
            (**(code **)(*piVar12 + 8))(piVar12,piVar7[0xc6],0);
          }
        }
        piVar7[0xc5] = 0;
        piVar7[0xc6] = -1;
        piVar7[4] = 0;
        func_0x82c6e7b8(3);
      }
    }
    break;
  case 5:
    if (DAT_83574a00 != 0) {
      func_0x82ee9bb0(DAT_83574a00,0xffffffffffffffff,0,0x1b,0);
    }
    piVar7[5] = (int)(float)dVar15;
    piVar7[4] = 6;
    func_0x82c6e7b8(4);
    break;
  case 6:
    fVar2 = (float)piVar7[5] + DAT_833c80f0;
    piVar7[5] = (int)fVar2;
    if ((16.0 <= fVar2) && ((DAT_8335c890 == 0 || (iVar9 = func_0x822b6d20(), iVar9 != 0)))) {
      piVar7[4] = 7;
    }
    break;
  case 7:
    if (DAT_8344ac7c != 0) {
      func_0x82b6dd68(DAT_8344ac7c,0xf,2);
      func_0x82b6ddd0(iVar9);
    }
    func_0x82b33760();
    func_0x82b33830();
    piVar7[5] = (int)(float)dVar15;
    piVar7[6] = 1;
    piVar7[4] = 8;
    break;
  case 8:
    fVar2 = (float)piVar7[5] + DAT_833c80f0;
    piVar7[5] = (int)fVar2;
    if (4.0 <= fVar2) {
      piVar7[4] = 9;
    }
    break;
  case 9:
    if (DAT_83574a08 != 0) {
      func_0x82b43e78();
    }
    if (((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) && (DAT_83574a10 != (int *)0x0)) {
      (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,0x34,1);
      (**(code **)(*DAT_83574a10 + 0x4c))(DAT_83574a10,0x35,1);
    }
    iVar9 = 0;
    if ((DAT_833564a8 != 0) && (iVar9 = *(int *)(DAT_833564a8 + 0x100), iVar9 != 0)) {
      func_0x825961d8(iVar9);
    }
    func_0x82b7ad58(*piVar7,piVar7[2]);
    if (DAT_8344ac84 != 0) {
      func_0x82b74a08(DAT_8344ac84,2);
    }
    if (iVar9 != 0) {
      func_0x82596210(iVar9);
    }
    piVar7[5] = (int)(float)dVar15;
    piVar7[4] = 10;
    break;
  case 10:
    fVar2 = (float)piVar7[5] + DAT_833c80f0;
    piVar7[5] = (int)fVar2;
    if (fVar2 < 4.0) {
      return;
    }
    if (DAT_83574a0c != 0) {
      func_0x82bcd468(DAT_83574a0c,piVar7[2]);
    }
    func_0x82ce8608(piVar7);
    if ((0x4af < piVar7[0x1a]) && (piVar7[0x1a] < 0x4d8)) {
      piVar7[4] = 0xb;
      return;
    }
    goto LAB_82ce92b4;
  case 0xb:
    func_0x82ce8808(piVar7);
    piVar7[5] = (int)(float)dVar15;
    piVar7[4] = 0xc;
    break;
  case 0xc:
    iVar9 = func_0x82ce88b8(piVar7);
    if (iVar9 == 0) {
      return;
    }
    if (iVar9 != 1) {
      piVar7[7] = 1;
      piVar7[0xbf] = (int)(float)dVar15;
      piVar7[0xbe] = (int)(float)dVar15;
      *(undefined1 *)piVar12 = 0;
      piVar7[0xc2] = (int)(float)dVar15;
      piVar7[0xc0] = 0;
      piVar7[0xc1] = (int)(float)dVar15;
      piVar7[0xc3] = -1;
      piVar7[0xc4] = (int)(float)dVar14;
      func_0x82ce8128(0x405e000000000000,0x4076800000000000,0x406e000000000000,dVar14,piVar12);
      piVar7[4] = 0x1d;
      return;
    }
LAB_82ce92b4:
    piVar7[4] = 0xd;
    break;
  case 0xd:
    func_0x82ce8978(piVar7);
    piVar7[5] = (int)(float)dVar15;
    piVar7[4] = 0xe;
    break;
  case 0xe:
    iVar9 = func_0x82ce8a68(piVar7);
    if (iVar9 == 0) {
      return;
    }
    if (iVar9 != 1) {
      piVar7[7] = 2;
      piVar7[4] = 0x1f;
      return;
    }
  case 0x10:
    piVar7[4] = 0x11;
    break;
  case 0xf:
    if (DAT_83574a68 != 0) {
      func_0x82baf110(DAT_83574a68,piVar7[2]);
      func_0x82bb4748(DAT_83574a68,piVar7[2]);
    }
    piVar7[4] = 0x10;
    break;
  case 0x11:
    iVar9 = 0;
    if ((DAT_833564a8 != 0) && (iVar9 = *(int *)(DAT_833564a8 + 0x100), iVar9 != 0)) {
      func_0x825961d8(iVar9);
    }
    func_0x82b7c588(*piVar7,piVar7[2],0);
    if (iVar9 != 0) {
      func_0x82596210(iVar9);
    }
    piVar7[5] = (int)(float)dVar15;
    piVar7[4] = 0x12;
    break;
  case 0x12:
    fVar2 = (float)piVar7[5] + DAT_833c80f0;
    piVar7[5] = (int)fVar2;
    if (4.0 <= fVar2) {
      func_0x82229338();
      func_0x822282e0(*piVar7);
      piVar7[4] = 0x13;
    }
    break;
  case 0x13:
    if (DAT_83574a68 != 0) {
      func_0x82bb1758(DAT_83574a68,piVar7[2]);
    }
    piVar7[4] = 0x14;
    break;
  case 0x14:
    piVar7[4] = 0x15;
    break;
  case 0x15:
    if (DAT_83574a08 != 0) {
      func_0x82b46058(DAT_83574a08,0);
      piVar7[4] = 0x16;
    }
    break;
  case 0x16:
    if (DAT_83574a08 == 0) {
      return;
    }
    iVar9 = func_0x82ee8d18(DAT_83574a00);
    if (iVar9 == 0) {
      return;
    }
    if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
      piVar7[4] = 0x17;
      return;
    }
    goto LAB_82ce9684;
  case 0x17:
    if (DAT_83574a10 != (int *)0x0) {
      uVar10 = (ulonglong)(DAT_835420d0 >> 0x15);
      if (uVar10 == 0) {
        uVar10 = (ulonglong)(DAT_83541fe0 / 100);
      }
      uVar11 = (ulonglong)(DAT_835471b8 >> 0x15);
      if (uVar11 == 0) {
        uVar11 = (ulonglong)(DAT_835470c8 / 100);
      }
      (**(code **)(*DAT_83574a10 + 0x14))(DAT_83574a10,0,uVar10,DAT_83541fe0,1);
      (**(code **)(*DAT_83574a10 + 0x14))(DAT_83574a10,1,uVar11,DAT_835470c8,1);
      (**(code **)(*DAT_83574a10 + 0x34))(DAT_83574a10,0xffffffffffffffff);
      piVar7[4] = 0x18;
    }
    break;
  case 0x18:
    iVar9 = (**(code **)(*DAT_83574a10 + 0x38))();
    if (iVar9 == 0) {
      return;
    }
LAB_82ce9684:
    piVar7[4] = 0x19;
    break;
  case 0x19:
    piVar7[5] = 0;
    piVar7[4] = 0x1a;
    break;
  case 0x1a:
    piVar7[4] = 0x1b;
    break;
  case 0x1b:
    if (DAT_83574a00 != 0) {
      func_0x82ee8998();
    }
    iVar9 = DAT_83541fe0 / 100;
    uVar6 = func_0x823120a0();
    func_0x82312190(uVar6,iVar9);
    iVar9 = DAT_835470c8 / 100;
    uVar6 = func_0x823120a0();
    func_0x823121b0(uVar6,iVar9);
    uVar5 = DAT_835470cc;
    uVar4 = DAT_83541fe4;
    uVar3 = DAT_8333a048;
    uVar6 = func_0x823120a0();
    func_0x82312230(uVar6,uVar3,uVar4,uVar5);
    piVar7[5] = (int)(float)dVar15;
    piVar7[4] = 0x1c;
    break;
  case 0x1c:
    fVar2 = (float)piVar7[5] + DAT_833c80f0;
    piVar7[5] = (int)fVar2;
    if (0.0 <= fVar2) {
      DAT_83541ec2 = 1;
      DAT_83541eba = 0xffff;
      DAT_83541ebc = 0xff;
      if (*(int *)(*piVar7 + 700) == 0) {
        *(undefined4 *)(*piVar7 + 0x2b8) = 1;
      }
      func_0x82ce8548(piVar7);
      func_0x82ce82c0(piVar7,1);
    }
    break;
  case 0x1d:
    piVar7[5] = 0;
    piVar7[4] = 0x1e;
    break;
  case 0x1e:
    if (piVar7[0xc0] == 0) {
      piVar7[4] = 0x1f;
    }
    break;
  case 0x1f:
    if (piVar7[7] == 1) {
      func_0x82ce8338(piVar7,0x7d274dc4);
    }
    func_0x82ce8548(piVar7);
  }
  return;
}

