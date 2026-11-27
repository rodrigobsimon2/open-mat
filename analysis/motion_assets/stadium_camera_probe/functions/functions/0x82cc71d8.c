// rea decompile_all
// name: FUN_82cc71d8
// address: 0x82cc71d8
// body: available
// range: 0x82cc71d8-0x82cc72ff inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 901ec8eb8c8b13d8ccd8bad92f6db00f4f27ab759021f4c431e9ae225b0f984b
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/stadium_camera_probe/seeds.tsv (sha256 767e25c3378249a538b8771c0be7921fbc353dcdfe2cdf061b7eb5509f7cede0: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82cc71d8(void)

{
  uint uVar1;
  uint uVar2;
  int iVar6;
  int iVar7;
  undefined8 uVar3;
  ulonglong uVar4;
  int *piVar8;
  undefined8 uVar5;
  undefined *local_130;
  undefined1 local_12c;
  
  iVar6 = FUN_82efc908();
  iVar7 = func_0x82b32140(DAT_8344a8b8);
  if (iVar7 != 0) {
    uVar3 = func_0x82b32140(DAT_8344a8b8);
    func_0x82bf4480(uVar3,1);
  }
  func_0x82cc6e90(iVar6);
  uVar1 = *(uint *)(iVar6 + 0x430);
  local_130 = &DAT_82003d9c;
  local_12c = 0;
  uVar2 = (int)uVar1 / 100 + ((int)uVar1 >> 0x1f);
  func_0x827a37a0(&local_130,0xffffffff82142dfc,
                  (ulonglong)uVar1 + ((longlong)(int)uVar2 + (ulonglong)(uVar2 >> 0x1f)) * -100 +
                  (ulonglong)*(uint *)(iVar6 + 0x42c) * 100);
  uVar3 = func_0x8279c6c8();
  func_0x8279d358(0x15);
  iVar7 = func_0x8279d3b0();
  if (iVar7 == 0) {
    uVar4 = func_0x8279dd90(5,1);
  }
  else {
    uVar4 = func_0x8279cf88(0x48);
  }
  if ((uVar4 & 0xffffffff) == 0) {
    piVar8 = (int *)0x0;
  }
  else {
    piVar8 = (int *)func_0x827a9428(uVar4,*(undefined4 *)(iVar6 + 4),0x15);
  }
  *(int **)(iVar6 + 0x20) = piVar8;
  iVar7 = *piVar8;
  uVar5 = func_0x82822f48(&local_130);
  (**(code **)(iVar7 + 0x10))(*(undefined4 *)(iVar6 + 0x20),uVar5,8);
  func_0x8279d358(uVar3);
  *(undefined4 *)(iVar6 + 0x434) = 0;
  *(undefined4 *)(iVar6 + 0x3dc) = 1;
  return;
}

