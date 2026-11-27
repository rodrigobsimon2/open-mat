
void FUN_82eeb758(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar2 = FUN_82efc8f8();
  iVar1 = *(int *)(iVar2 + 0xa8);
  *(undefined4 *)(iVar1 + 4) = 0;
  *(undefined4 *)(iVar1 + 8) = 8;
  *(undefined4 *)(iVar1 + 0xc) = 0;
  *(undefined4 *)(iVar1 + 0x10) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(undefined4 *)(iVar1 + 0x98) = 0;
  *(undefined4 *)(iVar1 + 0x9c) = 0xffffffff;
  FUN_82efca20(iVar1 + 0x18,0,0x80);
  iVar1 = *(int *)(iVar2 + 0xa8);
  *(undefined4 *)(iVar1 + 4) = 1;
  *(undefined4 *)(iVar1 + 0x10) = 6;
  *(undefined4 *)(iVar1 + 8) = 8;
  func_0x8279fe68(iVar1 + 0x18,0x80,0xffffffff82160810);
  uVar3 = func_0x82b293c8(DAT_8344a8a8,*(undefined4 *)(iVar2 + 0xa8));
  iVar1 = *(int *)(iVar2 + 0xb0);
  *(undefined4 *)(iVar2 + 0xac) = uVar3;
  *(undefined4 *)(iVar1 + 4) = 0;
  *(undefined4 *)(iVar1 + 8) = 8;
  *(undefined4 *)(iVar1 + 0xc) = 0;
  *(undefined4 *)(iVar1 + 0x10) = 0xffffffff;
  *(undefined4 *)(iVar1 + 0x14) = 0;
  *(undefined4 *)(iVar1 + 0x98) = 0;
  *(undefined4 *)(iVar1 + 0x9c) = 0xffffffff;
  FUN_82efca20(iVar1 + 0x18,0,0x80);
  iVar1 = *(int *)(iVar2 + 0xb0);
  *(undefined4 *)(iVar1 + 4) = 1;
  *(undefined4 *)(iVar1 + 0x10) = 6;
  *(undefined4 *)(iVar1 + 8) = 8;
  func_0x8279fe68(iVar1 + 0x18,0x80,0xffffffff821607e4);
  uVar3 = func_0x82b293c8(DAT_8344a8a8,*(undefined4 *)(iVar2 + 0xb0));
  *(undefined4 *)(iVar2 + 0xb4) = uVar3;
  FUN_82efc948();
  return;
}

