// rea decompile_all
// name: FUN_8223a618
// address: 0x8223a618
// body: available
// range: 0x8223a618-0x8223a6b3 inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ef31c75ba320ef8b356ba0255e39e92f8d89692246157c5969f13deca712b778
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/motion_to_action_probe/seeds.tsv (sha256 d5569d5c7c702f93ebebf0cac29265b6640170145220ae1c935136e02ca12b80: 4 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 3 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_8223a618(uint *param_1,char *param_2)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  
  cVar1 = *param_2;
  uVar7 = (int)cVar1 - 0x37;
  if (cVar1 < 'A') {
    uVar7 = (int)cVar1 - 0x30;
  }
  uVar2 = *param_1;
  uVar7 = uVar7 & 0x3f;
  *param_1 = uVar7 | uVar2 & 0xffffffc0;
  cVar1 = param_2[1];
  if (cVar1 < 'A') {
    uVar8 = (int)cVar1 - 0x30;
  }
  else {
    uVar8 = (int)cVar1 - 0x37;
  }
  uVar8 = (uVar8 & 0x3f) << 6;
  *param_1 = uVar8 | uVar7 | uVar2 & 0xfffff000;
  uVar3 = ((int)param_2[2] & 0xfU) << 0xc;
  *param_1 = uVar3 | uVar8 | uVar7 | uVar2 & 0xffff0000;
  uVar4 = ((int)param_2[3] & 0xfU) << 0x10;
  *param_1 = uVar4 | uVar3 | uVar8 | uVar7 | uVar2 & 0xfff00000;
  uVar5 = ((int)param_2[4] & 0xfU) << 0x14;
  *param_1 = uVar5 | uVar4 | uVar3 | uVar8 | uVar7 | uVar2 & 0xff000000;
  uVar6 = ((int)param_2[6] & 0xfU) << 0x18;
  *param_1 = uVar6 | uVar5 | uVar4 | uVar3 | uVar8 | uVar7 | uVar2 & 0xf0000000;
  *param_1 = (uint)(byte)param_2[7] << 0x1c | uVar6 | uVar5 | uVar4 | uVar3 | uVar8 | uVar7;
  return;
}

