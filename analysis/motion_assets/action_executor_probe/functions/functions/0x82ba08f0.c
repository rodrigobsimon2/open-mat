// rea decompile_all
// name: FUN_82ba08f0
// address: 0x82ba08f0
// body: available
// range: 0x82ba08f0-0x82ba0a7f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: af3a26b0031e67cbfffdd72a0498c6ef40c9fe47257d062346913ec4935d6fab
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/action_executor_probe/seeds.tsv (sha256 b6a16685feb7c429ddca7a8535072c46a9d63aef5a0af432f7e3b3f81987e43d: 13 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 12 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_82ba08f0(void)

{
  int *piVar1;
  longlong lVar2;
  int *piVar3;
  
  piVar1 = (int *)FUN_82efc90c();
  (**(code **)(*piVar1 + 0xac))();
  func_0x82b61568(piVar1);
  if ((int *)piVar1[0x1bb9] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[0x1bb9] + 0x94))();
  }
  piVar3 = piVar1 + 0x1bbb;
  lVar2 = 0x10;
  do {
    if ((int *)*piVar3 != (int *)0x0) {
      (**(code **)(*(int *)*piVar3 + 0x94))();
    }
    lVar2 = lVar2 + -1;
    piVar3 = piVar3 + 1;
  } while (lVar2 != 0);
  (**(code **)(*(int *)piVar1[0x2fd] + 0x14))();
  func_0x82754e60(piVar1[0x2fd],1,*(undefined4 *)(piVar1[0x2fd] + 0x154));
  if ((int *)piVar1[0x2f2] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[0x2f2] + 0x14))();
  }
  if ((int *)piVar1[0x2fc] != (int *)0x0) {
    (**(code **)(*(int *)piVar1[0x2fc] + 0x14))();
  }
  piVar3 = piVar1 + 0x2ff;
  lVar2 = 0xe;
  do {
    if ((int *)*piVar3 != (int *)0x0) {
      (**(code **)(*(int *)*piVar3 + 0x14))();
    }
    lVar2 = lVar2 + -1;
    piVar3 = piVar3 + 1;
  } while (lVar2 != 0);
  FUN_82ba0118(piVar1 + 0x1595);
  piVar1[0x1b0d] = -1;
  piVar1[0xfa8] = 0;
  piVar1[0xfaa] = 0;
  piVar1[0xfa9] = 0;
  piVar1[0xfab] = 0x3f800000;
  piVar1[0xfae] = 0;
  piVar1[0xfad] = 0;
  piVar1[0xfac] = 0;
  piVar1[0xfaf] = 0x3f800000;
  piVar1[0xfb0] = 0;
  piVar1[0xfb2] = 0;
  piVar1[0xfb1] = 0;
  piVar1[0xfb3] = 0x3f800000;
  piVar1[0xfb6] = 0;
  piVar1[0xfb5] = 0;
  piVar1[0xfb4] = 0;
  piVar1[0xfb7] = 0x3f800000;
  piVar1[0xfba] = 0;
  piVar1[0xfb9] = 0;
  piVar1[0xfb8] = 0;
  piVar1[0xfbb] = 0x3f800000;
  piVar1[0xfbe] = 0;
  piVar1[0xfbd] = 0;
  piVar1[0xfbc] = 0;
  piVar1[0xfbf] = 0x3f800000;
  return;
}

