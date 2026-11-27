// rea decompile_all
// name: FUN_82d5f280
// address: 0x82d5f280
// body: available
// range: 0x82d5f280-0x82d5f2f7 inclusive
// range: 0x82d5f330-0x82d5f467 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 6b7a52a68d8eac4bf8c9200f30f53264d1c3f25e65579a8452763d41d205cef2
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_anim_probe/seeds.tsv (sha256 bdb20795c89667fd1e58a7f26c534917c6352fe209d31f622f6aedf2b1f24e8e: 50 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 49 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d5f280(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar1;
  undefined1 *puVar2;
  undefined8 uVar3;
  int iVar4;
  int local_140;
  int local_13c;
  undefined4 local_138;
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
  undefined1 auStack_60 [16];
  undefined1 auStack_50 [16];
  undefined1 auStack_40 [64];
  
  iVar1 = FUN_82efc908();
  *(int *)(iVar1 + 4) = (int)param_2;
  FUN_82d5f198((int *)(iVar1 + 8),param_3);
  iVar4 = 0;
  local_140 = 0;
  local_13c = 0;
  local_138 = 0;
  FUN_82d5e220(&local_140,10);
  do {
    if (local_140 != local_13c) {
      local_13c = local_140;
    }
    switch(iVar4) {
    case 0:
      uVar3 = 0;
      puVar2 = auStack_b0;
      break;
    case 1:
      uVar3 = 1;
      puVar2 = auStack_40;
      break;
    case 2:
      uVar3 = 2;
      puVar2 = auStack_110;
      break;
    case 3:
      uVar3 = 3;
      puVar2 = auStack_70;
      break;
    case 4:
      uVar3 = 4;
      puVar2 = auStack_f0;
      break;
    case 5:
      uVar3 = 5;
      puVar2 = auStack_90;
      break;
    case 6:
      uVar3 = FUN_82d5dfb8(auStack_d0,iVar1,8,param_2);
      FUN_82d5e4b0(&local_140,uVar3);
      uVar3 = 0xe;
      puVar2 = auStack_50;
      break;
    case 7:
      uVar3 = 6;
      puVar2 = auStack_130;
      break;
    case 8:
      uVar3 = FUN_82d5dfb8(auStack_120,iVar1,9,param_2);
      FUN_82d5e4b0(&local_140,uVar3);
      uVar3 = 0xf;
      puVar2 = auStack_100;
      break;
    case 9:
      uVar3 = 7;
      puVar2 = auStack_e0;
      break;
    case 10:
      uVar3 = 10;
      puVar2 = auStack_c0;
      break;
    case 0xb:
      uVar3 = 0xb;
      puVar2 = auStack_a0;
      break;
    case 0xc:
      uVar3 = 0xc;
      puVar2 = auStack_80;
      break;
    case 0xd:
      uVar3 = 0xd;
      puVar2 = auStack_60;
      break;
    default:
      goto switchD_82d5f2f4_default;
    }
    uVar3 = FUN_82d5dfb8(puVar2,iVar1,uVar3,param_2);
    FUN_82d5e4b0(&local_140,uVar3);
switchD_82d5f2f4_default:
    FUN_82d5e610(iVar4 * 0x10 + *(int *)(iVar1 + 8),&local_140);
    iVar4 = iVar4 + 1;
    if (0xd < iVar4) {
      if (local_140 != 0) {
        func_0x8279dfd0(local_140,1);
      }
      return;
    }
  } while( true );
}

