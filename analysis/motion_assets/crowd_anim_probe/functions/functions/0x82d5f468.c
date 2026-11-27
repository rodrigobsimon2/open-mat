// rea decompile_all
// name: FUN_82d5f468
// address: 0x82d5f468
// body: available
// range: 0x82d5f468-0x82d5f4eb inclusive
// range: 0x82d5f5a4-0x82d60083 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82d5f468(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  uint uVar1;
  int iVar3;
  undefined8 uVar2;
  undefined4 *puVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *local_3c0;
  undefined4 *local_3bc;
  undefined4 local_3b8;
  undefined1 auStack_3b0 [2];
  undefined1 local_3ae;
  undefined4 local_3ac;
  undefined4 local_3a8;
  undefined1 auStack_3a0 [16];
  undefined1 auStack_390 [16];
  undefined1 auStack_380 [16];
  undefined1 auStack_370 [16];
  undefined1 auStack_360 [16];
  undefined1 auStack_350 [16];
  undefined1 auStack_340 [16];
  undefined1 auStack_330 [16];
  undefined1 auStack_320 [16];
  undefined1 auStack_310 [16];
  undefined1 auStack_300 [16];
  undefined1 auStack_2f0 [16];
  undefined1 auStack_2e0 [16];
  undefined1 auStack_2d0 [16];
  undefined1 auStack_2c0 [16];
  undefined1 auStack_2b0 [16];
  undefined1 auStack_2a0 [16];
  undefined1 auStack_290 [16];
  undefined1 auStack_280 [16];
  undefined1 auStack_270 [16];
  undefined1 auStack_260 [16];
  undefined1 auStack_250 [16];
  undefined1 auStack_240 [16];
  undefined1 auStack_230 [16];
  undefined1 auStack_220 [16];
  undefined1 auStack_210 [16];
  undefined1 auStack_200 [16];
  undefined1 auStack_1f0 [16];
  undefined1 auStack_1e0 [16];
  undefined1 auStack_1d0 [16];
  undefined1 auStack_1c0 [16];
  undefined1 auStack_1b0 [16];
  undefined1 auStack_1a0 [16];
  undefined1 auStack_190 [16];
  undefined1 auStack_180 [16];
  undefined1 auStack_170 [16];
  undefined1 auStack_160 [16];
  undefined1 auStack_150 [16];
  undefined1 auStack_140 [16];
  undefined1 auStack_130 [16];
  undefined1 auStack_120 [16];
  undefined1 auStack_110 [16];
  undefined1 auStack_100 [16];
  undefined1 auStack_f0 [16];
  undefined1 auStack_e0 [16];
  undefined1 auStack_d0 [16];
  undefined1 auStack_c0 [16];
  undefined1 auStack_b0 [16];
  undefined1 auStack_a0 [16];
  undefined1 auStack_90 [16];
  undefined1 auStack_80 [16];
  undefined1 auStack_70 [16];
  undefined1 auStack_60 [96];
  
  iVar3 = FUN_82efc8f4();
  *(int *)(iVar3 + 4) = (int)param_2;
  FUN_82d5f198((int *)(iVar3 + 8),param_3);
  local_3c0 = (undefined4 *)0x0;
  local_3bc = (undefined4 *)0x0;
  local_3b8 = 0;
  FUN_82d5e220(&local_3c0,10);
  iVar5 = 0;
  puVar6 = local_3c0;
  do {
    if (puVar6 != local_3bc) {
      local_3bc = puVar6;
    }
    switch(iVar5) {
    case 0:
      uVar2 = FUN_82d5dfb8(auStack_130,iVar3,0x1f,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 1:
      uVar2 = FUN_82d5dfb8(auStack_60,iVar3,0x20,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 2:
      uVar2 = FUN_82d5dfb8(auStack_1f0,iVar3,0x21,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 3:
      uVar2 = FUN_82d5dfb8(auStack_370,iVar3,0x22,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 4:
      uVar2 = FUN_82d5dfb8(auStack_90,iVar3,0x23,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 5:
      uVar2 = FUN_82d5dfb8(auStack_350,iVar3,0x24,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 6:
      uVar2 = FUN_82d5dfb8(auStack_1d0,iVar3,0x25,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 7:
      uVar2 = FUN_82d5dfb8(auStack_330,iVar3,0x26,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 8:
      uVar2 = FUN_82d5dfb8(auStack_110,iVar3,0x27,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 9:
      uVar2 = FUN_82d5dfb8(auStack_310,iVar3,0x28,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 10:
      uVar2 = FUN_82d5dfb8(auStack_1b0,iVar3,0x29,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0xb:
      uVar2 = FUN_82d5dfb8(auStack_2f0,iVar3,0x2a,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0xc:
      uVar2 = FUN_82d5dfb8(auStack_b0,iVar3,0x2b,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0xd:
      uVar2 = FUN_82d5dfb8(auStack_2d0,iVar3,0x2c,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0xe:
      uVar2 = FUN_82d5dfb8(auStack_190,iVar3,0x2e,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0xf:
      uVar2 = FUN_82d5dfb8(auStack_2b0,iVar3,0x30,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x10:
      uVar2 = FUN_82d5dfb8(auStack_f0,iVar3,0x32,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x11:
      uVar2 = FUN_82d5dfb8(auStack_290,iVar3,0x2d,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x12:
      uVar2 = FUN_82d5dfb8(auStack_170,iVar3,0x2f,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x13:
      uVar2 = FUN_82d5dfb8(auStack_270,iVar3,0x31,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x14:
      uVar2 = FUN_82d5dfb8(auStack_70,iVar3,0x33,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x15:
      uVar2 = FUN_82d5dfb8(auStack_250,iVar3,0x34,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x16:
      uVar2 = FUN_82d5dfb8(auStack_150,iVar3,0x35,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x17:
      uVar2 = FUN_82d5dfb8(auStack_230,iVar3,0x19,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x18:
      uVar2 = FUN_82d5dfb8(auStack_d0,iVar3,0x1a,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x19:
      uVar2 = FUN_82d5dfb8(auStack_210,iVar3,0x1b,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x1a:
      uVar2 = FUN_82d5dfb8(auStack_3a0,iVar3,0x1c,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x1b:
      uVar2 = FUN_82d5dfb8(auStack_390,iVar3,0x1d,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x1c:
      uVar2 = FUN_82d5dfb8(auStack_380,iVar3,0x1e,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x1d:
      uVar2 = FUN_82d5dfb8(auStack_360,iVar3,0x10,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x1e:
      uVar2 = FUN_82d5dfb8(auStack_340,iVar3,0x11,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x1f:
      uVar2 = FUN_82d5dfb8(auStack_320,iVar3,0x12,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x20:
      uVar2 = FUN_82d5dfb8(auStack_300,iVar3,0x13,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x21:
      uVar2 = FUN_82d5dfb8(auStack_2e0,iVar3,0x14,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x22:
      uVar2 = FUN_82d5dfb8(auStack_2c0,iVar3,0x15,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x23:
      uVar2 = FUN_82d5dfb8(auStack_2a0,iVar3,0x16,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x24:
      uVar2 = FUN_82d5dfb8(auStack_280,iVar3,0x17,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x25:
      FUN_82d5dfb8(auStack_3b0,iVar3,0x18,param_2);
      local_3ae = 0;
      local_3ac = 0;
      local_3a8 = 1;
      FUN_82d5e4b0(&local_3c0,auStack_3b0);
      puVar6 = local_3c0;
      break;
    case 0x26:
      FUN_82d5e390(&local_3c0,2);
      puVar6 = local_3c0;
      uVar1 = ((int)local_3bc - (int)local_3c0) / 0xc;
      if (uVar1 == 0) {
        func_0x823cae30(0xffffffff8213303c);
      }
      else {
        puVar4 = (undefined4 *)FUN_82d5dfb8(auStack_260,iVar3,0x38,param_2);
        *puVar6 = *puVar4;
        puVar6[1] = puVar4[1];
        puVar6[2] = puVar4[2];
        if (1 < uVar1) {
          puVar4 = (undefined4 *)FUN_82d5dfb8(auStack_240,iVar3,0x3c,param_2);
          puVar6[3] = *puVar4;
          puVar6[4] = puVar4[1];
          puVar6[5] = puVar4[2];
          break;
        }
      }
      func_0x823cae30(0xffffffff8213303c);
LAB_82d5ffe8:
      func_0x823cae30(0xffffffff8213303c);
      goto LAB_82d5fff4;
    case 0x27:
      FUN_82d5e390(&local_3c0,2);
      puVar6 = local_3c0;
      uVar1 = ((int)local_3bc - (int)local_3c0) / 0xc;
      if (uVar1 == 0) goto LAB_82d5ffe8;
      puVar4 = (undefined4 *)FUN_82d5dfb8(auStack_220,iVar3,0x3b,param_2);
      *puVar6 = *puVar4;
      puVar6[1] = puVar4[1];
      puVar6[2] = puVar4[2];
      if (1 < uVar1) {
        puVar4 = (undefined4 *)FUN_82d5dfb8(auStack_200,iVar3,0x3a,param_2);
        puVar6[3] = *puVar4;
        puVar6[4] = puVar4[1];
        puVar6[5] = puVar4[2];
        break;
      }
LAB_82d5fff4:
      func_0x823cae30(0xffffffff8213303c);
LAB_82d60000:
      func_0x823cae30(0xffffffff8213303c);
LAB_82d6000c:
      func_0x823cae30(0xffffffff8213303c);
LAB_82d60018:
      func_0x823cae30(0xffffffff8213303c);
LAB_82d60024:
      func_0x823cae30(0xffffffff8213303c);
LAB_82d60030:
      func_0x823cae30(0xffffffff8213303c);
LAB_82d6003c:
      func_0x823cae30(0xffffffff8213303c);
LAB_82d60048:
      func_0x823cae30(0xffffffff8213303c);
LAB_82d60054:
      func_0x823cae30(0xffffffff8213303c);
LAB_82d60060:
      func_0x823cae30(0xffffffff8213303c);
LAB_82d6006c:
      func_0x823cae30(0xffffffff8213303c);
LAB_82d60078:
      func_0x823cae30(0xffffffff8213303c);
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    case 0x28:
      uVar2 = FUN_82d5dfb8(auStack_1e0,iVar3,0x39,param_2);
      FUN_82d5e4b0(&local_3c0,uVar2);
      puVar6 = local_3c0;
      break;
    case 0x29:
      FUN_82d5e390(&local_3c0,2);
      puVar6 = local_3c0;
      uVar1 = ((int)local_3bc - (int)local_3c0) / 0xc;
      if (uVar1 == 0) goto LAB_82d60000;
      puVar4 = (undefined4 *)FUN_82d5dfb8(auStack_1c0,iVar3,0x3d,param_2);
      *puVar6 = *puVar4;
      puVar6[1] = puVar4[1];
      puVar6[2] = puVar4[2];
      if (1 < uVar1) {
        puVar4 = (undefined4 *)FUN_82d5dfb8(auStack_1a0,iVar3,0x40,param_2);
        puVar6[3] = *puVar4;
        puVar6[4] = puVar4[1];
        puVar6[5] = puVar4[2];
        break;
      }
      goto LAB_82d6000c;
    case 0x2a:
      FUN_82d5e390(&local_3c0,2);
      puVar6 = local_3c0;
      uVar1 = ((int)local_3bc - (int)local_3c0) / 0xc;
      if (uVar1 == 0) goto LAB_82d60018;
      puVar4 = (undefined4 *)FUN_82d5dfb8(auStack_180,iVar3,0x3e,param_2);
      *puVar6 = *puVar4;
      puVar6[1] = puVar4[1];
      puVar6[2] = puVar4[2];
      if (1 < uVar1) {
        puVar4 = (undefined4 *)FUN_82d5dfb8(auStack_160,iVar3,0x3f,param_2);
        puVar6[3] = *puVar4;
        puVar6[4] = puVar4[1];
        puVar6[5] = puVar4[2];
        break;
      }
      goto LAB_82d60024;
    case 0x2b:
      FUN_82d5e390(&local_3c0,2);
      puVar6 = local_3c0;
      uVar1 = ((int)local_3bc - (int)local_3c0) / 0xc;
      if (uVar1 == 0) goto LAB_82d60030;
      puVar4 = (undefined4 *)FUN_82d5dfb8(auStack_140,iVar3,0x41,param_2);
      *puVar6 = *puVar4;
      puVar6[1] = puVar4[1];
      puVar6[2] = puVar4[2];
      if (1 < uVar1) {
        puVar4 = (undefined4 *)FUN_82d5dfb8(auStack_120,iVar3,0x42,param_2);
        puVar6[3] = *puVar4;
        puVar6[4] = puVar4[1];
        puVar6[5] = puVar4[2];
        break;
      }
      goto LAB_82d6003c;
    case 0x2c:
      FUN_82d5e390(&local_3c0,2);
      puVar6 = local_3c0;
      uVar1 = ((int)local_3bc - (int)local_3c0) / 0xc;
      if (uVar1 == 0) goto LAB_82d60048;
      puVar4 = (undefined4 *)FUN_82d5dfb8(auStack_100,iVar3,0x43,param_2);
      *puVar6 = *puVar4;
      puVar6[1] = puVar4[1];
      puVar6[2] = puVar4[2];
      if (1 < uVar1) {
        puVar4 = (undefined4 *)FUN_82d5dfb8(auStack_e0,iVar3,0x44,param_2);
        puVar6[3] = *puVar4;
        puVar6[4] = puVar4[1];
        puVar6[5] = puVar4[2];
        break;
      }
      goto LAB_82d60054;
    case 0x2d:
      FUN_82d5e390(&local_3c0,3);
      puVar6 = local_3c0;
      uVar1 = ((int)local_3bc - (int)local_3c0) / 0xc;
      if (uVar1 == 0) goto LAB_82d60060;
      puVar4 = (undefined4 *)FUN_82d5dfb8(auStack_c0,iVar3,0x45,param_2);
      *puVar6 = *puVar4;
      puVar6[1] = puVar4[1];
      puVar6[2] = puVar4[2];
      if (1 < uVar1) {
        puVar4 = (undefined4 *)FUN_82d5dfb8(auStack_a0,iVar3,0x46,param_2);
        puVar6[3] = *puVar4;
        puVar6[4] = puVar4[1];
        puVar6[5] = puVar4[2];
        if (uVar1 < 3) goto LAB_82d60078;
        puVar4 = (undefined4 *)FUN_82d5dfb8(auStack_80,iVar3,0x47,param_2);
        puVar6[6] = *puVar4;
        puVar6[7] = puVar4[1];
        puVar6[8] = puVar4[2];
        break;
      }
      goto LAB_82d6006c;
    }
    FUN_82d5e610(iVar5 * 0x10 + *(int *)(iVar3 + 8),&local_3c0);
    iVar5 = iVar5 + 1;
    if (0x2d < iVar5) {
      if (puVar6 != (undefined4 *)0x0) {
        func_0x8279dfd0(puVar6,1);
      }
      return;
    }
  } while( true );
}

