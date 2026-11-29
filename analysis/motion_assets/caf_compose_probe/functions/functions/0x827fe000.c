// rea decompile_all
// name: FUN_827fe000
// address: 0x827fe000
// body: available
// range: 0x827fe000-0x827fe09b inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 4bc9be980707dbf9bb6e596ba9f06803705a1bfaa22e34cd07294929d6c76a92
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_compose_probe/seeds.tsv (sha256 f1ef0f699bb8e740dc7306f490589f81a5bb0110cdb2966e174258f0778e86fd: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined8 FUN_827fe000(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  if (*(int **)(param_1 + 0x94) != (int *)0x0) {
    (**(code **)(**(int **)(param_1 + 0x94) + 0x18))();
    uVar1 = *(undefined4 *)(param_1 + 0x98);
    iVar2 = (**(code **)(**(int **)(param_1 + 0x94) + 0x10))(*(int **)(param_1 + 0x94),uVar1);
    if (iVar2 != 0) {
      (**(code **)(**(int **)(param_1 + 0x94) + 0x14))(*(int **)(param_1 + 0x94),uVar1);
      *(undefined4 *)(param_1 + 0xa28) = 1;
      return 1;
    }
  }
  return 0;
}

