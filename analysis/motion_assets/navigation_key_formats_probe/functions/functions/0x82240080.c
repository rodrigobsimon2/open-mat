// rea decompile_all
// name: FUN_82240080
// address: 0x82240080
// body: available
// range: 0x82240080-0x822401a7 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: aa7320c08b53265b7bce10a60dd17e23c6111c6e1d98b42663a6acc10dd901e0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/navigation_key_formats_probe/seeds.tsv (sha256 948c67639dd94e69231a35eb1fdde53769dfffc7ae29fa4951ea71f03bdaf496: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Control flow encountered bad instruction data */

void FUN_82240080(undefined8 param_1,undefined8 param_2,short *param_3,int *param_4)

{
  short sVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  short sStack_5a;
  
  iVar4 = FUN_82efc90c();
  sVar1 = *(short *)(param_4 + 1);
  iVar6 = (int)*param_3;
  if (*(float *)(iVar4 + 0x30) < (float)(longlong)param_3[1]) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  iVar7 = iVar6 + 1;
  if (iVar7 == sVar1) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (iVar7 < sVar1) {
    iVar5 = iVar6 + 2;
    fVar2 = (float)(longlong)param_3[1];
    iVar6 = iVar6 * 2 + *param_4;
    do {
      fVar3 = (float)*(byte *)(iVar6 + 3) + fVar2;
      if (*(float *)(iVar4 + 0x30) <= fVar3) {
        sStack_5a = (short)(int)fVar2;
        *param_3 = (short)iVar7 + -1;
        param_3[1] = sStack_5a;
                    /* WARNING: Bad instruction - Truncating control flow here */
        halt_baddata();
      }
      if (iVar5 == sVar1) {
                    /* WARNING: Bad instruction - Truncating control flow here */
        halt_baddata();
      }
      iVar7 = iVar7 + 1;
      iVar5 = iVar5 + 1;
      fVar2 = fVar3;
      iVar6 = iVar6 + 2;
    } while (iVar7 < sVar1);
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

