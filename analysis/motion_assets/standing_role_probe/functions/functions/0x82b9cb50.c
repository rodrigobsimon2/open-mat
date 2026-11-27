// rea decompile_all
// name: FUN_82b9cb50
// address: 0x82b9cb50
// body: available
// range: 0x82b9cb50-0x82b9cd6f inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: af72e3baa40aa3153619e598a2eff0e2fcb7ef3b7936a29ce2fdb5c0b5161a59
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/bjj-decomp/analysis/motion_assets/standing_role_probe/seeds.tsv (sha256 af85dcb7cb629f2d22cd25d565646c41e237cb97fae54e7a6c47eaf3230629ac: 12 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 11 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint * FUN_82b9cb50(undefined8 param_1,undefined8 param_2,undefined8 param_3,ulonglong param_4,
                   ulonglong param_5)

{
  uint uVar1;
  uint *puVar2;
  uint *puVar4;
  int iVar5;
  uint *puVar6;
  ulonglong uVar3;
  uint *puVar7;
  longlong lVar8;
  uint local_60;
  char local_5b;
  char local_5a;
  
  puVar4 = (uint *)FUN_82efc8f4();
  if ((DAT_8335645c & 1) == 0) {
    DAT_83356458 = 0xffffffff;
    DAT_8335645c = DAT_8335645c | 1;
  }
  puVar2 = (uint *)param_3;
  uVar1 = puVar2[1];
  *puVar4 = DAT_83356458;
  puVar7 = (uint *)param_4;
  if (uVar1 == 1) {
    uVar1 = *puVar2;
    *puVar4 = uVar1;
    if ((param_4 & 0xffffffff) != 0) {
      if ((int)puVar2[2] < 1) {
        *puVar7 = ((uVar1 >> 0x18 & 0xf) + (uVar1 >> 0x16 & 0x3c)) * 2 + (uVar1 >> 0x1c);
      }
      else {
        *puVar7 = puVar2[2];
      }
    }
    if ((param_5 & 0xffffffff) != 0) {
      *(int *)param_5 = 0;
    }
    goto LAB_82b9cd04;
  }
  if (uVar1 == 2) {
    iVar5 = func_0x82b994e8(param_2,param_3);
    if (iVar5 == 0) goto LAB_82b9cd04;
    if ((param_5 & 0xffffffff) != 0) {
      *(int *)param_5 = iVar5;
    }
    if (*(char *)(iVar5 + 0x1c) != '\0') goto LAB_82b9cd04;
    puVar6 = (uint *)func_0x8223c4f8(iVar5);
    *puVar4 = *puVar6;
    if ((param_4 & 0xffffffff) == 0) goto LAB_82b9cd04;
    if (0 < (int)puVar2[2]) {
      *puVar7 = puVar2[2];
      goto LAB_82b9cd04;
    }
    local_5b = *(char *)(iVar5 + 5);
    local_5a = *(char *)(iVar5 + 6);
  }
  else {
    if (uVar1 != 3) goto LAB_82b9cd04;
    puVar6 = &local_60;
    local_60 = local_60 & 0xffffff;
    lVar8 = 7;
    do {
      puVar6 = (uint *)((int)puVar6 + 1);
      *(undefined1 *)puVar6 = 0;
      lVar8 = lVar8 + -1;
    } while (lVar8 != 0);
    uVar3 = func_0x82b9c7e8(param_2,param_3);
    if ((uVar3 & 0xffffffff) == 0) goto LAB_82b9cd04;
    func_0x8224e298(&local_60,uVar3 + 0x10);
    puVar6 = (uint *)func_0x8223c4f8(&local_60);
    *puVar4 = *puVar6;
    if ((param_4 & 0xffffffff) == 0) goto LAB_82b9cd04;
    if (0 < (int)puVar2[2]) {
      *puVar7 = puVar2[2];
      goto LAB_82b9cd04;
    }
  }
  *puVar7 = (local_5b * 10 + (int)local_5a) - 0x210;
LAB_82b9cd04:
  if ((DAT_8335645c & 1) == 0) {
    DAT_83356458 = 0xffffffff;
    DAT_8335645c = DAT_8335645c | 1;
  }
  if (*puVar4 == DAT_83356458) {
    func_0x8223a598(&local_60,0xffffffff82135178);
    *puVar4 = local_60;
    if ((param_4 & 0xffffffff) != 0) {
      *puVar7 = 0;
    }
  }
  return puVar4;
}

