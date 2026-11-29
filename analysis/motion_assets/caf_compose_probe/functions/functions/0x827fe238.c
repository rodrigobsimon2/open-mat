// rea decompile_all
// name: FUN_827fe238
// address: 0x827fe238
// body: available
// range: 0x827fe238-0x827fe403 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4bc9be980707dbf9bb6e596ba9f06803705a1bfaa22e34cd07294929d6c76a92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_compose_probe/seeds.tsv (sha256 f1ef0f699bb8e740dc7306f490589f81a5bb0110cdb2966e174258f0778e86fd: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827fe238(void)

{
  uint uVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  float fVar5;
  uint *puVar8;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined4 uVar9;
  short sVar10;
  undefined8 local_a0;
  undefined8 local_98;
  longlong local_90;
  longlong local_88;
  int local_80;
  int iStack_7c;
  int local_78;
  int local_74;
  undefined4 local_70;
  undefined4 local_6c;
  int local_68;
  int local_64;
  undefined1 auStack_60 [8];
  int local_58;
  
  puVar8 = (uint *)FUN_82efc908();
  uVar1 = puVar8[1];
  uVar2 = puVar8[2];
  FUN_82efcac0(auStack_60,uVar1 + 0x28,0x2c);
  piVar3 = *(int **)(uVar1 + 0x94);
  if (piVar3 != (int *)0x0) {
    if ((~*puVar8 & 1) == 0) {
      local_98 = *(undefined8 *)(uVar1 + 0x80);
      local_a0 = *(undefined8 *)(uVar2 + 0x3c);
    }
    else {
      local_98 = *(undefined8 *)(uVar1 + 0x8c);
      local_a0 = *(undefined8 *)(uVar2 + 0x44);
    }
    sVar10 = *(short *)(uVar2 + 0x4c);
    if ((~*puVar8 & 1) != 0) {
      sVar10 = *(short *)(uVar2 + 0x50);
    }
    local_70 = 0;
    local_6c = 0;
    fVar5 = (float)(longlong)sVar10 / (float)(longlong)*(short *)(uVar2 + 0x4c);
    _local_80 = CONCAT44((int)((float)(longlong)*(int *)(local_58 + 0x20) * fVar5),
                         (int)((float)(longlong)*(int *)(local_58 + 0x24) * fVar5));
    local_78 = (int)((float)(longlong)*(int *)(local_58 + 0x28) * fVar5);
    local_88 = (longlong)local_78;
    local_74 = (int)((float)(longlong)*(int *)(local_58 + 0x2c) * fVar5);
    local_90 = (longlong)local_74;
    iVar4 = *piVar3;
    local_68 = local_78;
    local_64 = local_74;
    uVar6 = func_0x82801fa8(&local_a0);
    uVar7 = func_0x82801fa8(&local_98);
    uVar9 = (**(code **)(iVar4 + 0xc))(piVar3,uVar7,uVar6,0,&local_70,&local_80,1,1);
    *(undefined4 *)(uVar1 + 0x98) = uVar9;
  }
  return;
}

