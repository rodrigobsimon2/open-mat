// Ghidra pseudocode, not original source
// REA ev_706200324eccf91ead8418fcfc950c190000400f54fd10d7460a2deeb074b8ac

void entry(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar5;
  undefined2 uVar6;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined4 uVar7;
  double dVar8;
  undefined1 auStack_b0 [176];
  
  FUN_82efc908();
  iVar2 = iRam8344adc0;
  if ((((iRam835331a0 != 0) && (*(int *)(iRam835331a0 + 4) == 1)) && (iRam8344adc0 != 0)) &&
     ((iRam83574a08 != 0 && (*(int *)(iRam83574a08 + 0x17c) != 0)))) {
    iVar5 = func_0x82bd8168(iRam8344adc0,0);
    if (iVar5 != 0) {
      dVar8 = (double)func_0x82bd8158(iVar2,0x18);
      if ((int)dVar8 != 0) {
        if (*(uint *)(iRam833c80b4 + 0x18) < 0x38) {
          uVar7 = 0;
        }
        else {
          uVar7 = *(undefined4 *)(*(int *)(iRam833c80b4 + 0x1c) + 0xdc);
        }
        (**(code **)(*piRam83574980 + 0x10))(piRam83574980,uVar7,0);
        uVar1 = *(undefined4 *)(iRam83574a08 + 0x17c);
        uVar6 = func_0x82c5d3e8(*(undefined4 *)(iRam83574a08 + 0x180));
        uVar3 = func_0x82bfec20(uVar6);
        uVar6 = func_0x82c5d3e8(uVar1);
        uVar4 = func_0x82bfec20(uVar6);
        func_0x827a0878(auStack_b0,0x80,0xffffffff82156b58,uVar4,uVar3);
        iVar2 = *piRam83574980;
        uVar3 = func_0x822200f8(auStack_b0);
        (**(code **)(iVar2 + 8))
                  (0x4049000000000000,0x4059000000000000,0x4040000000000000,piRam83574980,uVar7,
                   *(code **)(iVar2 + 8),0xffffffff820c0000,0xffffffffffffffff,uVar3,
                   0xffffffff82000000,8);
        (**(code **)(*piRam83574980 + 0x14))(piRam83574980,uVar7);
      }
    }
  }
  FUN_82efc958();
  return;
}

