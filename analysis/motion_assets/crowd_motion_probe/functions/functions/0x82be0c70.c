// rea decompile_all
// name: FUN_82be0c70
// address: 0x82be0c70
// body: available
// range: 0x82be0c70-0x82be0dc7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 42c9668b953dd8c6a058cae37f2c9e58938f441bcf50c85436f627914c1ac04f
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/crowd_motion_probe/seeds.tsv (sha256 ddec646c7ee172250834158abef9fe6e10802667f8b31b715b5a59902728f625: 73 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 72 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82be0c70(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar5;
  undefined8 uVar3;
  int *piVar6;
  ulonglong uVar4;
  undefined8 uVar7;
  undefined4 local_60;
  undefined4 local_5c [23];
  
  puVar5 = (undefined4 *)FUN_82efc8f8();
  uVar1 = puVar5[2];
  uVar3 = func_0x8279c6c8();
  func_0x8279d358(uVar1);
  piVar6 = (int *)FUN_82be03f0(DAT_8344add4);
  uVar1 = *(undefined4 *)*puVar5;
  local_5c[0] = 0;
  local_60 = 0xffffffff;
  uVar4 = func_0x827a4b28(uVar1,&local_60,0,local_5c);
  local_60 = 0xffffffff;
  func_0x827a4b28(uVar1,&local_60,0,local_5c);
  if ((uVar4 & 0xffffffff) != 0) {
    uVar7 = 0;
    func_0x82240908(0,piVar6,uVar4);
    (**(code **)(*piVar6 + 0x28))(uVar7,piVar6);
    func_0x82236e80(puVar5[1],piVar6);
  }
  iVar2 = DAT_8344add4;
  func_0x8324bda4();
  *(undefined4 *)(iVar2 + 0x1c) = 0;
  *(uint *)(iVar2 + 0x28) =
       *(uint *)(iVar2 + 0x28) & ~(1 << ((int)piVar6 - *(int *)(iVar2 + 0x24) >> 8 & 0x3fU));
  func_0x8324bdb4(iVar2);
  piVar6 = (int *)*puVar5;
  if (piVar6 != (int *)0x0) {
    if (piVar6[1] != 0) {
      if (*piVar6 != 0) {
        func_0x8279dfd0(*piVar6,0);
      }
      *piVar6 = 0;
    }
    func_0x8279dfd0(piVar6,1);
  }
  *puVar5 = 0;
  func_0x8279d358(uVar3);
  return;
}

