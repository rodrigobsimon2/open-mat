// rea decompile_all
// name: FUN_82c87670
// address: 0x82c87670
// body: available
// range: 0x82c87670-0x82c87c87 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 62273efd1d6d19f402b1f89bb743bc09be33161e1031d0fe1dc6787cfd9964b6
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82c87704 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c87c08 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x82c87c84 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/grappling_tables/consumers_probe/seeds.tsv (sha256 71a535732ec86d3e77e806ed172a903a0b6f353f6ac079fca1e79b39d34f1e90: 70 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 69 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82c87670(undefined8 param_1,longlong param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,longlong param_7,undefined8 param_8)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int *piVar12;
  ulonglong uVar11;
  int *piVar13;
  longlong lVar14;
  uint uVar15;
  int in_stack_00000054;
  int in_stack_0000005c;
  uint local_b0;
  int local_ac;
  uint local_a8;
  int local_a4;
  int local_a0;
  
  iVar5 = FUN_82efc8d0();
  iVar8 = (int)param_3;
  iVar7 = (int)param_2;
  if ((iVar7 != 0) && (iVar7 != 1)) {
    lVar14 = 0;
    do {
      FUN_82c87670(iVar5,lVar14,param_3,param_4,param_5,param_6,param_7,param_8);
      lVar14 = lVar14 + 1;
    } while ((int)lVar14 < 2);
    FUN_82efc920();
    return;
  }
  local_ac = 0;
  local_a0 = *(int *)((int)((param_2 + 7U & 0xffffffff) << 2) + iVar5);
  if (local_a0 < 1) {
    FUN_82efc920(in_stack_00000054);
    return;
  }
  local_a4 = (int)((param_2 + 9U & 0xffffffff) << 2);
  do {
    piVar13 = (int *)(local_ac * 0x10 + *(int *)(local_a4 + iVar5));
    uVar2 = piVar13[1];
    if (((uVar2 == 0) || (*(char *)(piVar13 + 1) == '\0')) ||
       (iVar6 = (int)param_5, *piVar13 != iVar6)) goto LAB_82c87be8;
    uVar15 = 1;
    local_b0 = uVar2;
    if (piVar13[3] == 0) {
      iVar9 = 0;
      iVar4 = *(int *)(((iVar7 == 0) + 7) * 4 + iVar5);
      if (0 < iVar4) {
        iVar10 = 0;
        do {
          piVar12 = (int *)(iVar10 + *(int *)(((iVar7 == 0) + 9) * 4 + iVar5));
          if ((((ulonglong)(uint)piVar12[1] != 0) && (*(char *)(piVar12 + 1) != '\0')) &&
             (*piVar12 == iVar6)) {
            uVar11 = (ulonglong)(uint)piVar12[1] - 0x4e303000;
            local_b0 = 0x41303600;
            if (((uVar11 != 0) && ((uVar11 & 0xffffffff) != 0x100)) &&
               (local_b0 = uVar2, (uVar11 & 0xffffffff) == 0x200)) {
              local_b0 = 0x41303700;
            }
            if (iVar8 == 0) {
              bVar1 = iVar7 == 1;
            }
            else {
              bVar1 = iVar7 == 0;
            }
            if (bVar1) goto LAB_82c87be8;
            if (((local_b0 == 0x4e303000) || (local_b0 == 0x4e303100)) || (local_b0 == 0x4e303200))
            {
              uVar15 = 0;
            }
            else {
              uVar15 = 1;
            }
            goto LAB_82c87928;
          }
          iVar9 = iVar9 + 1;
          iVar10 = iVar10 + 0x10;
        } while (iVar9 < iVar4);
      }
      uVar15 = (uint)(iVar8 == 0);
      if (((int)param_4 == 0) && (piVar13[2] != 0)) {
        uVar15 = (uint)(uVar15 == 0);
      }
LAB_82c87928:
      iVar6 = func_0x827a0308(&local_b0,0xffffffff8213bfc4,3);
      if (iVar6 != 0) {
        if ((((local_b0 == 0x41303000) || (local_b0 == 0x41303100)) ||
            (((local_b0 == 0x41303200 || ((local_b0 == 0x41303300 || (local_b0 == 0x42303600)))) ||
             ((local_b0 == 0x42313000 ||
              (((((((local_b0 == 0x53303000 || (local_b0 == 0x53303100)) || (local_b0 == 0x53303200)
                   ) || ((local_b0 == 0x53303300 || (local_b0 == 0x53303400)))) ||
                 (local_b0 == 0x53303500)) || ((local_b0 == 0x53303600 || (local_b0 == 0x53303700)))
                ) || (((local_b0 == 0x53303800 ||
                       (((local_b0 == 0x53303900 || (local_b0 == 0x53313000)) ||
                        (local_b0 == 0x53313100)))) ||
                      (((local_b0 == 0x53313200 || (local_b0 == 0x53313300)) ||
                       (local_b0 == 0x53323700)))))))))))) ||
           (((((local_b0 == 0x53313400 || (local_b0 == 0x53313500)) ||
              ((local_b0 == 0x53313600 ||
               (((local_b0 == 0x53313700 || (local_b0 == 0x53313800)) || (local_b0 == 0x53313900))))
              )) || ((local_b0 == 0x53323000 || (local_b0 == 0x53323100)))) ||
            ((local_b0 == 0x53323200 ||
             (((local_b0 == 0x53323300 || (local_b0 == 0x53323400)) ||
              ((local_b0 == 0x53323500 || (local_b0 == 0x53323600)))))))))) {
          uVar15 = 1;
        }
        iVar6 = piVar13[1];
        if (((iVar6 == 0x4e303000) || (iVar6 == 0x4e303100)) || (iVar6 == 0x4e303200)) {
          local_b0 = 0x4e303100;
        }
        if ((in_stack_0000005c == 0) && (0 < in_stack_00000054)) {
          iVar6 = 0;
          lVar14 = param_7;
          do {
            local_a8 = local_b0 & 0xffffff00;
            uVar2 = local_a8;
            local_a8 = *(uint *)(((int)param_6 - (int)param_7) + (int)(uint *)lVar14) & 0xffffff00;
            if ((local_a8 == uVar2) && (*(uint *)lVar14 == uVar15)) goto LAB_82c87be8;
            iVar6 = iVar6 + 1;
            lVar14 = lVar14 + 4;
          } while (iVar6 < in_stack_00000054);
        }
        if (in_stack_00000054 < (int)param_8) {
          iVar6 = in_stack_00000054 * 4;
          in_stack_00000054 = in_stack_00000054 + 1;
          *(uint *)(iVar6 + (int)param_6) = local_b0;
          *(uint *)(iVar6 + (int)param_7) = uVar15;
        }
      }
    }
    else if (iVar8 == 0) {
      if (iVar7 == 0) {
LAB_82c877f8:
        iVar9 = 0;
        iVar4 = *(int *)(((iVar7 == 0) + 7) * 4 + iVar5);
        if (0 < iVar4) {
          iVar10 = 0;
          do {
            piVar12 = (int *)(iVar10 + *(int *)(((iVar7 == 0) + 9) * 4 + iVar5));
            iVar3 = piVar12[1];
            if (((iVar3 != 0) && (*(char *)(piVar12 + 1) != '\0')) && (*piVar12 == iVar6)) {
              if ((piVar12[3] == 0) &&
                 (((iVar3 == 0x4e303000 || (iVar3 == 0x4e303100)) || (iVar3 == 0x4e303200)))) {
                local_b0 = 0x41303600;
                goto LAB_82c87928;
              }
              break;
            }
            iVar9 = iVar9 + 1;
            iVar10 = iVar10 + 0x10;
          } while (iVar9 < iVar4);
        }
        local_b0 = 0x41303200;
        goto LAB_82c87928;
      }
    }
    else if (iVar7 == 1) goto LAB_82c877f8;
LAB_82c87be8:
    local_ac = local_ac + 1;
    if (local_a0 <= local_ac) {
      FUN_82efc920(in_stack_00000054);
      return;
    }
  } while( true );
}

