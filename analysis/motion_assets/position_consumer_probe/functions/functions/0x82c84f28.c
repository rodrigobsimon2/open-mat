// rea decompile_all
// name: FUN_82c84f28
// address: 0x82c84f28
// body: available
// range: 0x82c84f28-0x82c852af inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 9415767a20e9e73bb6e4e09125494ea92571c60cad617515901528904eec86bb
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/position_consumer_probe/seeds.tsv (sha256 5faa5871d3c778d89d0bd42238f3e09d6e13a061cebe4a10963603d1dbcfefdb: 8 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 7 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_82c84f28(void)

{
  int iVar1;
  int iVar3;
  undefined8 uVar2;
  short *psVar4;
  short *psVar5;
  char cVar7;
  short sVar6;
  int iVar8;
  int iVar9;
  double dVar10;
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
  undefined4 local_168;
  undefined4 local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  undefined4 local_148;
  undefined4 local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  undefined4 local_120;
  undefined4 local_11c;
  undefined4 local_118;
  undefined4 local_114;
  undefined4 local_110;
  undefined4 local_10c;
  undefined4 local_108;
  undefined4 local_104;
  undefined4 local_100;
  undefined4 local_fc;
  undefined4 local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined4 local_ec;
  undefined4 local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  undefined4 local_dc;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined4 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  float local_90;
  undefined4 local_8c;
  undefined4 local_88;
  float local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  
  iVar3 = FUN_82efc8f8();
  if (*(int *)(iVar3 + 0x10) == 0) {
    iVar8 = *(int *)(iVar3 + 8);
  }
  else {
    iVar8 = *(int *)(iVar3 + 0xc);
  }
  iVar8 = *(int *)(iVar8 + 0x664);
  if (*(int *)(iVar3 + 0x10) == 0) {
    iVar9 = *(int *)(iVar3 + 0xc);
  }
  else {
    iVar9 = *(int *)(iVar3 + 8);
  }
  iVar9 = *(int *)(iVar9 + 0x664);
  if ((iVar8 < 0) || (9 < iVar8)) {
    iVar8 = 0;
  }
  else {
    iVar8 = *(int *)((iVar8 + 0x5f) * 4 + DAT_83574a08);
  }
  if ((iVar9 < 0) || (9 < iVar9)) {
    iVar9 = 0;
  }
  else {
    iVar9 = *(int *)((iVar9 + 0x5f) * 4 + DAT_83574a08);
  }
  iVar1 = *(int *)(iVar3 + 4);
  local_140 = *(undefined4 *)(iVar1 + 4);
  dVar10 = 0.0;
  local_130 = 0;
  local_13c = 2;
  local_124 = 0;
  local_138 = 0;
  local_134 = 0xffffffff;
  local_12c = 0;
  local_128 = 0;
  local_120 = 8;
  local_11c = 1;
  local_118 = 0;
  local_114 = 0xffffffff;
  local_110 = 0;
  local_10c = 0;
  local_108 = 0;
  local_104 = 0xffffffff;
  local_100 = 0xffffffff;
  local_fc = 0xffffffff;
  local_f8 = 0;
  local_f4 = 0;
  local_190 = *(undefined4 *)(iVar1 + 0x1c);
  local_180 = 0;
  local_174 = 0;
  local_18c = 2;
  local_188 = 0;
  local_184 = 0xffffffff;
  local_17c = 0;
  local_178 = 0;
  local_170 = 8;
  local_16c = 1;
  local_168 = 0;
  local_164 = 0xffffffff;
  local_160 = 0;
  local_15c = 0;
  local_158 = 0;
  local_154 = 0xffffffff;
  local_150 = 0xffffffff;
  local_14c = 0xffffffff;
  local_148 = 0;
  local_144 = 0;
  local_f0 = *(undefined4 *)(iVar1 + 4);
  local_e0 = 0;
  local_d4 = 0;
  local_ec = 2;
  local_e8 = 0;
  local_e4 = 0xffffffff;
  local_dc = 0;
  local_d8 = 0;
  local_d0 = 8;
  local_cc = 1;
  local_c8 = 0;
  local_c4 = 0xffffffff;
  local_c0 = 0;
  local_bc = 0;
  local_b8 = 0;
  local_b4 = 0xffffffff;
  local_b0 = 0xffffffff;
  local_ac = 0xffffffff;
  local_a8 = 0;
  local_a4 = 0;
  uVar2 = func_0x82b994e8(iVar8,&local_f0);
  psVar4 = (short *)func_0x82b99578(iVar8,uVar2);
  local_a0 = *(undefined4 *)(*(int *)(iVar3 + 4) + 0x1c);
  local_90 = (float)dVar10;
  local_84 = (float)dVar10;
  local_80 = 8;
  local_9c = 2;
  local_98 = 0;
  local_94 = 0xffffffff;
  local_8c = 0;
  local_88 = 0;
  local_7c = 1;
  local_78 = 0;
  local_74 = 0xffffffff;
  local_70 = 0;
  local_6c = 0;
  local_68 = 0;
  local_64 = 0xffffffff;
  local_60 = 0xffffffff;
  local_5c = 0xffffffff;
  local_58 = 0;
  local_54 = 0;
  uVar2 = func_0x82b994e8(iVar9,&local_a0);
  psVar5 = (short *)func_0x82b99578(iVar9,uVar2);
  if (((((psVar4 != (short *)0x0) && (psVar5 != (short *)0x0)) &&
       (cVar7 = func_0x82904660(iVar8 + 0x2dd4), cVar7 == '\0')) &&
      ((cVar7 = func_0x82904660(iVar9 + 0x2dd4), cVar7 == '\0' && (*(int *)(iVar8 + 0x3f04) == 0))))
     && (*(int *)(iVar9 + 0x3f04) == 0)) {
    cVar7 = func_0x82904660(&local_140);
    if (((cVar7 == '\0') || (iVar3 = func_0x82b9d0a8(iVar8,&local_140,0,0), iVar3 == 0)) &&
       ((cVar7 = func_0x82904660(&local_190), cVar7 == '\0' ||
        (iVar3 = func_0x82b9d0a8(iVar9,&local_190,0,0), iVar3 == 0)))) {
      sVar6 = entry(iVar8);
      if ((*psVar4 == sVar6) && (sVar6 = entry(iVar9), *psVar5 == sVar6)) {
        return 1;
      }
    }
    else {
      sVar6 = entry(iVar8);
      if ((*psVar4 == sVar6) || (sVar6 = entry(iVar9), *psVar5 == sVar6)) {
        return 1;
      }
    }
  }
  return 0;
}

