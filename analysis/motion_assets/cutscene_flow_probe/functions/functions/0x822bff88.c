// rea decompile_all
// name: FUN_822bff88
// address: 0x822bff88
// body: available
// range: 0x822bff88-0x822c0697 inclusive
// range: 0x822c06cc-0x822c099f inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 0a4787a4aabd2a8dae013be7c42df5d9cf18433008115f9c028a21478fa33f87
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/cutscene_flow_probe/seeds.tsv (sha256 0c50c9fea48a2fbf1a29a81817ae9d2010da918d7ecb75e01171a788cc29a941: 93 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 92 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_822bff88(undefined8 param_1,ulonglong param_2,ulonglong param_3,ulonglong param_4,
                 int param_5)

{
  char cVar1;
  char *pcVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined1 auVar7 [16];
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  int *piVar10;
  int iVar11;
  char *pcVar12;
  byte bVar13;
  uint uVar14;
  uint uVar15;
  undefined8 in_r0;
  int iVar18;
  uint uVar19;
  uint uVar20;
  longlong lVar16;
  undefined8 *puVar21;
  undefined8 uVar17;
  int iVar22;
  undefined8 uVar23;
  longlong lVar24;
  longlong lVar25;
  uint uVar27;
  longlong lVar26;
  ulonglong uVar28;
  undefined1 *puVar29;
  int iVar30;
  undefined4 *puVar31;
  int *piVar32;
  int iVar33;
  longlong lVar34;
  int iVar35;
  longlong lVar36;
  undefined1 in_vs32 [16];
  undefined1 in_vs40 [16];
  undefined4 in_register_00010390;
  undefined4 in_register_00010394;
  undefined4 in_register_00010398;
  undefined4 in_vr57;
  undefined1 auVar37 [16];
  undefined4 local_100;
  undefined4 uStack_fc;
  undefined4 local_f8;
  uint local_f0 [8];
  undefined *local_d0 [3];
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  int local_b8;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  
  iVar18 = FUN_82efc8e8();
  if (((((param_2 & 0xffffffff) != 0) && ((param_3 & 0xffffffff) != 0)) &&
      (iVar22 = (int)param_4, -1 < iVar22)) && ((iVar22 < *(int *)(iVar18 + 0xc) && (-1 < param_5)))
     ) {
    lVar34 = (param_4 & 0x1fffffff) * 8;
    lVar36 = lVar34 + (ulonglong)*(uint *)(iVar18 + 0x444);
    uVar19 = func_0x822bb478(lVar36);
    if (param_5 < (int)(uVar19 & 0xffff)) {
      piVar10 = (int *)(*(int *)((int)lVar36 + 4) + param_5 * 0x40);
      pcVar2 = (char *)piVar10[1];
      if (pcVar2 != (char *)0x0) {
        iVar11 = (int)param_3;
        uVar19 = *(uint *)(iVar11 + 0x76c);
        uVar15 = (((*(uint *)(pcVar2 + 0x1c) & 0x80000000) == 0) - 1) * -0x80000000;
        *(uint *)(iVar11 + 0x76c) = uVar15 | uVar19 & 0x7fffffff;
        uVar27 = *(uint *)(pcVar2 + 0x1c);
        *(undefined8 *)(iVar11 + 0x868) = 0xbfc90fdb3f800000;
        *(undefined8 *)(iVar11 + 0x860) = 0;
        *(uint *)(iVar11 + 0x76c) = (uVar27 & 0x4000) << 3 | uVar15 | uVar19 & 0x7ffdffff;
        uVar19 = *(uint *)(pcVar2 + 0x1c);
        uVar27 = uVar19 >> 0x1e & 1;
        if (((uVar27 == 0) && (*(int *)(iVar22 * 0x88 + *(int *)(iVar18 + 0x18) + 0x18) != 0)) &&
           (((uVar19 & 0x20000000) != 0 || ((uVar19 & 0x10000000) != 0)))) {
          uVar27 = 1;
        }
        iVar30 = 0;
        lVar36 = 0x18;
        do {
          *(char *)(iVar11 + 0x870 + iVar30) = '\x01' - (uVar27 == 0);
          iVar30 = iVar30 + 1;
          lVar36 = lVar36 + -1;
        } while (lVar36 != 0);
        uVar19 = *(uint *)(iVar11 + 0x76c);
        *(uint *)(iVar11 + 0x9c8) = uVar27;
        uVar15 = (uint)(uVar27 != 0) << 0x19;
        *(uint *)(iVar11 + 0x76c) = uVar15 | uVar19 & 0xfdffffff;
        if (uVar27 != 0) {
          if ((*(uint *)(pcVar2 + 0x1c) & 0x10000000) == 0) {
            *(uint *)(iVar11 + 0x770) = *(uint *)(iVar11 + 0x770) & 0xe07fffff;
          }
          else {
            *(uint *)(iVar11 + 0x770) = *(uint *)(iVar11 + 0x770) & 0xe07fffff | 0x12000000;
          }
        }
        iVar35 = 0;
        *(uint *)(iVar11 + 0x76c) =
             *(uint *)(pcVar2 + 0x1c) >> 0x19 & 4 | uVar15 | uVar19 & 0xfdfffffb;
        uVar28 = 1;
        iVar30 = *(int *)(pcVar2 + 0x1c);
        lVar36 = 0x18;
        do {
          if (((uint)uVar28 & (iVar30 << 0xc) >> 0x1f) != 0) {
            *(undefined1 *)(iVar35 + iVar11 + 0x8a0) = 1;
          }
          iVar35 = iVar35 + 1;
          uVar28 = (uVar28 & 0x7fffffff) << 1 | uVar28 >> 0x1f;
          lVar36 = lVar36 + -1;
        } while (lVar36 != 0);
        *(int *)(iVar11 + 0x914) = (int)*(short *)(pcVar2 + 8);
        *(int *)(iVar11 + 0x918) = (int)*(short *)(pcVar2 + 10);
        uVar20 = func_0x822bb478(lVar34 + (ulonglong)*(uint *)(iVar18 + 0x444));
        uVar19 = *(uint *)(iVar11 + 0x76c);
        uVar27 = (*(int *)(pcVar2 + 0x1c) >> 0x1f & 1U) << 0x1a;
        iVar22 = iVar22 * 0x88;
        *(uint *)(iVar11 + 0x76c) = uVar27 | uVar19 & 0xfb7fffff;
        uVar15 = (*(uint *)(pcVar2 + 0x1c) & 0x200000) << 1;
        *(uint *)(iVar11 + 0x76c) = uVar15 | uVar27 | uVar19 & 0xfb3fffff;
        uVar3 = *(uint *)(pcVar2 + 0x1c) >> 1 & 0x200000;
        *(uint *)(iVar11 + 0x76c) = uVar3 | uVar15 | uVar27 | uVar19 & 0xfb1fffff;
        uVar14 = (uint)((((longlong)*pcVar2 & 0xffffffffU) >> 0x1f ^ 1) << 0x12);
        *(uint *)(iVar11 + 0x76c) = uVar14 | uVar3 | uVar15 | uVar27 | uVar19 & 0xfb1affff | 0x8000;
        uVar4 = (*(int *)(pcVar2 + 0x1c) >> 0x14 & 1U) << 0x18;
        *(uint *)(iVar11 + 0x76c) =
             uVar4 | uVar14 | uVar3 | uVar15 | uVar27 | uVar19 & 0xfa1affff | 0x8000;
        *(int *)(iVar11 + 0x8bc) = (int)*(short *)(pcVar2 + 6);
        *(undefined2 *)(iVar11 + 0x764) = 0xffff;
        *(uint *)(iVar11 + 0x76c) =
             uVar4 | uVar14 | uVar3 | uVar15 | uVar27 | uVar19 & 0xfa1affff | 0x8000 | 0x10000000;
        *(byte *)(iVar11 + 0x8b8) = (byte)((uint)*(undefined4 *)(pcVar2 + 0x1c) >> 0x1a) & 1;
        *(byte *)(iVar11 + 0x8b9) = (byte)((uint)*(undefined4 *)(pcVar2 + 0x1c) >> 0x19) & 1;
        *(byte *)(iVar11 + 0x8ba) = pcVar2[0x1c] & 1;
        *(byte *)(iVar11 + 0x8bb) = (byte)(*(uint *)(pcVar2 + 0x1c) >> 0x17) & 1;
        *(uint *)(iVar11 + 0x76c) =
             (uint)(*(int *)(iVar22 + *(int *)(iVar18 + 0x18) + 0x58) != 0) << 0x14 |
             uVar4 | uVar14 | uVar3 | uVar15 | uVar27 | uVar19 & 0xfa0affff | 0x8000 | 0x10000000;
        *(uint *)(iVar11 + 0x770) =
             (uint)(*(int *)(iVar22 + *(int *)(iVar18 + 0x18) + 0x5c) != 0) << 0x10 |
             *(uint *)(iVar11 + 0x770) & 0xfffeffff;
        if ((*(int *)(iVar22 + *(int *)(iVar18 + 0x18) + 0x50) == 0) ||
           (bVar13 = 1, (uVar20 & 0xffff) != param_5 + 1U)) {
          bVar13 = 0;
        }
        uVar19 = *(uint *)(iVar11 + 0x76c);
        uVar15 = (uint)bVar13 << 5;
        *(uint *)(iVar11 + 0x76c) = uVar15 | uVar19 & 0xffffffdf;
        uVar27 = (uint)(*(int *)(iVar22 + *(int *)(iVar18 + 0x18) + 0x54) != 0) << 4;
        *(uint *)(iVar11 + 0x76c) = uVar27 | uVar15 | uVar19 & 0xffffffcf;
        *(uint *)(iVar11 + 0x76c) =
             (uint)(*(int *)(iVar18 + 0x2c) != 0) << 1 | uVar27 | uVar15 | uVar19 & 0xffffffcd;
        func_0x822bb4e0(param_3,*(undefined4 *)(iVar18 + 0x20));
        uVar19 = *(uint *)(iVar11 + 0x770);
        *(undefined4 *)(iVar11 + 0x8d0) = *(undefined4 *)(iVar18 + 0x30);
        *(undefined4 *)(iVar11 + 0x8d4) = *(undefined4 *)(iVar18 + 0x34);
        uVar27 = (*(uint *)(iVar18 + 0x38) & 1) << 0x1d;
        *(uint *)(iVar11 + 0x770) = uVar27 | uVar19 & 0xdfffffff;
        *(undefined4 *)(iVar11 + 0x774) = *(undefined4 *)(iVar18 + 0x3c);
        *(uint *)(iVar11 + 0x7f4) = (uint)(byte)pcVar2[1];
        *(int *)(iVar11 + 0x7f8) = (int)*(short *)(pcVar2 + 4);
        *(int *)(iVar11 + 0x7fc) = (int)*(short *)(pcVar2 + 0xe);
        *(uint *)(iVar11 + 0x770) =
             (*(int *)(pcVar2 + 0x1c) >> 0x12 & 1U) << 0x16 | uVar27 | uVar19 & 0xdfbfffff;
        *(int *)(iVar11 + 0x990) = (int)*(short *)(pcVar2 + 0xc);
        *(int *)(iVar11 + 0x804) = (int)pcVar2[2];
        *(float *)(iVar11 + 0x808) = (float)(longlong)*(int *)(pcVar2 + 0x14);
        *(float *)(iVar11 + 0x80c) = (float)(longlong)*(short *)(pcVar2 + 0x10);
        *(float *)(iVar11 + 0x810) = (float)(longlong)*(short *)(pcVar2 + 0x12);
        *(uint *)(iVar11 + 0x770) =
             (*(int *)(pcVar2 + 0x1c) >> 0x11 & 1U) << 0x15 | *(uint *)(iVar11 + 0x770) & 0xffdfffff
        ;
        uVar19 = *(uint *)(iVar11 + 0x770);
        uVar27 = ((int)*(short *)(pcVar2 + 0x1c) & 1U) << 0x14;
        *(uint *)(iVar11 + 0x770) = uVar27 | uVar19 & 0xffefffff;
        *(uint *)(iVar11 + 0x770) =
             (*(int *)(pcVar2 + 0x1c) >> 0xf & 1U) << 0x13 | uVar27 | uVar19 & 0xffe7ffff;
        func_0x822a3e58(param_3,(~(ulonglong)*(uint *)(pcVar2 + 0x1c) & 0xffffffff) >> 0xd & 1);
        iVar35 = 0;
        *(float *)(iVar11 + 0x924) =
             (float)(longlong)*(int *)(iVar22 + *(int *)(iVar18 + 0x18) + 0x10);
        iVar30 = *piVar10;
        if (*(char *)(iVar30 + 8) != '\0') {
          iVar33 = 0;
          do {
            puVar29 = (undefined1 *)(piVar10[9] + iVar33);
            func_0x822a5c28(param_3,(ulonglong)*(ushort *)(puVar29 + 2) * 4 +
                                    (ulonglong)(uint)piVar10[0xb],puVar29[1],*puVar29,
                            *(undefined4 *)(puVar29 + 4));
            iVar30 = *piVar10;
            iVar35 = iVar35 + 1;
            iVar33 = iVar33 + 8;
          } while (iVar35 < (int)(uint)*(byte *)(iVar30 + 8));
        }
        iVar35 = 0;
        if (*(char *)(iVar30 + 9) != '\0') {
          iVar33 = 0;
          do {
            puVar29 = (undefined1 *)(iVar33 + piVar10[10]);
            func_0x822a5d28(param_3,(ulonglong)*(ushort *)(puVar29 + 2) * 4 +
                                    (ulonglong)(uint)piVar10[0xb],puVar29[1],*puVar29,
                            *(undefined4 *)(puVar29 + 4));
            iVar30 = *piVar10;
            iVar35 = iVar35 + 1;
            iVar33 = iVar33 + 8;
          } while (iVar35 < (int)(uint)*(byte *)(iVar30 + 9));
        }
        iVar35 = (int)in_r0;
        lVar34 = 0;
        if (*(char *)(iVar30 + 2) != '\0') {
          lVar24 = param_3 + 0x888;
          lVar36 = param_3 + 0x779;
          lVar25 = 0;
          do {
            pcVar12 = (char *)((int)lVar25 + piVar10[3]);
            cVar1 = *pcVar12;
            lVar26 = (longlong)cVar1;
            *(char *)((int)lVar24 + (int)cVar1) = '\x01' - (pcVar12[5] == '\0');
            iVar30 = *(int *)(iVar22 + *(int *)(iVar18 + 0x18) + 0x80);
            if (iVar30 == 0) {
              iVar30 = *(int *)((int)lVar25 + piVar10[3] + 0xc);
            }
            lVar16 = func_0x822bcc10(iVar18);
            iVar35 = (int)in_r0;
            *(char *)((int)lVar36 + (int)lVar26) = '\x01' - (lVar16 == 0);
            *(int *)((int)((lVar26 + 0x1e5U & 0xffffffff) << 2) + iVar11) = iVar30;
            if ((int)lVar26 < 0x18) {
              *(int *)((int)((lVar26 + 0x24cU & 0xffffffff) << 2) + iVar11) =
                   (int)*(char *)((int)lVar25 + piVar10[3] + 4);
            }
            lVar34 = lVar34 + 1;
            lVar25 = lVar25 + 0x10;
          } while ((int)lVar34 < (int)(uint)*(byte *)(*piVar10 + 2));
        }
        if ((*pcVar2 == '\x01') || (*pcVar2 == '\x03')) {
          puVar21 = (undefined8 *)func_0x82c42300(local_f0,0xffffffff83541fe0,1);
          uVar23 = puVar21[1];
          auVar37 = vectorSplatImmediateSignedWord128(0);
          auVar37 = vectorUnpackD3D128(auVar37,4);
          uStack_fc = (undefined4)*puVar21;
          local_100 = (undefined4)((ulonglong)*puVar21 >> 0x20);
          uVar5 = auVar37._8_4_;
          uVar6 = auVar37._12_4_;
          uVar17 = auVar37._8_8_;
          auVar9._0_8_ = uVar17;
          auVar9._8_4_ = uVar6;
          auVar9._12_4_ = uVar5;
          *(undefined1 (*) [16])((int)&local_80 + iVar35 & 0xfffffff0) = auVar9;
          local_80 = local_100;
          local_f8 = (undefined4)((ulonglong)uVar23 >> 0x20);
          local_78 = local_f8;
          local_7c = uStack_fc;
          altv207_13(in_vs32,in_vs40);
          auVar8._0_8_ = uVar17;
          auVar8._8_4_ = uVar6;
          auVar8._12_4_ = uVar6;
          *(undefined1 (*) [16])(iVar35 + iVar11 + 0x820 & 0xfffffff0) = auVar8;
          auVar7._0_8_ = uVar17;
          auVar7._8_4_ = uVar6;
          auVar7._12_4_ = uVar5;
          *(undefined1 (*) [16])(iVar11 + 0x830U & 0xfffffff0) = auVar7;
          auVar37._0_8_ = uVar17;
          auVar37._8_4_ = uVar6;
          auVar37._12_4_ = uVar5;
          *(undefined1 (*) [16])(iVar11 + 0x840U & 0xfffffff0) = auVar37;
          puVar31 = (undefined4 *)(iVar11 + 0x850U & 0xfffffff0);
          *puVar31 = in_register_00010390;
          puVar31[1] = in_register_00010394;
          puVar31[2] = in_register_00010398;
          puVar31[3] = in_vr57;
        }
        uVar19 = 0;
        piVar32 = (int *)(iVar18 + 0x44c);
        lVar34 = 10;
        do {
          for (iVar30 = *piVar32; iVar30 != 0; iVar30 = *(int *)(iVar30 + 4)) {
            switch(*(undefined4 *)(iVar30 + 0x28)) {
            case 3:
            case 4:
            case 5:
              uVar19 = uVar19 | 2;
              break;
            case 6:
            case 7:
            case 8:
              uVar19 = uVar19 | 4;
              break;
            case 0xb:
              if (*(int *)(iVar30 + 0xc) == 0x226) {
                uVar19 = uVar19 | 0x1000;
              }
              break;
            case 0xc:
              if (*(int *)(iVar30 + 0xc) == 0x229) {
                uVar19 = uVar19 | 0x2000;
              }
              break;
            case 0xd:
              uVar17 = func_0x82b33760();
              func_0x82c37878(uVar17,*(undefined4 *)(iVar30 + 0xc));
              if (*(int *)(iVar30 + 0xc) == 0x1fe) {
                uVar19 = uVar19 | 0x4000;
              }
              break;
            case 0xe:
              if (*(int *)(iVar30 + 0xc) == 0x227) {
                uVar19 = uVar19 | 0x400;
              }
              break;
            case 0xf:
              if (*(int *)(iVar30 + 0xc) == 0x228) {
                uVar19 = uVar19 | 0x800;
              }
            }
          }
          lVar34 = lVar34 + -1;
          piVar32 = piVar32 + 3;
        } while (lVar34 != 0);
        *(uint *)(iVar11 + 0x91c) = ~uVar19;
        *(undefined4 *)(iVar11 + 0x920) = *(undefined4 *)(iVar22 + *(int *)(iVar18 + 0x18) + 0x70);
        iVar30 = *(int *)(iVar22 + *(int *)(iVar18 + 0x18) + 0x7c);
        if ((iVar30 < 0) && ('\0' < pcVar2[3])) {
          iVar30 = *(int *)(iVar22 + *(int *)(iVar18 + 0x18));
        }
        *(int *)(iVar11 + 0x814) = iVar30;
        lVar34 = 0;
        do {
          func_0x822a3de8(param_3,*(undefined4 *)
                                   ((int)((param_4 * 0x22 + 0x18 + lVar34 & 0xffffffff) << 2) +
                                   *(int *)(iVar18 + 0x18)),lVar34);
          lVar34 = lVar34 + 1;
        } while ((int)lVar34 < 4);
        iVar22 = *piVar10;
        iVar30 = 0;
        if (*(char *)(iVar22 + 0xc) != '\0') {
          do {
            puVar29 = (undefined1 *)piVar10[0xd];
            if ((uint)*(byte *)(iVar22 + 0xd) < (uint)(byte)puVar29[1] + (uint)(byte)puVar29[2])
            break;
            FUN_822beaf8(iVar18,*puVar29,
                         (ulonglong)(byte)puVar29[1] * 4 + (ulonglong)(uint)piVar10[0xe],puVar29[2],
                         param_3);
            iVar22 = *piVar10;
            iVar30 = iVar30 + 1;
          } while (iVar30 < (int)(uint)*(byte *)(iVar22 + 0xc));
        }
        if (*(int *)(iVar18 + 0x440) != 0) {
          func_0x822a5aa8(param_3,*(undefined4 *)(iVar18 + 0x43c));
        }
        local_c0 = 0;
        local_b8 = 0;
        uVar19 = 0;
        local_c4 = 0;
        local_bc = 0;
        local_d0[0] = &DAT_8200ef08;
        local_f0[0] = 1;
        local_f0[3] = 0;
        local_f0[2] = piVar10[5];
        local_f0[5] = piVar10[6];
        local_f0[4] = (uint)*(byte *)(*piVar10 + 5);
        local_f0[1] = (uint)*(byte *)(*piVar10 + 4);
        do {
          iVar18 = *(int *)((int)local_f0 + uVar19 + 8);
          if ((iVar18 != 0) &&
             (uVar27 = *(uint *)((int)local_f0 + uVar19 + 4), uVar28 = (ulonglong)uVar27,
             0 < (int)uVar27)) {
            iVar22 = 0;
            do {
              puVar31 = (undefined4 *)(iVar18 + iVar22);
              if ((-1 < *(int *)(iVar18 + iVar22)) && (puVar31[1] != 0)) {
                local_c4 = *(undefined4 *)((int)local_f0 + uVar19);
                local_c0 = *puVar31;
                local_bc = 1;
                local_b8 = 0;
                func_0x822a59a8(param_3,local_d0,puVar31 + 1);
              }
              uVar28 = uVar28 - 1;
              iVar22 = iVar22 + 8;
            } while (uVar28 != 0);
          }
          uVar19 = uVar19 + 0xc;
        } while (uVar19 < 0x18);
        uVar28 = (ulonglong)*(byte *)(*piVar10 + 6);
        if (4 < uVar28) {
          uVar28 = 5;
        }
        if ((int)uVar28 != 0) {
          iVar18 = 0;
          do {
            if (*(int *)(iVar11 + 0x8d8) < 5) {
              *(undefined4 *)((*(int *)(iVar11 + 0x8d8) + 0x237) * 4 + iVar11) =
                   *(undefined4 *)(piVar10[7] + iVar18);
              *(int *)(iVar11 + 0x8d8) = *(int *)(iVar11 + 0x8d8) + 1;
            }
            iVar18 = iVar18 + 4;
            uVar28 = uVar28 - 1;
          } while (uVar28 != 0);
        }
        local_d0[0] = &DAT_8200ef08;
        if (local_b8 != 0) {
          func_0x8279dfd0(local_b8,2);
        }
      }
    }
  }
  return;
}

