// rea decompile_all
// name: FUN_82908b60
// address: 0x82908b60
// body: available
// range: 0x82908b60-0x8290921b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82909218 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82908b60(undefined8 param_1,undefined8 param_2,int param_3,int param_4,undefined8 param_5,
                 int param_6,int param_7,int param_8)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined8 uVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  int iVar9;
  ulonglong uVar8;
  ulonglong uVar10;
  ulonglong uVar11;
  ulonglong uVar12;
  uint uVar13;
  int in_stack_00000054;
  uint local_260 [12];
  undefined4 local_230 [5];
  undefined1 auStack_21c [60];
  undefined4 local_1e0;
  undefined4 local_1dc;
  undefined4 local_1d8;
  undefined4 local_1d4;
  undefined4 local_1d0;
  undefined1 auStack_1cc [60];
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  undefined8 local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 local_148;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined1 auStack_11c [44];
  undefined4 local_f0 [18];
  undefined8 local_a8;
  
  iVar3 = FUN_82efc8d0();
  local_260[6] = 2;
  local_260[7] = 2;
  local_260[4] = 0;
  local_230[0] = 0;
  local_260[5] = 1;
  local_230[1] = 0xd;
  local_230[2] = 0xe;
  local_260[8] = 3;
  local_230[3] = 0x10;
  local_230[4] = 0x11;
  FUN_82efca20(auStack_21c,0,0x3c);
  local_1e0 = 0;
  local_1dc = 0xd;
  local_1d8 = 0xe;
  local_1d4 = 0x10;
  local_1d0 = 0x11;
  FUN_82efca20(auStack_1cc,0,0x3c);
  local_190 = 0;
  local_188 = 0x20;
  local_184 = 0x1e;
  local_180 = 0x21;
  local_174 = 0x1f;
  local_18c = 0x1c;
  local_17c = 0x1d;
  local_178 = 0x23;
  local_170 = 0x22;
  local_16c = 0xf;
  local_160 = 0;
  local_158 = 0;
  local_150 = 0;
  local_148 = 0;
  local_13c = 0xc;
  local_138 = 9;
  local_140 = 0;
  local_134 = 0xb;
  local_130 = 10;
  local_12c = 5;
  local_128 = 7;
  local_124 = 6;
  local_120 = 8;
  FUN_82efca20(auStack_11c,0,0x2c);
  local_f0[10] = 0x22;
  local_f0[0xf] = 0x22;
  local_f0[0] = 0x24;
  local_f0[0xb] = 0x23;
  local_f0[5] = 0x25;
  local_f0[1] = 0x26;
  local_f0[2] = 0x2a;
  local_f0[7] = 0x2b;
  local_f0[0xe] = 0x23;
  local_f0[3] = 0x2c;
  local_f0[4] = 0x27;
  uVar10 = 0;
  local_f0[6] = 0x2d;
  uVar13 = 0;
  local_f0[8] = 0x1c;
  uVar5 = 0x32;
  local_f0[9] = 0x1d;
  local_f0[0xc] = 0x1d;
  local_f0[0xd] = 0x1c;
  uVar7 = 0x38e38e39;
  local_a8 = 0;
  do {
    if (param_4 <= (int)uVar10) break;
    cVar1 = *(char *)(uVar13 + (int)param_5);
    if ((cVar1 < '0') || ('9' < cVar1)) {
      if ((cVar1 < 'A') || (uVar12 = (longlong)cVar1 - 0x37, 'Z' < cVar1)) {
        uVar12 = 0;
      }
    }
    else {
      uVar12 = (longlong)cVar1 - 0x30;
    }
    iVar4 = (int)uVar12;
    if (iVar4 == 0) goto LAB_82909208;
    uVar6 = (undefined4)uVar5;
    if ((int)uVar10 != 0) {
      uVar8 = uVar10 & 0xffffffff;
      uVar10 = uVar10 + 1;
      *(undefined4 *)((int)(uVar8 << 2) + param_3) = uVar6;
    }
    if (param_4 <= (int)uVar10) break;
    uVar8 = uVar12;
    if (uVar13 < 5) {
      if (uVar13 == 1) {
        if (iVar4 == 5) {
          uVar12 = uVar10 + 1;
          uVar11 = uVar10 + 2;
          *(undefined4 *)((int)((uVar10 & 0xffffffff) << 2) + param_3) = 0xd;
          uVar10 = uVar10 + 3;
          *(undefined4 *)((int)((uVar12 & 0xffffffff) << 2) + param_3) = uVar6;
          *(undefined4 *)((int)((uVar11 & 0xffffffff) << 2) + param_3) = 0xe;
        }
        else if (iVar4 == 6) {
          uVar12 = uVar10 + 1;
          uVar11 = uVar10 + 2;
          *(undefined4 *)((int)((uVar10 & 0xffffffff) << 2) + param_3) = 0x10;
          uVar10 = uVar10 + 3;
          *(undefined4 *)((int)((uVar12 & 0xffffffff) << 2) + param_3) = uVar6;
          *(undefined4 *)((int)((uVar11 & 0xffffffff) << 2) + param_3) = 0x11;
        }
        goto LAB_8290919c;
      }
      iVar9 = (int)uVar7;
      if (uVar13 == 2) {
        uVar8 = uVar10 + 1;
        *(undefined4 *)((int)((uVar10 & 0xffffffff) << 2) + param_3) = 0x14;
        if ((9 < iVar4) && (iVar4 < 0x12)) {
          *(undefined4 *)((int)((uVar8 & 0xffffffff) << 2) + param_3) = 0x34;
          uVar8 = uVar10 + 2;
        }
        uVar10 = uVar8;
        if ((0x12 < iVar4) && (iVar4 < 0x1b)) {
          uVar8 = uVar10 & 0xffffffff;
          uVar10 = uVar10 + 1;
          *(undefined4 *)((int)(uVar8 << 2) + param_3) = 0x3a;
        }
        uVar2 = (uint)((longlong)iVar4 * (longlong)iVar9 >> 0x21);
        uVar8 = (longlong)(int)uVar2 + (ulonglong)(uVar2 >> 0x1f);
        uVar8 = uVar12 - (uVar8 + (uVar8 & 0x1fffffff) * 8);
        iVar4 = FUN_829070a0(param_2,iVar3,param_5);
        iVar9 = (int)uVar8;
        if (iVar4 == 0) {
          if (param_7 != 0) goto LAB_82908f64;
          if (0 < iVar9) {
            if (((int)param_2 != 3) || ((iVar9 != 1 && (iVar9 != 5)))) goto LAB_82908f50;
            goto LAB_82908f64;
          }
        }
        else {
          if ((param_6 != 0) && ((iVar9 != 3 && (iVar9 != 7)))) {
            if (iVar9 < 5) {
              uVar8 = uVar8 + 4;
            }
            else {
              uVar8 = uVar8 - 4;
            }
          }
          if (param_7 == 0) {
LAB_82908f50:
            if ((int)uVar8 < 5) {
              uVar8 = uVar8 + 4;
            }
            else {
              uVar8 = uVar8 - 4;
            }
          }
LAB_82908f64:
          iVar9 = (int)uVar8;
        }
        if (iVar9 == 0) {
          *(undefined4 *)((int)((uVar10 - 1 & 0xffffffff) << 2) + param_3) = 0xf;
        }
        goto LAB_8290919c;
      }
      if (uVar13 == 3) {
        uVar8 = uVar10 + 1;
        *(undefined4 *)((int)((uVar10 & 0xffffffff) << 2) + param_3) = 0x13;
        if ((9 < iVar4) && (iVar4 < 0x12)) {
          *(undefined4 *)((int)((uVar8 & 0xffffffff) << 2) + param_3) = 0x34;
          uVar8 = uVar10 + 2;
        }
        uVar10 = uVar8;
        if ((0x11 < iVar4) && (iVar4 < 0x16)) {
          if (param_8 == 1) {
            uVar2 = (uint)((longlong)iVar4 * (longlong)iVar9 >> 0x21);
            uVar11 = (longlong)(int)uVar2 + (ulonglong)(uVar2 >> 0x1f);
            uVar8 = uVar10 & 0x3fffffff;
            uVar10 = uVar10 + 1;
            iVar4 = (int)((uVar12 - (uVar11 + (uVar11 & 0x1fffffff) * 8) & 0x3fffffff) << 2);
            iVar9 = (int)(uVar8 << 2);
            if (param_7 == 0) {
              *(undefined4 *)(iVar9 + param_3) = *(undefined4 *)((int)local_f0 + iVar4 + 0x30);
            }
            else {
              *(undefined4 *)(iVar9 + param_3) = *(undefined4 *)((int)local_f0 + iVar4 + 0x20);
            }
          }
          else {
            if (param_8 == 2) {
              local_260[0] = 0x1c;
              local_260[1] = 0x1c;
              local_260[2] = 0x1d;
              local_260[3] = 0x1d;
              *(undefined4 *)((int)((uVar10 & 0xffffffff) << 2) + param_3) =
                   *(undefined4 *)((int)local_260 + (int)((uVar12 - 0x12 & 0xffffffff) << 2));
              goto LAB_82909204;
            }
            uVar2 = (uint)((longlong)iVar4 * (longlong)iVar9 >> 0x21);
            uVar11 = (longlong)(int)uVar2 + (ulonglong)(uVar2 >> 0x1f);
            uVar8 = uVar10 & 0x3fffffff;
            uVar10 = uVar10 + 1;
            iVar4 = (int)((uVar12 - (uVar11 + (uVar11 & 0x1fffffff) * 8) & 0x3fffffff) << 2);
            iVar9 = (int)(uVar8 << 2);
            if (in_stack_00000054 == 0) {
              if (param_7 == 0) {
                *(undefined4 *)(iVar9 + param_3) = *(undefined4 *)((int)local_f0 + iVar4 + 0x10);
              }
              else {
                *(undefined4 *)(iVar9 + param_3) = *(undefined4 *)((int)local_f0 + iVar4);
              }
            }
            else if (param_7 == 0) {
              *(undefined4 *)(iVar9 + param_3) = *(undefined4 *)((int)local_f0 + iVar4 + 0x14);
            }
            else {
              *(undefined4 *)(iVar9 + param_3) = *(undefined4 *)((int)local_f0 + iVar4 + 4);
            }
          }
          goto LAB_82909208;
        }
        uVar2 = (uint)((longlong)iVar4 * (longlong)iVar9 >> 0x21);
        uVar8 = (longlong)(int)uVar2 + (ulonglong)(uVar2 >> 0x1f);
        uVar8 = uVar12 - (uVar8 + (uVar8 & 0x1fffffff) * 8);
        if (param_7 == 0) {
          iVar4 = (int)uVar8;
          if (0 < iVar4) {
            if ((iVar4 != 1) && (iVar4 != 5)) {
              if (iVar4 < 5) {
                uVar8 = uVar8 + 4;
              }
              else {
                uVar8 = uVar8 - 4;
              }
            }
            goto LAB_82909114;
          }
        }
        else {
LAB_82909114:
          iVar4 = (int)uVar8;
        }
        if (iVar4 == 0) {
          *(undefined4 *)((int)((uVar10 - 1 & 0xffffffff) << 2) + param_3) = 0x12;
        }
        goto LAB_8290919c;
      }
      if (uVar13 != 0) {
        if (iVar4 < 5) {
          if (((0 < iVar4) && (param_6 != 0)) &&
             (uVar8 = uVar12 - 1,
             uVar12 != ((longlong)(iVar4 >> 1) + (ulonglong)(iVar4 < 0 && (uVar12 & 1) != 0) &
                       0x7fffffff) << 1)) {
            uVar8 = uVar12 + 1;
          }
        }
        else {
          uVar11 = uVar10 & 0xffffffff;
          uVar10 = uVar10 + 1;
          *(undefined4 *)((int)(uVar11 << 2) + param_3) = 4;
          if (param_7 == 0) {
            if (iVar4 < 7) {
              uVar8 = uVar12 + 2;
            }
            else {
              uVar8 = uVar12 - 2;
            }
          }
        }
        goto LAB_8290919c;
      }
      if (iVar4 != 0x14) {
        if (iVar4 != 0xf) goto LAB_82909208;
        *(undefined4 *)((int)((uVar10 & 0xffffffff) << 2) + param_3) = 0x5b;
        goto LAB_82909204;
      }
      if (*(char *)(iVar3 + 3) == '0') {
        *(undefined4 *)((int)((uVar10 & 0xffffffff) << 2) + param_3) = 0x14;
        goto LAB_82909204;
      }
    }
    else {
LAB_8290919c:
      if (param_4 <= (int)uVar10) break;
      uVar2 = local_260[uVar13 + 4];
      uVar12 = (ulonglong)uVar2;
      if (((int)uVar2 < 0) || (4 < uVar2)) {
        uVar12 = 0;
LAB_829091d8:
        uVar8 = 0;
      }
      else if (((int)uVar8 < 0) || (0x13 < (uVar8 & 0xffffffff))) goto LAB_829091d8;
      *(undefined4 *)((int)((uVar10 & 0xffffffff) << 2) + param_3) =
           *(undefined4 *)
            ((int)local_230 +
            (int)(((uVar12 + (uVar12 & 0x3fffffff) * 4 & 0x3fffffff) * 4 + uVar8 & 0xffffffff) << 2)
            );
LAB_82909204:
      uVar10 = uVar10 + 1;
    }
LAB_82909208:
    uVar13 = uVar13 + 1;
  } while ((int)uVar13 < 5);
  FUN_82efc920();
  return;
}

