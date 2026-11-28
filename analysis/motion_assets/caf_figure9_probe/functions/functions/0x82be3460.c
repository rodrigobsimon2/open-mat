// rea decompile_all
// name: entry
// address: 0x82be3460
// body: available
// range: 0x82be3460-0x82be3bcb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 994a85c3fa77164c093267486bb7af61bb52cbfa66f84fcc97b6afa21728e0e1
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x82be3bc8 to 0x82efc938 FUN_82efc938 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure9_probe/seeds.tsv (sha256 d88fe49ddf4f7f0b98870f82aa8d96e80b86abbe1745e22b450116158502c622: 3 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 2 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,int param_2)

{
  char cVar1;
  char cVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined8 in_r0;
  int iVar5;
  undefined1 *puVar6;
  undefined4 uVar7;
  char *pcVar8;
  char *pcVar9;
  char *pcVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  undefined1 in_vs32 [16];
  undefined1 in_vs54 [16];
  undefined1 in_vs55 [16];
  undefined1 in_vs56 [16];
  undefined1 in_vs57 [16];
  undefined1 in_vs58 [16];
  undefined4 in_register_00010310;
  undefined4 in_register_00010330;
  undefined4 in_register_00010350;
  undefined4 in_register_00010370;
  undefined4 in_register_00010390;
  undefined4 in_register_000103b0;
  undefined4 in_register_000103d0;
  undefined4 in_register_000103f0;
  undefined1 auStack_120 [48];
  undefined1 auStack_f0 [16];
  undefined1 auStack_e0 [16];
  undefined1 auStack_d0 [16];
  undefined1 auStack_c0 [16];
  undefined1 auStack_b0 [16];
  undefined1 auStack_a0 [16];
  undefined1 auStack_90 [16];
  undefined1 auStack_80 [128];
  
  iVar5 = FUN_82efc8e8();
  iVar11 = *(int *)(*(int *)(iVar5 + 100) + 0xc);
  if (**(int **)(iVar11 + 0x20) < 0) {
    uVar7 = 0;
  }
  else {
    uVar7 = *(undefined4 *)(**(int **)(iVar11 + 0x20) * 4 + *(int *)(iVar11 + 8));
  }
  func_0x82605f70(0x3ff8000000000000,*(undefined4 *)(iVar11 + 0x14),*(undefined4 *)(iVar11 + 0x18),
                  uVar7);
  iVar11 = 0;
  if (0 < *(int *)(*(int *)(*(int *)(*(int *)(iVar5 + 100) + 0xc) + 0x2c) + 0x1c)) {
    iVar12 = 0;
    do {
      iVar13 = *(int *)(*(int *)(iVar5 + 100) + 0xc);
      iVar3 = *(int *)(*(int *)(iVar13 + 0x20) + iVar12);
      if (iVar3 < 0) {
        iVar13 = 0;
      }
      else {
        iVar13 = *(int *)(iVar3 * 4 + *(int *)(iVar13 + 8));
      }
      (**(code **)(*(int *)(iVar13 + 0xe0) + 0x24))(iVar13 + 0xe0,auStack_120);
      pcVar10 = (char *)(*(uint *)(iVar13 + 0x78) & 0xfffffffe);
      pcVar8 = PTR_s_Ragdoll_Bip_Head_83333f50;
      pcVar9 = pcVar10;
      do {
        cVar1 = *pcVar9;
        cVar2 = *pcVar8;
        if (cVar1 == '\0') break;
        pcVar9 = pcVar9 + 1;
        pcVar8 = pcVar8 + 1;
      } while (cVar1 == cVar2);
      iVar3 = (int)in_r0;
      pcVar8 = pcVar10;
      pcVar9 = PTR_s_Ragdoll_Bip_Neck_83333f4c;
      if (cVar1 == cVar2) {
        altv300_21(in_vs32,in_vs56);
        puVar6 = auStack_b0;
        puVar4 = (undefined4 *)((uint)(auStack_b0 + iVar3) & 0xfffffff0);
        *puVar4 = in_register_000103f0;
        puVar4[1] = in_register_000103f0;
        puVar4[2] = in_register_000103f0;
        puVar4[3] = in_register_000103f0;
LAB_82be3b58:
        func_0x824b4b30(auStack_120,puVar6);
      }
      else {
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_L_Clavicle_83333f54;
        if (cVar1 == cVar2) {
          altv300_21(in_vs32,in_vs57);
          puVar6 = auStack_80;
          puVar4 = (undefined4 *)((uint)(auStack_80 + iVar3) & 0xfffffff0);
          *puVar4 = in_register_000103d0;
          puVar4[1] = in_register_000103d0;
          puVar4[2] = in_register_000103d0;
          puVar4[3] = in_register_000103d0;
          goto LAB_82be3b58;
        }
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_R_Clavicle_83333f58;
        if (cVar1 == cVar2) {
LAB_82be3b44:
          altv300_21(in_vs32,in_vs55);
          puVar6 = auStack_a0;
          puVar4 = (undefined4 *)((uint)(auStack_a0 + iVar3) & 0xfffffff0);
          *puVar4 = in_register_00010310;
          puVar4[1] = in_register_00010310;
          puVar4[2] = in_register_00010310;
          puVar4[3] = in_register_00010310;
          goto LAB_82be3b58;
        }
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_L_UpperArm_83333f5c;
        if (cVar1 == cVar2) goto LAB_82be3b44;
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_R_UpperArm_83333f60;
        if (cVar1 == cVar2) {
LAB_82be3b2c:
          altv300_21(in_vs32,in_vs57);
          puVar6 = auStack_c0;
          puVar4 = (undefined4 *)((uint)(auStack_c0 + iVar3) & 0xfffffff0);
          *puVar4 = in_register_00010330;
          puVar4[1] = in_register_00010330;
          puVar4[2] = in_register_00010330;
          puVar4[3] = in_register_00010330;
          goto LAB_82be3b58;
        }
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_L_Forearm_83333f64;
        if (cVar1 == cVar2) goto LAB_82be3b2c;
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_R_Forearm_83333f68;
        if (cVar1 == cVar2) goto LAB_82be3b2c;
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_L_Hand_83333f6c;
        if (cVar1 == cVar2) goto LAB_82be3b2c;
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_R_Hand_83333f70;
        if (cVar1 == cVar2) goto LAB_82be3b2c;
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_L_Wrist_83333f7c;
        if (cVar1 == cVar2) goto LAB_82be3b2c;
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_R_Wrist_82136af7_1_83333f80;
        if (cVar1 == cVar2) goto LAB_82be3b2c;
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_Spine_83333f40;
        if (cVar1 == cVar2) goto LAB_82be3b2c;
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_Spine1_83333f44;
        if (cVar1 == cVar2) {
LAB_82be3b14:
          altv300_21(in_vs32,in_vs56);
          puVar6 = auStack_e0;
          puVar4 = (undefined4 *)((uint)(auStack_e0 + iVar3) & 0xfffffff0);
          *puVar4 = in_register_00010350;
          puVar4[1] = in_register_00010350;
          puVar4[2] = in_register_00010350;
          puVar4[3] = in_register_00010350;
          goto LAB_82be3b58;
        }
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_Spine2_83333f48;
        if (cVar1 == cVar2) goto LAB_82be3b14;
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_Pelvis_83333f1c;
        if (cVar1 == cVar2) goto LAB_82be3b14;
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_L_Thigh_83333f20;
        if (cVar1 == cVar2) goto LAB_82be3b14;
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_R_Thigh_83333f24;
        if (cVar1 == cVar2) {
LAB_82be3afc:
          in_vs55 = altv300_21(in_vs32,in_vs54);
          puVar6 = auStack_f0;
          puVar4 = (undefined4 *)((uint)(auStack_f0 + iVar3) & 0xfffffff0);
          *puVar4 = in_register_00010370;
          puVar4[1] = in_register_00010370;
          puVar4[2] = in_register_00010370;
          puVar4[3] = in_register_00010370;
          goto LAB_82be3b58;
        }
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_L_Calf_83333f28;
        if (cVar1 == cVar2) goto LAB_82be3afc;
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_R_Calf_83333f2c;
        if (cVar1 == cVar2) {
LAB_82be3ae4:
          in_vs57 = altv300_21(in_vs32,in_vs58);
          puVar6 = auStack_90;
          puVar4 = (undefined4 *)((uint)(auStack_90 + iVar3) & 0xfffffff0);
          *puVar4 = in_register_00010390;
          puVar4[1] = in_register_00010390;
          puVar4[2] = in_register_00010390;
          puVar4[3] = in_register_00010390;
          goto LAB_82be3b58;
        }
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_L_Ankle_83333f74;
        if (cVar1 == cVar2) goto LAB_82be3ae4;
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_R_Ankle_83333f78;
        if (cVar1 == cVar2) goto LAB_82be3ae4;
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_L_Foot_83333f30;
        if (cVar1 == cVar2) goto LAB_82be3ae4;
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_R_Foot_83333f34;
        if (cVar1 == cVar2) {
LAB_82be3acc:
          altv300_21(in_vs32,in_vs58);
          puVar6 = auStack_d0;
          puVar4 = (undefined4 *)((uint)(auStack_d0 + iVar3) & 0xfffffff0);
          *puVar4 = in_register_000103b0;
          puVar4[1] = in_register_000103b0;
          puVar4[2] = in_register_000103b0;
          puVar4[3] = in_register_000103b0;
          goto LAB_82be3b58;
        }
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = pcVar10;
        pcVar9 = PTR_s_Ragdoll_Bip_L_Toe0_83333f38;
        if (cVar1 == cVar2) goto LAB_82be3acc;
        do {
          cVar1 = *pcVar8;
          cVar2 = *pcVar9;
          if (cVar1 == '\0') break;
          pcVar8 = pcVar8 + 1;
          pcVar9 = pcVar9 + 1;
        } while (cVar1 == cVar2);
        pcVar8 = PTR_s_Ragdoll_Bip_R_Toe0_83333f3c;
        if (cVar1 == cVar2) goto LAB_82be3acc;
        do {
          cVar1 = *pcVar10;
          cVar2 = *pcVar8;
          if (cVar1 == '\0') break;
          pcVar10 = pcVar10 + 1;
          pcVar8 = pcVar8 + 1;
        } while (cVar1 == cVar2);
        if (cVar1 == cVar2) goto LAB_82be3acc;
      }
      func_0x825a2a50(iVar13,auStack_120);
      iVar11 = iVar11 + 1;
      iVar12 = iVar12 + 4;
    } while (iVar11 < *(int *)(*(int *)(*(int *)(*(int *)(iVar5 + 100) + 0xc) + 0x2c) + 0x1c));
  }
  if (param_2 != 0) {
    func_0x8324bda4(iVar5 + 8);
    *(undefined4 *)(iVar5 + 0x24) = 1;
  }
  *(undefined4 *)(iVar5 + 0x2c) = 0;
  *(undefined4 *)(iVar5 + 0x3c) = 7;
  if (param_2 != 0) {
    *(undefined4 *)(iVar5 + 0x24) = 0;
    func_0x8324bdb4(iVar5 + 8);
  }
  FUN_82efc938();
  return;
}

