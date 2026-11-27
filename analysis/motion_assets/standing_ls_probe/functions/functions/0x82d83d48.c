// rea decompile_all
// name: FUN_82d83d48
// address: 0x82d83d48
// body: available
// range: 0x82d83d48-0x82d8413f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 5b489a343fee508b84f43cc9fefc0b21346b18e9a63425149929e3aa6fec67fd
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82d8413c to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_ls_probe/seeds.tsv (sha256 23bba5afdc26a51d9a08bf558a7158f2a0323b0a60f9018ba1cecc50446612bb: 16 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 15 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d83d48(undefined8 param_1,int *param_2,undefined8 param_3,int param_4)

{
  int *piVar1;
  char *pcVar3;
  int iVar4;
  longlong lVar2;
  int iVar5;
  short sVar6;
  uint uVar7;
  char cVar8;
  int *piVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  char local_e0 [4];
  undefined4 *local_dc;
  char local_d8 [8];
  ulonglong local_d0;
  char local_c8 [16];
  char local_b8 [184];
  
  pcVar3 = (char *)FUN_82efc8d0();
  func_0x82ef1160();
  iVar4 = func_0x82d70ff0(param_3);
  if (iVar4 == 0) {
    cVar8 = (char)param_4 + '0';
    if (9 < param_4) {
      cVar8 = (char)param_4 + '7';
    }
    *pcVar3 = cVar8;
    local_dc = &DAT_82150bd0;
    piVar9 = &DAT_82150bd8;
    dVar12 = 1.5707963705062866;
    do {
      iVar4 = (*(code *)piVar9[-2])((int)param_3);
      if (iVar4 != 0) {
        lVar2 = func_0x82d70fb0((int)param_3);
        iVar4 = *piVar9;
        iVar5 = (int)lVar2;
        if (iVar4 == 0) {
          if ((iVar5 < 4) || (7 < iVar5)) {
            pcVar3[4] = (char)lVar2 + '1';
          }
          else {
            piVar1 = (int *)*param_2;
            local_d0 = lVar2 + 1U & 3;
            dVar11 = (double)*(float *)(piVar1[0x109b] + 0x418);
            dVar10 = (double)(**(code **)(*piVar1 + 200))(piVar1);
            func_0x827a47f8((double)(float)((double)(float)((double)(longlong)local_d0 * dVar12 -
                                                           dVar11) - dVar10));
            builtin_strncpy(local_e0,"5678",4);
            iVar4 = func_0x82bc3f20();
            pcVar3[4] = local_e0[iVar4];
          }
          if (param_4 == 3) {
            iVar4 = func_0x82e3d1d8((ulonglong)*(uint *)(*param_2 + 0x6ee4) + 0x330);
            uVar7 = iVar4 + 2;
            pcVar3[2] = ((char)uVar7 -
                        (char)(((longlong)((int)uVar7 >> 3) +
                                (ulonglong)((int)uVar7 < 0 && (uVar7 & 7) != 0) & 0xffffffff) << 3))
                        + '1';
          }
          else if (param_4 == 0xe) {
            iVar4 = func_0x82e3d8b8((ulonglong)*(uint *)(*param_2 + 0x6ee4) + 0x330);
            uVar7 = iVar4 + 2;
            pcVar3[2] = ((char)uVar7 -
                        (char)(((longlong)((int)uVar7 >> 3) +
                                (ulonglong)((int)uVar7 < 0 && (uVar7 & 7) != 0) & 0xffffffff) << 3))
                        + 'A';
          }
          else if (param_4 == 0xd) {
            pcVar3[2] = '1';
          }
        }
        else if ((iVar4 == 1) || (iVar4 == 2)) {
          builtin_strncpy(local_b8,"937154628",9);
          pcVar3[((uint)LZCOUNT(iVar4 + -1) >> 5) + 2] = local_b8[iVar5];
        }
        else if ((iVar4 == 3) || (iVar4 == 4)) {
          builtin_strncpy(local_d8,"CDEFGHAB",8);
          pcVar3[((uint)LZCOUNT(iVar4 + -3) >> 5) + 2] = local_d8[iVar5];
        }
        else if (iVar4 == 5) {
          builtin_strncpy(local_c8,"937154628",9);
          cVar8 = local_c8[iVar5];
          pcVar3[2] = 'I';
          pcVar3[3] = cVar8;
        }
        pcVar3[1] = *(char *)(piVar9 + -1);
        if (*(char *)((int)piVar9 + -3) != -1) {
          pcVar3[*(char *)((int)piVar9 + -3)] = *(char *)((int)piVar9 + -2);
        }
        if (((param_4 != 3) && (pcVar3[3] == '0')) && (pcVar3[1] == '5')) {
          pcVar3[1] = '1';
        }
        if (param_4 == 0) {
          if (pcVar3[1] != '0') {
            if ((*param_2 == 0) ||
               (((sVar6 = func_0x82c5d490(), sVar6 != 4 && (sVar6 != 0xb)) &&
                ((sVar6 != 0xc && ((sVar6 != 0xd && (sVar6 != 0xe)))))))) {
              if ((pcVar3[2] != '3') && (pcVar3[2] != '7')) goto LAB_82d84114;
            }
            else {
              cVar8 = pcVar3[2];
              if (((cVar8 != '3') && (cVar8 != '7')) && (cVar8 != '9')) {
LAB_82d84114:
                pcVar3[2] = '0';
              }
            }
          }
        }
        else if (((param_4 == 3) && (pcVar3[1] != '0')) && (pcVar3[2] != '3')) {
          *pcVar3 = '0';
          goto LAB_82d84114;
        }
      }
      piVar9 = piVar9 + 3;
    } while ((int)piVar9 < (int)(local_dc + 0xa7));
  }
  FUN_82efc920(pcVar3);
  return;
}

