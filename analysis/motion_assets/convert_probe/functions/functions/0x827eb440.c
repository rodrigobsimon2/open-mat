// rea decompile_all
// name: FUN_827eb440
// address: 0x827eb440
// body: available
// range: 0x827eb440-0x827eb54f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: 88bac315c0c38eb59aeae53298db4899eb8af8608a74abe198d839d75e48fd82
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/convert_probe/seeds.tsv (sha256 1bead33fccdaa1c87ff52cd8a38690beb886ccd0800cb2cafe7a0556fdcb3a13: 5 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 4 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_827eb440(undefined8 param_1,ulonglong param_2,int param_3)

{
  char cVar2;
  int iVar1;
  int *piVar3;
  int iVar4;
  
  cVar2 = FUN_82efc904();
  if (((DAT_83577bac != 0) && ((param_2 & 0xffffffff) != 0)) && (param_3 != 0)) {
    piVar3 = (int *)param_2;
    *piVar3 = 0;
    iVar4 = 0;
    piVar3[1] = 0;
    piVar3[2] = 0;
    piVar3[3] = 0;
    piVar3[4] = 0;
    do {
      if ((*(char *)(iVar4 + param_3) == cVar2) &&
         (iVar1 = func_0x82ef45b8(DAT_83577bac,iVar4), iVar1 != 0)) {
        if (*(short *)(iVar1 + 0x2a) == 1) {
          *piVar3 = *piVar3 + 1;
        }
        if (*(short *)(iVar1 + 0x2a) == 2) {
          piVar3[1] = piVar3[1] + 1;
        }
        if (*(short *)(iVar1 + 0x2a) == 3) {
          piVar3[2] = piVar3[2] + 1;
        }
        if (*(short *)(iVar1 + 0x2a) == 4) {
          piVar3[3] = piVar3[3] + 1;
        }
        if (*(short *)(iVar1 + 0x2a) == 5) {
          *piVar3 = *piVar3 + 1;
          piVar3[4] = piVar3[4] + 1;
        }
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < 0x200);
  }
  return;
}

