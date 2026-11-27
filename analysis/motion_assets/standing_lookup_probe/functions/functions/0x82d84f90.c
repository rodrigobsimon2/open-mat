// rea decompile_all
// name: FUN_82d84f90
// address: 0x82d84f90
// body: available
// range: 0x82d84f90-0x82d85407 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: c8fbfae1d891b8da7dd8fc7d544db958ba7c177f762a5cc8ba907cf3cf77288d
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_lookup_probe/seeds.tsv (sha256 531dbe140b5c71a1b9d8847e1807a6b354462d484f03f8c31371101a6e115625: 11 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 10 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 *
FUN_82d84f90(undefined8 param_1,undefined8 param_2,undefined8 param_3,ulonglong param_4,
            undefined8 param_5,undefined8 param_6,undefined8 param_7,ulonglong param_8)

{
  int *piVar1;
  undefined4 *puVar2;
  undefined4 *puVar5;
  int iVar6;
  undefined8 uVar3;
  char cVar8;
  undefined8 uVar4;
  int iVar7;
  int *piVar9;
  undefined1 *puVar10;
  longlong lVar11;
  undefined1 *puVar12;
  longlong lVar13;
  int iVar14;
  int *piVar15;
  double dVar16;
  undefined1 auStack_1d8 [28];
  undefined4 local_1bc;
  undefined1 uStack_1b1;
  undefined1 local_1b0 [8];
  undefined4 local_1a8 [2];
  undefined4 local_1a0;
  undefined4 uStack_19c;
  undefined4 local_198;
  undefined4 uStack_194;
  undefined4 local_190;
  undefined4 uStack_18c;
  undefined4 local_188;
  undefined4 uStack_184;
  undefined4 local_180;
  undefined4 uStack_17c;
  undefined4 local_178;
  undefined4 uStack_174;
  undefined4 local_170;
  undefined4 uStack_16c;
  undefined4 local_168;
  undefined4 local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined1 auStack_150 [16];
  int local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined1 auStack_130 [16];
  undefined1 auStack_120 [80];
  undefined1 auStack_d0 [208];
  
  puVar5 = (undefined4 *)FUN_82efc8e4();
  iVar6 = FUN_82d70ff0(param_3);
  if ((iVar6 == 0) && (iVar6 = func_0x82d84a70(param_2,param_3,param_6), iVar6 == 0)) {
    local_1a8[0] = 0;
    dVar16 = 0.0;
    local_190 = 0;
    local_1a0 = 0;
    uStack_184 = 0;
    uStack_19c = 0;
    local_198 = 0;
    uStack_194 = 0xffffffff;
    uStack_18c = 0;
    local_188 = 0;
    local_180 = 8;
    uStack_17c = 1;
    local_178 = 0;
    uStack_174 = 0xffffffff;
    local_170 = 0;
    uStack_16c = 0;
    local_168 = 0;
    local_164 = 0xffffffff;
    local_160 = 0xffffffff;
    local_15c = 0xffffffff;
    local_158 = 0;
    local_154 = 0;
    func_0x82d847a8(*(undefined4 *)param_2,auStack_150);
    func_0x82d83d48(local_1b0,param_2,param_3,param_5);
    iVar6 = func_0x82ef1220(local_1b0);
    if (iVar6 == 0) {
      uVar3 = func_0x82d84de8(auStack_120,param_2,local_1b0,auStack_150,param_4,param_7,local_1a8);
      FUN_82efcac0(&local_1a0,uVar3,0x50);
    }
    cVar8 = func_0x82904660(&local_1a0);
    piVar9 = (int *)param_4;
    iVar6 = (int)param_5;
    if (cVar8 != '\0') {
      if ((param_4 & 0xffffffff) != 0) {
        *piVar9 = iVar6;
      }
      FUN_82efcac0(puVar5,&local_1a0,0x50);
      return puVar5;
    }
    if ((int)param_6 != 2) {
      uVar3 = FUN_82d71788(param_3);
      uVar4 = FUN_82d72a08(param_3);
      local_140 = func_0x82d721d8(uVar4,uVar3);
      local_13c = func_0x82d72308(param_3);
      local_138 = func_0x82d72278(param_3);
      local_134 = FUN_82d72a08(param_3);
      lVar13 = -1;
      piVar15 = &local_140;
      do {
        iVar7 = *piVar15;
        iVar14 = (int)lVar13;
        if (iVar7 != (int)param_3) {
          lVar11 = lVar13;
          piVar1 = piVar15;
          if (-1 < iVar14) {
            do {
              if (iVar7 == piVar1[-1]) goto LAB_82d85228;
              lVar11 = lVar11 + -1;
              piVar1 = piVar1 + -1;
            } while (-1 < lVar11);
          }
          iVar7 = func_0x82d83d48(auStack_130,param_2,iVar7,param_5);
          puVar12 = &uStack_1b1;
          puVar10 = (undefined1 *)(iVar7 + -1);
          lVar11 = 6;
          do {
            puVar10 = puVar10 + 1;
            puVar12 = puVar12 + 1;
            *puVar12 = *puVar10;
            lVar11 = lVar11 + -1;
          } while (lVar11 != 0);
          iVar7 = func_0x82ef1220(local_1b0);
          if (iVar7 == 0) {
            uVar3 = func_0x82d84de8(auStack_120,param_2,local_1b0,auStack_150,param_4,param_7,0);
            FUN_82efcac0(&local_1a0,uVar3,0x50);
          }
          cVar8 = func_0x82904660(&local_1a0);
          if (cVar8 != '\0') {
            if ((param_4 & 0xffffffff) != 0) {
              *piVar9 = iVar6;
            }
            FUN_82efcac0(puVar5,&local_1a0,0x50);
            return puVar5;
          }
        }
LAB_82d85228:
        lVar13 = lVar13 + 1;
        piVar15 = piVar15 + 1;
      } while (iVar14 + 2 < 4);
      if ((iVar6 != 0) && (iVar6 = func_0x82d84300(param_2,param_5), iVar6 != 0)) {
        if ((param_8 & 0xffffffff) == 0) {
          uVar3 = func_0x82d86ed0(auStack_d0,param_2,param_3,param_4,0,0,param_7,0);
          FUN_82efcac0(&local_1a0,uVar3,0x50);
          cVar8 = func_0x82904660(&local_1a0);
          if (cVar8 != '\0') {
            local_1bc = (int)param_7;
            FUN_82efcac0(auStack_1d8,&local_168,0x18);
            iVar6 = func_0x82d83c80(*(undefined4 *)param_2,CONCAT44(local_1a0,uStack_19c),
                                    CONCAT44(local_198,uStack_194),CONCAT44(local_190,uStack_18c),
                                    CONCAT44(local_188,uStack_184),CONCAT44(local_180,uStack_17c),
                                    CONCAT44(local_178,uStack_174),CONCAT44(local_170,uStack_16c));
            if (iVar6 != 0) {
              puVar5[4] = (float)dVar16;
              *puVar5 = 0;
              puVar5[7] = (float)dVar16;
              puVar5[1] = 0;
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
            FUN_82efcac0(puVar5,&local_1a0,0x50);
            return puVar5;
          }
        }
        else {
          puVar2 = (undefined4 *)param_8;
          puVar2[1] = (int)param_3;
          puVar2[2] = piVar9;
          *puVar2 = 1;
          puVar2[3] = 0;
          puVar2[4] = 0;
          puVar2[5] = (int)param_7;
        }
      }
    }
    puVar5[7] = (float)dVar16;
    puVar5[9] = 1;
    puVar5[4] = (float)dVar16;
    puVar5[8] = 8;
  }
  else {
    puVar5[4] = 0;
    puVar5[7] = 0;
    puVar5[8] = 8;
    puVar5[9] = 1;
  }
  puVar5[0x13] = 0;
  puVar5[0x12] = 0;
  puVar5[0x11] = 0xffffffff;
  puVar5[0x10] = 0xffffffff;
  puVar5[0xf] = 0xffffffff;
  puVar5[0xe] = 0;
  puVar5[0xd] = 0;
  puVar5[0xc] = 0;
  puVar5[0xb] = 0xffffffff;
  puVar5[10] = 0;
  puVar5[6] = 0;
  puVar5[5] = 0;
  puVar5[3] = 0xffffffff;
  puVar5[2] = 0;
  puVar5[1] = 0;
  *puVar5 = 0;
  return puVar5;
}

