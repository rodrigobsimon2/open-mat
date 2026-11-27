// rea decompile_all
// name: FUN_82d54648
// address: 0x82d54648
// body: available
// range: 0x82d54648-0x82d5477f inclusive
// range: 0x82d547a8-0x82d547ef inclusive
// range: 0x82d54818-0x82d54997 inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d54648(undefined8 param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  char cVar3;
  uint uVar4;
  uint uVar5;
  byte bVar6;
  double dVar7;
  undefined2 uStack_3a;
  
  iVar2 = FUN_82efc900();
  iVar1 = *(int *)(param_2 + 4);
  if (param_4 != 0) {
    func_0x82d53d10(iVar2,iVar1,**(undefined4 **)(param_3 + 0x50));
  }
  FUN_82d544f8(iVar2,iVar1);
  *(undefined1 *)(param_2 + 0xc) = 0;
  *(undefined1 *)(param_2 + 0xd) = 0;
  *(undefined1 *)(param_2 + 0xe) = 0;
  *(undefined1 *)(param_2 + 0xf) = 0;
  *(undefined1 *)(param_2 + 0x14) = 0xff;
  *(undefined1 *)(param_2 + 0x15) = 0xff;
  *(undefined1 *)(param_2 + 0x16) = 0xff;
  *(undefined1 *)(param_2 + 0x17) = 0;
  *(undefined2 *)(param_2 + 0x18) = 0xffff;
  *(undefined2 *)(param_2 + 0x1a) = 0xffff;
  *(undefined4 *)(param_2 + 0x1c) = 0xffffffff;
  *(undefined2 *)(param_2 + 0x24) = 0;
  *(undefined4 *)(param_2 + 0x10) = 0;
  *(undefined2 *)(param_2 + 0x26) = 0;
  *(undefined4 *)(param_2 + 0x28) = 0;
  *(uint *)(param_2 + 0x20) = *(uint *)(param_2 + 0x20) & 1;
  if (*(int *)(param_3 + 100) == 0) {
    *(undefined1 *)(param_2 + 0x14) = 0;
  }
  else if (DAT_8344ac98 != 0) {
    if (*(int *)(((uint)LZCOUNT(iVar1) >> 5) * 0x1b8 + DAT_8344ac98 + 0x489c) == 0) {
      *(undefined1 *)(param_2 + 0x14) = 1;
    }
    else {
      *(undefined1 *)(param_2 + 0x14) = 2;
    }
  }
  cVar3 = '\x02';
  *(char *)(param_2 + 0x15) = (char)*(undefined4 *)(param_3 + 0x70);
  *(byte *)(param_2 + 0x16) = *(byte *)(*(int *)(param_3 + 0x50) + 0x24) & 0x1f;
  switch(*(undefined4 *)(param_3 + 0x54)) {
  case 1:
  case 3:
  case 5:
  case 7:
  case 9:
    cVar3 = '\0';
    break;
  case 2:
  case 4:
  case 6:
  case 8:
  case 10:
    cVar3 = '\x01';
  }
  bVar6 = 3;
  *(byte *)(param_2 + 0x17) = cVar3 << 4 | *(byte *)(param_2 + 0x17) & 0xf;
  switch(*(undefined4 *)(param_3 + 0x54)) {
  case 1:
  case 2:
  case 5:
  case 6:
    bVar6 = 0;
    break;
  case 3:
  case 4:
  case 7:
  case 8:
    bVar6 = 1;
    break;
  case 9:
  case 10:
    bVar6 = 2;
  }
  *(byte *)(param_2 + 0x17) = bVar6 | cVar3 << 4;
  uVar4 = *(uint *)(param_3 + 0x78);
  if (uVar4 == 0) {
    *(undefined2 *)(param_2 + 0x18) = 2;
  }
  else if (uVar4 == 1) {
    *(undefined2 *)(param_2 + 0x18) = 1;
  }
  else if (uVar4 < 3) {
    *(undefined2 *)(param_2 + 0x18) = 0;
  }
  dVar7 = (double)func_0x82ef22f8(*(undefined4 *)(param_3 + 0x50));
  uStack_3a = (undefined2)(int)dVar7;
  *(undefined2 *)(param_2 + 0x1a) = uStack_3a;
  *(short *)(param_2 + 0x24) = (short)*(undefined4 *)(param_3 + 0x60);
  uVar4 = *(uint *)(param_2 + 0x20) | 0x10000000;
  if ((*(uint *)(*(int *)(param_3 + 0x50) + 0x70) & 2) == 0) {
    uVar4 = *(uint *)(param_2 + 0x20) & 0xefffffff;
  }
  *(uint *)(param_2 + 0x20) = uVar4;
  uVar5 = uVar4 | 0x2000000;
  if (*(int *)(param_3 + 0xbc) == 0) {
    uVar5 = uVar4 & 0xfdffffff;
  }
  *(uint *)(param_2 + 0x20) = uVar5;
  uVar4 = *(uint *)(param_2 + 0x20) | 0x4000000;
  if ((*(uint *)(*(int *)(param_3 + 0x50) + 0x20) & 2) == 0) {
    uVar4 = *(uint *)(param_2 + 0x20) & 0xfbffffff;
  }
  *(uint *)(param_2 + 0x20) = uVar4;
  uVar5 = uVar4 | 0x1000000;
  if (*(int *)(param_3 + 0xdc) == 0) {
    uVar5 = uVar4 & 0xfeffffff;
  }
  *(uint *)(param_2 + 0x20) = uVar5;
  uVar4 = *(uint *)(*(int *)(param_3 + 0x50) + 0x48);
  if ((uint)((int)(uVar4 << 0x10 | uVar4 >> 0x10) >> 0x1c) < 2) {
    *(uint *)(param_2 + 0x20) =
         ((int)uVar4 >> 0xc & 0xfU) << 0x14 | *(uint *)(param_2 + 0x20) & 0xff0fffff;
  }
  iVar2 = iVar1 * 0x4c8 + iVar2;
  *(char *)(param_2 + 0xc) = (char)*(undefined4 *)(iVar2 + 0xb04);
  if (*(int *)(iVar2 + 0xfb8) != 0) {
    *(byte *)(param_2 + 0xf) = *(byte *)(param_2 + 0xf) & 0xf | 0x10;
    *(char *)(param_2 + 0xd) = (char)*(undefined4 *)(iVar2 + 0xfbc);
  }
  if (*(int *)(iVar2 + 0xfc0) != 0) {
    *(byte *)(param_2 + 0xf) = *(byte *)(param_2 + 0xf) & 0xf0 | 1;
    *(char *)(param_2 + 0xe) = (char)*(undefined4 *)(iVar2 + 0xfc4);
  }
  if (*(int *)(iVar2 + 0xfc8) != 0) {
    *(uint *)(param_2 + 0x10) = *(uint *)(param_2 + 0x10) | 0x80000000;
  }
  return;
}

