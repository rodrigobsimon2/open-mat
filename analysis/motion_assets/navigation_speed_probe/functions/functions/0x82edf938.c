// rea decompile_all
// name: FUN_82edf938
// address: 0x82edf938
// body: available
// range: 0x82edf938-0x82ee02a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 893e05a8581a716b453999ced2a638ca85e53d088ad53a94a10ece86669627fb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_speed_probe/seeds.tsv (sha256 d180b19869e6416da443554713b42af8b6a418e29bd5567652ac591b7ac804df: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


double FUN_82edf938(longlong param_1,longlong param_2,int param_3)

{
  bool bVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  double dVar6;
  double dVar7;
  
  uVar4 = (uint)param_2;
  if (param_1 == -0x563e) {
    return -1.0;
  }
  sVar2 = *(short *)((int)param_1 + 0x5640);
  if (sVar2 == 6) {
    return -1.0;
  }
  if (sVar2 == 7) {
    return -1.0;
  }
  if (sVar2 == 8) {
    return -1.0;
  }
  if (sVar2 == 9) {
    return -1.0;
  }
  if (sVar2 == 5) {
    return -1.0;
  }
  if (sVar2 == 0xe) {
    return -1.0;
  }
  if (sVar2 == 0xf) {
    return -1.0;
  }
  if (uVar4 == 5) {
    return -1.0;
  }
  if (param_3 == -1) {
    return -1.0;
  }
  iVar5 = 0;
  dVar7 = 0.0;
  if (sVar2 == 2) {
    if (((param_3 == 0) || (param_3 == 7)) || (param_3 == 1)) {
      if (uVar4 < 5) {
        bVar1 = uVar4 != 0;
        if (param_2 == 1 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar7 = (double)*(float *)(DAT_83576fd0[1] + 0x1ec);
          }
          else {
            dVar7 = (double)*(float *)(*DAT_83576fd0 + 0x1ec);
          }
        }
        else if (param_2 == 2 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar7 = (double)*(float *)(DAT_83576fd0[1] + 0x1fc);
          }
          else {
            dVar7 = (double)*(float *)(*DAT_83576fd0 + 0x1fc);
          }
        }
        else if (param_2 == 3 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar7 = (double)*(float *)(DAT_83576fd0[1] + 0x20c);
          }
          else {
            dVar7 = (double)*(float *)(*DAT_83576fd0 + 0x20c);
          }
        }
        else if (bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            iVar5 = DAT_83576fd0[1];
          }
          else {
            iVar5 = *DAT_83576fd0;
          }
          dVar7 = (double)*(float *)(iVar5 + 0x21c);
        }
        else if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
          dVar7 = (double)*(float *)(DAT_83576fd0[1] + 0x1dc);
        }
        else {
          dVar7 = (double)*(float *)(*DAT_83576fd0 + 0x1dc);
        }
      }
      iVar5 = 1;
    }
    if (((param_3 == 4) || (param_3 == 5)) || (param_3 == 3)) {
      if (uVar4 < 5) {
        bVar1 = uVar4 != 0;
        if (param_2 == 1 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x1f0);
          }
          else {
            dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x1f0);
          }
        }
        else if (param_2 == 2 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x200);
          }
          else {
            dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x200);
          }
        }
        else if (param_2 == 3 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x210);
          }
          else {
            dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x210);
          }
        }
        else if (bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            iVar3 = DAT_83576fd0[1];
          }
          else {
            iVar3 = *DAT_83576fd0;
          }
          dVar6 = (double)*(float *)(iVar3 + 0x220);
        }
        else if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
          dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x1e0);
        }
        else {
          dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x1e0);
        }
        dVar7 = (double)(float)(dVar6 + dVar7);
      }
      iVar5 = iVar5 + 1;
    }
    if (((param_3 == 6) || (param_3 == 7)) || (param_3 == 5)) {
      if (uVar4 < 5) {
        bVar1 = uVar4 != 0;
        if (param_2 == 1 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar6 = (double)*(float *)(DAT_83576fd0[1] + 500);
          }
          else {
            dVar6 = (double)*(float *)(*DAT_83576fd0 + 500);
          }
        }
        else if (param_2 == 2 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x204);
          }
          else {
            dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x204);
          }
        }
        else if (param_2 == 3 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x214);
          }
          else {
            dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x214);
          }
        }
        else if (bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            iVar3 = DAT_83576fd0[1];
          }
          else {
            iVar3 = *DAT_83576fd0;
          }
          dVar6 = (double)*(float *)(iVar3 + 0x224);
        }
        else if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
          dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x1e4);
        }
        else {
          dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x1e4);
        }
        dVar7 = (double)(float)(dVar6 + dVar7);
      }
      iVar5 = iVar5 + 1;
    }
    if (((param_3 != 2) && (param_3 != 7)) && (param_3 != 3)) goto LAB_82ee0274;
    if (uVar4 < 5) {
      bVar1 = uVar4 != 0;
      if (param_2 == 1 && bVar1) {
        if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
          dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x1f8);
        }
        else {
          dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x1f8);
        }
      }
      else if (param_2 == 2 && bVar1) {
        if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
          dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x208);
        }
        else {
          dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x208);
        }
      }
      else if (param_2 == 3 && bVar1) {
        if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
          dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x218);
        }
        else {
          dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x218);
        }
      }
      else if (bVar1) {
        if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
          dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x228);
        }
        else {
          dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x228);
        }
      }
      else if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
        dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x1e8);
      }
      else {
        dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x1e8);
      }
      goto LAB_82ee026c;
    }
  }
  else {
    if (((sVar2 != 3) && (sVar2 = *(short *)((int)param_1 + 0x5642), sVar2 != 0x11)) && (sVar2 != 8)
       ) {
      return -1.0;
    }
    if (((param_3 == 0) || (param_3 == 7)) || (param_3 == 1)) {
      if (uVar4 < 5) {
        bVar1 = uVar4 != 0;
        if (param_2 == 1 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar7 = (double)*(float *)(DAT_83576fd0[1] + 0x244);
          }
          else {
            dVar7 = (double)*(float *)(*DAT_83576fd0 + 0x244);
          }
        }
        else if (param_2 == 2 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar7 = (double)*(float *)(DAT_83576fd0[1] + 0x254);
          }
          else {
            dVar7 = (double)*(float *)(*DAT_83576fd0 + 0x254);
          }
        }
        else if (param_2 == 3 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar7 = (double)*(float *)(DAT_83576fd0[1] + 0x264);
          }
          else {
            dVar7 = (double)*(float *)(*DAT_83576fd0 + 0x264);
          }
        }
        else if (bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            iVar5 = DAT_83576fd0[1];
          }
          else {
            iVar5 = *DAT_83576fd0;
          }
          dVar7 = (double)*(float *)(iVar5 + 0x274);
        }
        else if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
          dVar7 = (double)*(float *)(DAT_83576fd0[1] + 0x234);
        }
        else {
          dVar7 = (double)*(float *)(*DAT_83576fd0 + 0x234);
        }
      }
      iVar5 = 1;
    }
    if (((param_3 == 4) || (param_3 == 5)) || (param_3 == 3)) {
      if (uVar4 < 5) {
        bVar1 = uVar4 != 0;
        if (param_2 == 1 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x248);
          }
          else {
            dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x248);
          }
        }
        else if (param_2 == 2 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar6 = (double)*(float *)(DAT_83576fd0[1] + 600);
          }
          else {
            dVar6 = (double)*(float *)(*DAT_83576fd0 + 600);
          }
        }
        else if (param_2 == 3 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x268);
          }
          else {
            dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x268);
          }
        }
        else if (bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            iVar3 = DAT_83576fd0[1];
          }
          else {
            iVar3 = *DAT_83576fd0;
          }
          dVar6 = (double)*(float *)(iVar3 + 0x278);
        }
        else if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
          dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x238);
        }
        else {
          dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x238);
        }
        dVar7 = (double)(float)(dVar6 + dVar7);
      }
      iVar5 = iVar5 + 1;
    }
    if (param_3 == 6) {
      if (uVar4 < 5) {
        bVar1 = uVar4 != 0;
        if (param_2 == 1 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x24c);
          }
          else {
            dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x24c);
          }
        }
        else if (param_2 == 2 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x25c);
          }
          else {
            dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x25c);
          }
        }
        else if (param_2 == 3 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x26c);
          }
          else {
            dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x26c);
          }
        }
        else if (bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x27c);
          }
          else {
            dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x27c);
          }
        }
        else if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
          dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x23c);
        }
        else {
          dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x23c);
        }
LAB_82ee026c:
        dVar7 = (double)(float)(dVar6 + dVar7);
      }
    }
    else {
      if (param_3 != 2) goto LAB_82ee0274;
      if (uVar4 < 5) {
        bVar1 = uVar4 != 0;
        if (param_2 == 1 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x250);
          }
          else {
            dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x250);
          }
        }
        else if (param_2 == 2 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x260);
          }
          else {
            dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x260);
          }
        }
        else if (param_2 == 3 && bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x270);
          }
          else {
            dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x270);
          }
        }
        else if (bVar1) {
          if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
            iVar3 = DAT_83576fd0[1];
          }
          else {
            iVar3 = *DAT_83576fd0;
          }
          dVar6 = (double)*(float *)(iVar3 + 0x280);
        }
        else if ((DAT_83574902 == '\x01') || (DAT_83574902 == '\x02')) {
          dVar6 = (double)*(float *)(DAT_83576fd0[1] + 0x240);
        }
        else {
          dVar6 = (double)*(float *)(*DAT_83576fd0 + 0x240);
        }
        goto LAB_82ee026c;
      }
    }
  }
  iVar5 = iVar5 + 1;
LAB_82ee0274:
  if (iVar5 == 0) {
    return dVar7;
  }
  return (double)(float)(dVar7 / (double)(longlong)iVar5);
}

