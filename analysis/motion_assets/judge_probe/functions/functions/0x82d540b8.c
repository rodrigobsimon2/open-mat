// rea decompile_all
// name: FUN_82d540b8
// address: 0x82d540b8
// body: available
// range: 0x82d540b8-0x82d54177 inclusive
// range: 0x82d541a0-0x82d541e7 inclusive
// range: 0x82d54210-0x82d5438b inclusive
// non_contiguous: true
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 1945f64a16401259f61a57e419174424a791ab562a1a1c6855798f4376f8583c
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/judge_probe/seeds.tsv (sha256 5e34de46791e76b5b87673b4b1c1927064912f064fe74f5c76ab335ba4761db6: 64 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 63 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82d540b8(undefined8 param_1,int param_2,int param_3)

{
  undefined2 uVar2;
  int iVar1;
  char cVar5;
  uint uVar3;
  uint uVar4;
  byte bVar6;
  double dVar7;
  undefined2 uStack_2a;
  
  FUN_82efc90c();
  *(undefined4 *)(param_2 + 8) = **(undefined4 **)(param_3 + 0x50);
  if (*(int *)(param_3 + 100) == 0) {
    *(undefined1 *)(param_2 + 0xc) = 0;
  }
  else if (DAT_8344ac98 != 0) {
    if (*(int *)(((uint)LZCOUNT(*(undefined4 *)(param_2 + 4)) >> 5) * 0x1b8 + DAT_8344ac98 + 0x489c)
        == 0) {
      *(undefined1 *)(param_2 + 0xc) = 1;
    }
    else {
      *(undefined1 *)(param_2 + 0xc) = 2;
    }
  }
  cVar5 = '\x02';
  *(char *)(param_2 + 0xd) = (char)*(undefined4 *)(param_3 + 0x70);
  *(byte *)(param_2 + 0xe) = *(byte *)(*(int *)(param_3 + 0x50) + 0x24) & 0x1f;
  switch(*(undefined4 *)(param_3 + 0x54)) {
  case 1:
  case 3:
  case 5:
  case 7:
  case 9:
    cVar5 = '\0';
    break;
  case 2:
  case 4:
  case 6:
  case 8:
  case 10:
    cVar5 = '\x01';
  }
  bVar6 = 3;
  *(byte *)(param_2 + 0xf) = cVar5 << 4 | *(byte *)(param_2 + 0xf) & 0xf;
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
  *(byte *)(param_2 + 0xf) = bVar6 | cVar5 << 4;
  uVar4 = *(uint *)(param_3 + 0x78);
  if (uVar4 == 0) {
    *(undefined2 *)(param_2 + 0x10) = 2;
  }
  else if (uVar4 == 1) {
    *(undefined2 *)(param_2 + 0x10) = 1;
  }
  else if (uVar4 < 3) {
    *(undefined2 *)(param_2 + 0x10) = 0;
  }
  dVar7 = (double)func_0x82ef22f8(*(undefined4 *)(param_3 + 0x50));
  uStack_2a = (undefined2)(int)dVar7;
  *(undefined2 *)(param_2 + 0x12) = uStack_2a;
  *(short *)(param_2 + 0x1c) = (short)*(undefined4 *)(param_3 + 0x60);
  uVar4 = *(uint *)(param_2 + 0x18) | 0x10000000;
  if ((*(uint *)(*(int *)(param_3 + 0x50) + 0x70) & 2) == 0) {
    uVar4 = *(uint *)(param_2 + 0x18) & 0xefffffff;
  }
  *(uint *)(param_2 + 0x18) = uVar4;
  uVar3 = uVar4 | 0x2000000;
  if (*(int *)(param_3 + 0xbc) == 0) {
    uVar3 = uVar4 & 0xfdffffff;
  }
  *(uint *)(param_2 + 0x18) = uVar3;
  uVar4 = *(uint *)(param_2 + 0x18) | 0x4000000;
  if ((*(uint *)(*(int *)(param_3 + 0x50) + 0x20) & 2) == 0) {
    uVar4 = *(uint *)(param_2 + 0x18) & 0xfbffffff;
  }
  *(uint *)(param_2 + 0x18) = uVar4;
  if ((DAT_8335d4a0 != 0) && (DAT_83577ba8 != 0)) {
    uVar2 = func_0x822f8e98(*(undefined4 *)(DAT_8335d4a0 + 0x3c));
    iVar1 = func_0x82ef4478(DAT_83577ba8,uVar2,**(undefined4 **)(param_3 + 0x50));
    if (iVar1 != 0) {
      *(uint *)(param_2 + 0x18) = *(uint *)(param_2 + 0x18) | 0x1000000;
    }
  }
  uVar4 = *(uint *)(param_2 + 0x18) | 0x800000;
  if (*(int *)(param_3 + 0xdc) == 0) {
    uVar4 = *(uint *)(param_2 + 0x18) & 0xff7fffff;
  }
  *(uint *)(param_2 + 0x18) = uVar4;
  uVar4 = *(uint *)(*(int *)(param_3 + 0x50) + 0x48);
  if ((uint)((int)(uVar4 << 0x10 | uVar4 >> 0x10) >> 0x1c) < 2) {
    *(uint *)(param_2 + 0x18) =
         ((int)uVar4 >> 0xc & 0xfU) << 0x13 | *(uint *)(param_2 + 0x18) & 0xff87ffff;
  }
  *(uint *)(param_2 + 0x18) =
       (*(uint *)(param_3 + 0x5c) & 0xf) << 7 | *(uint *)(param_2 + 0x18) & 0xfffff87f;
  return;
}

