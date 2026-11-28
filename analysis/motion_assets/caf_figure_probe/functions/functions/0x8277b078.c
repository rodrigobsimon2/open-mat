// rea decompile_all
// name: entry
// address: 0x8277b078
// body: available
// range: 0x8277b078-0x8277cadb inclusive
// non_contiguous: false
// provider: Ghidra 12.1.3 (ghidra)
// analysis_profile: ecc11d8e5eb3b09520b8d84f2353247df37b4eb4c27907bf36bfe0f4434d13d0
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; The imported Program and temporary project are ephemeral and deleted on close. Annotation operations edit session database metadata; original executable bytes are never written.; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x8277c8f0 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x8277cac8 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x8277cad8 to 0x82efc920 FUN_82efc920 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra analysis was seeded before auto-analysis from /home/rodrigosimon/open-mat/analysis/motion_assets/caf_figure_probe/seeds.tsv (sha256 b55cea11c9367fd3339080c1547c00f654afa981481c5c64f57cb1115ac9bac5: 14 function, 0 code, 0 label entries). Seeded functions, code and names are caller assertions, not Ghidra discoveries.; Seed outcome: 13 functions created, 1 already present, 0 failed; 0 code seeds decoded, 0 failed; 0 labels applied, 0 failed; 0 seeds outside initialized memory.; This session uses Ghidra 12.1.3. The bridge is verified against 12.1.4; other 12.1.x builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void entry(undefined8 param_1,longlong *param_2)

{
  longlong *plVar1;
  int iVar2;
  ulonglong uVar3;
  longlong *plVar4;
  int iVar5;
  
  plVar1 = (longlong *)FUN_82efc8d0();
  plVar4 = (longlong *)0x833c9110;
  if ((uRam833c9870 & 1) == 0) {
    uRam833c9870 = uRam833c9870 | 1;
    uRam833c9128 = 5;
    uRam833c9144 = 0;
    uRam833c9110 = uRam833ccd90;
    uRam833c9118 = uRam833ccd98;
    uRam833c912c = 0;
    uRam833c9162 = 3;
    uRam833c9140 = 8;
    uRam833c9148 = 5;
    uRam833c9120 = 0;
    uRam833c9180 = 0x13;
    uRam833c9160 = 0x10;
    uRam833c9164 = 0;
    uRam833c9122 = 8;
    uRam833c9142 = 8;
    uRam833c9130 = uRam833ccd80;
    uRam833c9150 = uRam833cce40;
    uRam833c9124 = 0;
    uRam833c9170 = uRam833cce50;
    uRam833c9182 = 3;
    uRam833c9184 = 0;
    uRam833c914c = 0;
    uRam833c9168 = 5;
    uRam833c916c = 0;
    uRam833c9138 = uRam833ccd88;
    uRam833c9158 = uRam833cce48;
    uRam833c9178 = uRam833cce58;
    uRam833c9188 = 5;
    uRam833c918c = 0;
    uRam833c9198 = uRam833cce68;
    uRam833c91a0 = 0x16;
    uRam833c91c0 = 0x19;
    uRam833c91e0 = 0x1c;
    uRam833c91c2 = 3;
    uRam833c9200 = 0x1f;
    uRam833c91a4 = 0;
    uRam833c91e2 = 3;
    uRam833c91a8 = 5;
    uRam833c9220 = 0x25;
    uRam833c91c8 = 5;
    uRam833c91e8 = 5;
    uRam833c9202 = 6;
    uRam833c9208 = 5;
    uRam833c9222 = 6;
    uRam833c91cc = 0;
    uRam833c91ec = 0;
    uRam833c920c = 0;
    uRam833c91a2 = 3;
    uRam833c9224 = 0;
    uRam833c9228 = 5;
    uRam833c91c4 = 0;
    uRam833c91e4 = 0;
    uRam833c9190 = uRam833cce60;
    uRam833c91b0 = uRam833cce70;
    uRam833c91b8 = uRam833cce78;
    uRam833c91d0 = uRam833cce80;
    uRam833c91d8 = uRam833cce88;
    uRam833c91f0 = uRam833cce90;
    uRam833c91f8 = uRam833cce98;
    uRam833c9204 = 0;
    uRam833c922c = 0;
    uRam833c9230 = uRam833cceb0;
    uRam833c9242 = 6;
    uRam833c92b0 = uRam833cccd0;
    uRam833c91ac = 0;
    uRam833c9210 = uRam833ccea0;
    uRam833c9218 = uRam833ccea8;
    uRam833c9244 = 0;
    uRam833c9260 = 0x31;
    uRam833c924c = 0;
    uRam833c9280 = 0x32;
    uRam833c9248 = 5;
    uRam833c92a0 = 0x36;
    uRam833c9262 = 1;
    uRam833c92b8 = uRam833cccd8;
    uRam833c9238 = uRam833cceb8;
    uRam833c9268 = 1;
    uRam833c9282 = 4;
    uRam833c92a2 = 4;
    uRam833c9264 = 0;
    uRam833c926c = 0;
    uRam833c9284 = 0;
    uRam833c9288 = 5;
    uRam833c928c = 0;
    uRam833c92a4 = 0;
    uRam833c92a8 = 5;
    uRam833c92ac = 0;
    uRam833c92c0 = 0x3a;
    uRam833c92e0 = 0x3e;
    uRam833c92c2 = 4;
    uRam833c92c4 = 0;
    uRam833c92c8 = 1;
    uRam833c9250 = uRam833ccdc0;
    uRam833c9270 = uRam833cccb0;
    uRam833c9258 = uRam833ccdc8;
    uRam833c9278 = uRam833cccb8;
    uRam833c9290 = uRam833cccc0;
    uRam833c9240 = 0x2b;
    uRam833c9298 = uRam833cccc8;
    uRam833c92e2 = 4;
    uRam833c9300 = 0x42;
    uRam833c9302 = 4;
    uRam833c92e8 = 1;
    uRam833c92e4 = 0;
    uRam833c92ec = 0;
    uRam833c9308 = 1;
    uRam833c9304 = 0;
    uRam833c9320 = 0x46;
    uRam833c9322 = 1;
    uRam833c9340 = 0x47;
    uRam833c9328 = 5;
    uRam833c9342 = 1;
    uRam833c9344 = 0;
    uRam833c9348 = 5;
    uRam833c9362 = 1;
    uRam833c92cc = 0;
    uRam833c9350 = uRam833ccd60;
    uRam833c9364 = 0;
    uRam833c930c = 0;
    uRam833c932c = 0;
    uRam833c9380 = 0x49;
    uRam833c936c = 0;
    uRam833c9324 = 0;
    uRam833c934c = 0;
    uRam833c9360 = 0x48;
    uRam833c9382 = 1;
    uRam833c93a0 = 0x4a;
    uRam833c9388 = 5;
    uRam833c9368 = 5;
    uRam833c9358 = uRam833ccd68;
    uRam833c93a2 = 0x3f;
    uRam833c92d8 = uRam833ccce8;
    uRam833c93c0 = 0x9f;
    uRam833c92d0 = uRam833ccce0;
    uRam833c92f0 = uRam833cccf0;
    uRam833c92f8 = uRam833cccf8;
    uRam833c9310 = uRam833ccdf0;
    uRam833c9318 = uRam833ccdf8;
    uRam833c9330 = uRam833cce00;
    uRam833c93a8 = 1;
    uRam833c9338 = uRam833cce08;
    uRam833c9384 = 0;
    uRam833c938c = 0;
    uRam833c93a4 = 0;
    uRam833c93ac = 0;
    uRam833c93c2 = 1;
    uRam833c93c4 = 0;
    uRam833c93d8 = uRam833ccbc8;
    uRam833c9370 = uRam833ccd70;
    uRam833c9400 = 1;
    uRam833c9420 = 2;
    uRam833c93c8 = 3;
    uRam833c9378 = uRam833ccd78;
    uRam833c93f0 = uRam833ccbd0;
    uRam833c9440 = 3;
    uRam833c9390 = uRam833ccc90;
    uRam833c93e4 = 0;
    uRam833c93cc = 0;
    uRam833c93e0 = 0;
    uRam833c9460 = 4;
    uRam833c9408 = 6;
    uRam833c93f8 = uRam833ccbd8;
    uRam833c9428 = 6;
    uRam833c9448 = 6;
    uRam833c93e2 = 1;
    uRam833c93e8 = 6;
    uRam833c9402 = 1;
    uRam833c9422 = 1;
    uRam833c9442 = 1;
    uRam833c9462 = 1;
    uRam833c93ec = 0;
    uRam833c9410 = uRam833ccbe0;
    uRam833c9464 = 0;
    uRam833c9398 = uRam833ccc98;
    uRam833c93b0 = uRam833ccd40;
    uRam833c93b8 = uRam833ccd48;
    uRam833c9404 = 0;
    uRam833c940c = 0;
    uRam833c93d0 = uRam833ccbc0;
    uRam833c9424 = 0;
    uRam833c942c = 0;
    uRam833c9444 = 0;
    uRam833c944c = 0;
    uRam833c9468 = 6;
    uRam833c946c = 0;
    uRam833c9470 = uRam833ccc10;
    uRam833c9482 = 1;
    uRam833c9418 = uRam833ccbe8;
    uRam833c94a0 = 6;
    uRam833c9490 = uRam833ccc20;
    uRam833c9484 = 0;
    uRam833c94c0 = 7;
    uRam833c9488 = 6;
    uRam833c94a2 = 1;
    uRam833c94c2 = 1;
    uRam833c94e0 = 8;
    uRam833c9498 = uRam833ccc28;
    uRam833c9478 = uRam833ccc18;
    uRam833c948c = 0;
    uRam833c9430 = uRam833ccbf0;
    uRam833c94a4 = 0;
    uRam833c94c4 = 0;
    uRam833c94e2 = 4;
    uRam833c94e4 = 0;
    uRam833c94b0 = uRam833ccc30;
    uRam833c9438 = uRam833ccbf8;
    uRam833c9480 = 5;
    uRam833c94b8 = uRam833ccc38;
    uRam833c94a8 = 6;
    uRam833c94ac = 0;
    uRam833c94c8 = 6;
    uRam833c94cc = 0;
    uRam833c94e8 = 6;
    uRam833c94ec = 0;
    uRam833c94f8 = uRam833ccc58;
    uRam833c9500 = 0xc;
    uRam833c9502 = 4;
    uRam833c9450 = uRam833ccc00;
    uRam833c9458 = uRam833ccc08;
    uRam833c94d0 = uRam833ccc40;
    uRam833c9504 = 0;
    uRam833c9508 = 6;
    uRam833c9520 = 0x10;
    uRam833c9522 = 4;
    uRam833c94d8 = uRam833ccc48;
    uRam833c9524 = 0;
    uRam833c9540 = 0x14;
    uRam833c9510 = uRam833ccc60;
    uRam833c9560 = 0x18;
    uRam833c9518 = uRam833ccc68;
    uRam833c9580 = 0xa0;
    uRam833c9528 = 6;
    uRam833c9542 = 4;
    uRam833c9548 = 6;
    uRam833c9562 = 4;
    uRam833c9568 = 6;
    uRam833c9584 = 0;
    uRam833c9582 = 1;
    uRam833c9530 = uRam833ccc70;
    uRam833c952c = 0;
    uRam833c954c = 0;
    uRam833c950c = 0;
    uRam833c956c = 0;
    uRam833c95a2 = 1;
    uRam833c9590 = uRam833cce20;
    uRam833c9538 = uRam833ccc78;
    uRam833c9544 = 0;
    uRam833c9558 = uRam833ccc88;
    uRam833c9564 = 0;
    uRam833c9588 = 5;
    uRam833c958c = 0;
    uRam833c94f0 = uRam833ccc50;
    uRam833c95ac = 0;
    uRam833c95c0 = 0xa2;
    uRam833c9550 = uRam833ccc80;
    uRam833c95a4 = 0;
    uRam833c9598 = uRam833cce28;
    uRam833c95a8 = 5;
    uRam833c95c8 = 5;
    uRam833c95e0 = 0xa3;
    uRam833c95c2 = 1;
    uRam833c95c4 = 0;
    uRam833c95cc = 0;
    uRam833c95e2 = 1;
    uRam833c95e4 = 0;
    uRam833c9600 = 0xa4;
    uRam833c95e8 = 3;
    uRam833c95b8 = uRam833cce38;
    uRam833c9608 = 5;
    uRam833c9618 = uRam833ccd28;
    uRam833c9602 = 1;
    uRam833c9640 = 0xa6;
    uRam833c95b0 = uRam833cce30;
    uRam833c95d0 = uRam833ccd30;
    uRam833c9610 = uRam833ccd20;
    uRam833c9624 = 0;
    uRam833c95a0 = 0xa1;
    uRam833c9620 = 0xa5;
    uRam833c9570 = uRam833cce10;
    uRam833c9648 = 5;
    uRam833c9630 = uRam833ccd00;
    uRam833c95ec = 0;
    uRam833c9604 = 0;
    uRam833c960c = 0;
    uRam833c9642 = 4;
    uRam833c9578 = uRam833cce18;
    uRam833c95f8 = uRam833ccd18;
    uRam833c95f0 = uRam833ccd10;
    uRam833c9660 = 0xab;
    uRam833c9668 = 3;
    uRam833c9622 = 1;
    uRam833c9628 = 5;
    uRam833c9662 = 0xc;
    uRam833c95d8 = uRam833ccd38;
    uRam833c9680 = 0xb7;
    uRam833c9650 = uRam833ccd50;
    uRam833c9688 = 5;
    uRam833c9644 = 0;
    uRam833c964c = 0;
    uRam833c9664 = 0;
    uRam833c966c = 0;
    uRam833c9682 = 1;
    uRam833c9670 = uRam833ccef0;
    uRam833c96a0 = 0xb8;
    uRam833c962c = 0;
    uRam833c96a4 = 0;
    uRam833c96a2 = 1;
    uRam833c96c2 = 1;
    uRam833c968c = 0;
    uRam833c9684 = 0;
    uRam833c96b0 = uRam833ccf10;
    uRam833c96a8 = 5;
    uRam833c96ac = 0;
    uRam833c96e0 = 0xba;
    uRam833c9638 = uRam833ccd08;
    uRam833c9658 = uRam833ccd58;
    uRam833c9678 = uRam833ccef8;
    uRam833c96b8 = uRam833ccf18;
    uRam833c96c4 = 0;
    uRam833c96c8 = 5;
    uRam833c96cc = 0;
    uRam833c9700 = 0xbb;
    uRam833c96d8 = uRam833ccec8;
    uRam833c96f0 = uRam833cced0;
    uRam833c9690 = uRam833ccf00;
    uRam833c9698 = uRam833ccf08;
    uRam833c96e2 = 1;
    uRam833c96e4 = 0;
    uRam833c96e8 = 1;
    uRam833c96ec = 0;
    uRam833c9702 = 1;
    uRam833c9704 = 0;
    uRam833c9708 = 1;
    uRam833c970c = 0;
    uRam833c96c0 = 0xb9;
    uRam833c96d0 = uRam833ccec0;
    uRam833c96f8 = uRam833cced8;
    uRam833c9710 = uRam833ccee0;
    uRam833c9718 = uRam833ccee8;
    uRam833c9720 = 0xbc;
    uRam833c9722 = 1;
    uRam833c9724 = 0;
    uRam833c9728 = 1;
    uRam833c972c = 0;
    func_0x827a0568(0xffffffff833c9730,0xffffffff820e7a50);
    uRam833c9740 = 0xc0;
    uRam833c9742 = 1;
    uRam833c9748 = 5;
    uRam833c9744 = 1;
    uRam833c974c = 0;
    func_0x827a0568(0xffffffff833c9750,0xffffffff820e7a44);
    uRam833c9760 = 0xd5;
    uRam833c9762 = 1;
    uRam833c9764 = 0;
    uRam833c9768 = 5;
    uRam833c976c = 0;
    func_0x827a0568(0xffffffff833c9770,0xffffffff820e7a34);
    uRam833c9780 = 0xd6;
    uRam833c9782 = 1;
    uRam833c9784 = 0;
    uRam833c9788 = 1;
    uRam833c978c = 0;
    func_0x827a0568(0xffffffff833c9790,0xffffffff820ea960);
    uRam833c97a0 = 0xd9;
    uRam833c97a2 = 1;
    uRam833c97a4 = 0;
    uRam833c97a8 = 1;
    uRam833c97ac = 0;
    func_0x827a0568(0xffffffff833c97b0,0xffffffff820e7a24);
    uRam833c97c0 = 0xda;
    uRam833c97c2 = 1;
    uRam833c97c4 = 0;
    uRam833c97c8 = 5;
    uRam833c97cc = 0;
    func_0x827a0568(0xffffffff833c97d0,0xffffffff820e7a08);
    uRam833c97e0 = 0xdb;
    uRam833c97e2 = 6;
    uRam833c97e4 = 0;
    uRam833c97e8 = 1;
    uRam833c97ec = 0;
    func_0x827a0568(0xffffffff833c97f0,0xffffffff820e79f8);
    uRam833c9800 = 0xe1;
    uRam833c9802 = 1;
    uRam833c9804 = 0;
    uRam833c9808 = 1;
    uRam833c980c = 0;
    func_0x827a0568(0xffffffff833c9810,0xffffffff820e79e8);
    uRam833c9822 = 1;
    uRam833c9824 = 0;
    uRam833c982c = 0;
    uRam833c9844 = 0;
    uRam833c9820 = 0xaa;
    uRam833c9840 = 0xc3;
    uRam833c9860 = 0xc4;
    uRam833c9828 = 5;
    uRam833c9848 = 5;
    uRam833c9868 = 1;
    uRam833c9842 = 1;
    uRam833c9862 = 1;
    uRam833c984c = 0;
    uRam833c9864 = 0;
    uRam833c9850 = uRam833ccfb0;
    uRam833c986c = 0;
    uRam833c9838 = uRam833ccfa8;
    uRam833c9830 = uRam833ccfa0;
    uRam833c9858 = uRam833ccfb8;
  }
  uVar3 = 0;
  do {
    if (*plVar4 == *param_2) {
      if (plVar4[1] == param_2[1]) {
        FUN_82efc920((uVar3 & 0x7ffffff) * 0x20 + -0x7cc36ef0);
        return;
      }
    }
    uVar3 = uVar3 + 1;
    plVar4 = plVar4 + 4;
  } while ((uVar3 & 0xffffffff) < 0x3b);
  if ((uRam833c9870 & 2) == 0) {
    uRam833c9870 = uRam833c9870 | 2;
    func_0x827a0568(0xffffffff833c9100,0xffffffff820ea954);
  }
  if ((uRam833c9870 & 4) == 0) {
    uRam833c9870 = uRam833c9870 | 4;
    func_0x827a0568(0xffffffff833c90f0,0xffffffff820ea948);
  }
  if ((uRam833c9870 & 8) == 0) {
    uRam833c9870 = uRam833c9870 | 8;
    func_0x827a0568(0xffffffff833c90e0,0xffffffff820ea93c);
  }
  if ((uRam833c9870 & 0x10) == 0) {
    uRam833c9870 = uRam833c9870 | 0x10;
    func_0x827a0568(0xffffffff833c90d0,0xffffffff820ea930);
  }
  if ((uRam833c9870 & 0x20) == 0) {
    uRam833c9870 = uRam833c9870 | 0x20;
    func_0x827a0568(0xffffffff833c90c0,0xffffffff820ea924);
  }
  if ((uRam833c9870 & 0x40) == 0) {
    uRam833c9870 = uRam833c9870 | 0x40;
    func_0x827a0568(0xffffffff833c90b0,0xffffffff820ea918);
  }
  if ((uRam833c9870 & 0x80) == 0) {
    uRam833c9870 = uRam833c9870 | 0x80;
    func_0x827a0568(0xffffffff833c90a0,0xffffffff820ea90c);
  }
  if ((uRam833c9870 & 0x100) == 0) {
    uRam833c9870 = uRam833c9870 | 0x100;
    func_0x827a0568(0xffffffff833c9090,0xffffffff820ea900);
  }
  if ((uRam833c9870 & 0x200) == 0) {
    uRam833c9870 = uRam833c9870 | 0x200;
    func_0x827a0568(0xffffffff833c9080,0xffffffff820ea8f8);
  }
  if ((uRam833c9870 & 0x400) == 0) {
    uRam833c9870 = uRam833c9870 | 0x400;
    func_0x827a0568(0xffffffff833c9070,0xffffffff820ea8ec);
  }
  if ((uRam833c9870 & 0x800) == 0) {
    uRam833c9870 = uRam833c9870 | 0x800;
    func_0x827a0568(0xffffffff833c9060,0xffffffff820ea8e0);
  }
  if ((uRam833c9870 & 0x1000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x1000;
    func_0x827a0568(0xffffffff833c9050,0xffffffff820ea8d4);
  }
  if ((uRam833c9870 & 0x2000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x2000;
    func_0x827a0568(0xffffffff833c9040,0xffffffff820ea8c8);
  }
  if ((uRam833c9870 & 0x4000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x4000;
    func_0x827a0568(0xffffffff833c9030,0xffffffff820ea8b8);
  }
  if ((uRam833c9870 & 0x8000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x8000;
    func_0x827a0568(0xffffffff833c9020,0xffffffff820e7d28);
  }
  if ((uRam833c9870 & 0x10000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x10000;
    func_0x827a0568(0xffffffff833c9010,0xffffffff820ea8b0);
  }
  if ((uRam833c9870 & 0x20000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x20000;
    func_0x827a0568(0xffffffff833c9000,0xffffffff820ea8a0);
  }
  if ((uRam833c9870 & 0x40000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x40000;
    func_0x827a0568(0xffffffff833c8ff0,0xffffffff820ea890);
  }
  if ((uRam833c9870 & 0x80000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x80000;
    func_0x827a0568(0xffffffff833c8fe0,0xffffffff820ea880);
  }
  if ((uRam833c9870 & 0x100000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x100000;
    func_0x827a0568(0xffffffff833c8fd0,0xffffffff820ea870);
  }
  if ((uRam833c9870 & 0x200000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x200000;
    func_0x827a0568(0xffffffff833c8fc0,0xffffffff820ea864);
  }
  if ((uRam833c9870 & 0x400000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x400000;
    func_0x827a0568(0xffffffff833c8fb0,0xffffffff820ea854);
  }
  if ((uRam833c9870 & 0x800000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x800000;
    func_0x827a0568(0xffffffff833c8fa0,0xffffffff820ea844);
  }
  if ((uRam833c9870 & 0x1000000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x1000000;
    func_0x827a0568(0xffffffff833c8f90,0xffffffff820ea834);
  }
  if ((uRam833c9870 & 0x2000000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x2000000;
    func_0x827a0568(0xffffffff833c8f80,0xffffffff820ea824);
  }
  if ((uRam833c9870 & 0x4000000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x4000000;
    func_0x827a0568(0xffffffff833c8f70,0xffffffff820ea814);
  }
  if ((uRam833c9870 & 0x8000000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x8000000;
    func_0x827a0568(0xffffffff833c8f60,0xffffffff820ea804);
  }
  if ((uRam833c9870 & 0x10000000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x10000000;
    func_0x827a0568(0xffffffff833c8f50,0xffffffff820ea7f4);
  }
  if ((uRam833c9870 & 0x20000000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x20000000;
    func_0x827a0568(0xffffffff833c8f40,0xffffffff820ea7e4);
  }
  if ((uRam833c9870 & 0x40000000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x40000000;
    func_0x827a0568(0xffffffff833c8f30,0xffffffff820ea7d4);
  }
  if ((uRam833c9870 & 0x80000000) == 0) {
    uRam833c9870 = uRam833c9870 | 0x80000000;
    func_0x827a0568(0xffffffff833c8f20,0xffffffff820ea7c4);
  }
  if ((uRam833c8f10 & 1) == 0) {
    uRam833c8f10 = uRam833c8f10 | 1;
    func_0x827a0568(0xffffffff833c8f00,0xffffffff820ea7b4);
  }
  if ((uRam833c8f10 & 2) == 0) {
    uRam833c8f10 = uRam833c8f10 | 2;
    func_0x827a0568(0xffffffff833c8ef0,0xffffffff820ea7a4);
  }
  if ((uRam833c8f10 & 4) == 0) {
    uRam833c8f10 = uRam833c8f10 | 4;
    func_0x827a0568(0xffffffff833c8ee0,0xffffffff820ea794);
  }
  if ((uRam833c8f10 & 8) == 0) {
    uRam833c8f10 = uRam833c8f10 | 8;
    func_0x827a0568(0xffffffff833c8ed0,0xffffffff820ea784);
  }
  if ((uRam833c8f10 & 0x10) == 0) {
    uRam833c8f10 = uRam833c8f10 | 0x10;
    func_0x827a0568(0xffffffff833c8ec0,0xffffffff820ea778);
  }
  if ((uRam833c8f10 & 0x20) == 0) {
    uRam833c8f10 = uRam833c8f10 | 0x20;
    func_0x827a0568(0xffffffff833c8eb0,0xffffffff820ea768);
  }
  if ((uRam833c8f10 & 0x40) == 0) {
    uRam833c8f10 = uRam833c8f10 | 0x40;
    func_0x827a0568(0xffffffff833c8ea0,0xffffffff820ea758);
  }
  if ((uRam833c8f10 & 0x80) == 0) {
    uRam833c8f10 = uRam833c8f10 | 0x80;
    func_0x827a0568(0xffffffff833c8e90,0xffffffff820ea74c);
  }
  if ((uRam833c8f10 & 0x100) == 0) {
    uRam833c8f10 = uRam833c8f10 | 0x100;
    func_0x827a0568(0xffffffff833c8e80,0xffffffff820ea740);
  }
  if ((uRam833c8f10 & 0x200) == 0) {
    uRam833c8f10 = uRam833c8f10 | 0x200;
    func_0x827a0568(0xffffffff833c8e70,0xffffffff820ea730);
  }
  if ((uRam833c8f10 & 0x400) == 0) {
    uRam833c8f10 = uRam833c8f10 | 0x400;
    func_0x827a0568(0xffffffff833c8e60,0xffffffff820ea720);
  }
  if ((uRam833c8f10 & 0x800) == 0) {
    uRam833c8f10 = uRam833c8f10 | 0x800;
    func_0x827a0568(0xffffffff833c8e50,0xffffffff820ea714);
  }
  if ((uRam833c8f10 & 0x1000) == 0) {
    uRam833c8f10 = uRam833c8f10 | 0x1000;
    func_0x827a0568(0xffffffff833c8e40,0xffffffff820ea704);
  }
  if ((uRam833c8f10 & 0x2000) == 0) {
    uRam833c8f10 = uRam833c8f10 | 0x2000;
    func_0x827a0568(0xffffffff833c8e30,0xffffffff820ea6f8);
  }
  plVar4 = (longlong *)0x0;
  iVar2 = 0;
  if ((*plVar1 == lRam833c9040) && (plVar1[1] == lRam833c9048)) {
    plVar4 = (longlong *)0x833c8cb0;
    if ((uRam833c8f10 & 0x4000) == 0) {
      uRam833c8f10 = uRam833c8f10 | 0x4000;
      func_0x827a0568(0xffffffff833c8cb0,0xffffffff820ea6e8);
      uRam833c8cc0 = 0xcd;
      uRam833c8cc2 = 1;
      uRam833c8cc4 = 0;
      uRam833c8cc8 = 3;
      uRam833c8ccc = 0;
      func_0x827a0568(0xffffffff833c8cd0,0xffffffff820ea6d8);
      uRam833c8ce0 = 0xce;
      uRam833c8ce2 = 1;
      uRam833c8ce4 = 0;
      uRam833c8ce8 = 1;
      uRam833c8cec = 0;
      func_0x827a0568(0xffffffff833c8cf0,0xffffffff820ea6c8);
      uRam833c8d00 = 0xca;
      uRam833c8d02 = 1;
      uRam833c8d04 = 2;
      uRam833c8d08 = 3;
      uRam833c8d0c = 0;
      func_0x827a0568(0xffffffff833c8d10,0xffffffff820ea6bc);
      uRam833c8d20 = 0xcb;
      uRam833c8d22 = 1;
      uRam833c8d24 = 2;
      uRam833c8d28 = 1;
      uRam833c8d2c = 0;
      func_0x827a0568(0xffffffff833c8d30,0xffffffff820ea6ac);
      uRam833c8d40 = 0xcc;
      uRam833c8d42 = 1;
      uRam833c8d44 = 2;
      uRam833c8d48 = 1;
      uRam833c8d4c = 0;
      func_0x827a0568(0xffffffff833c8d50,0xffffffff820ea69c);
      uRam833c8d60 = 0xd0;
      uRam833c8d62 = 1;
      uRam833c8d64 = 0;
      uRam833c8d68 = 1;
      uRam833c8d6c = 0;
      func_0x827a0568(0xffffffff833c8d70,0xffffffff820ea68c);
      uRam833c8d80 = 0xe4;
      uRam833c8d82 = 4;
      uRam833c8d84 = 0;
      uRam833c8d88 = 1;
      uRam833c8d8c = 0;
      func_0x827a0568(0xffffffff833c8d90,0xffffffff820ea67c);
      uRam833c8da0 = 0xe8;
      uRam833c8da2 = 4;
      uRam833c8da4 = 0;
      uRam833c8da8 = 1;
      uRam833c8dac = 0;
      func_0x827a0568(0xffffffff833c8db0,0xffffffff820ea66c);
      uRam833c8dc0 = 0xec;
      uRam833c8dc2 = 1;
      uRam833c8dc4 = 0;
      uRam833c8dc8 = 3;
      uRam833c8dcc = 0;
      func_0x827a0568(0xffffffff833c8dd0,0xffffffff820ea65c);
      uRam833c8de0 = 0xed;
      uRam833c8de2 = 1;
      uRam833c8de4 = 0;
      uRam833c8de8 = 3;
      uRam833c8dec = 0;
      func_0x827a0568(0xffffffff833c8df0,0xffffffff820ea64c);
      uRam833c8e00 = 0;
      uRam833c8e02 = 0;
      uRam833c8e04 = 0;
      uRam833c8e08 = 7;
      uRam833c8e0c = 0;
      func_0x827a0568(0xffffffff833c8e10,0xffffffff820ea63c);
      uRam833c8e20 = 1;
      uRam833c8e22 = 0;
      uRam833c8e24 = 0;
      uRam833c8e28 = 7;
      uRam833c8e2c = 0;
    }
    iVar2 = 0xc;
  }
  else if ((*plVar1 == lRam833c9020) && (plVar1[1] == lRam833c9028)) {
    plVar4 = (longlong *)0x833c8bf0;
    if ((uRam833c8f10 & 0x8000) == 0) {
      uRam833c8f10 = uRam833c8f10 | 0x8000;
      func_0x827a0568(0xffffffff833c8bf0,0xffffffff820ea62c);
      uRam833c8c00 = 200;
      uRam833c8c02 = 1;
      uRam833c8c04 = 0;
      uRam833c8c08 = 3;
      uRam833c8c0c = 0;
      func_0x827a0568(0xffffffff833c8c10,0xffffffff820e84ac);
      uRam833c8c20 = 0xc9;
      uRam833c8c22 = 1;
      uRam833c8c24 = 1;
      uRam833c8c28 = 3;
      uRam833c8c2c = 0;
      func_0x827a0568(0xffffffff833c8c30,0xffffffff820e849c);
      uRam833c8c40 = 0xca;
      uRam833c8c42 = 1;
      uRam833c8c44 = 2;
      uRam833c8c48 = 3;
      uRam833c8c4c = 0;
      func_0x827a0568(0xffffffff833c8c50,0xffffffff820e84cc);
      uRam833c8c60 = 0xcb;
      uRam833c8c62 = 1;
      uRam833c8c64 = 0;
      uRam833c8c68 = 3;
      uRam833c8c6c = 0;
      func_0x827a0568(0xffffffff833c8c70,0xffffffff820ea61c);
      uRam833c8c80 = 0xcd;
      uRam833c8c82 = 1;
      uRam833c8c84 = 0;
      uRam833c8c88 = 3;
      uRam833c8c8c = 0;
      func_0x827a0568(0xffffffff833c8c90,0xffffffff820ea60c);
      uRam833c8ca0 = 0xce;
      uRam833c8ca2 = 1;
      uRam833c8ca4 = 0;
      uRam833c8ca8 = 3;
      uRam833c8cac = 0;
    }
    iVar2 = 6;
  }
  iVar5 = 0;
  if (iVar2 != 0) {
    plVar1 = plVar4;
    do {
      if (*plVar1 == *param_2) {
        if (plVar1[1] == param_2[1]) {
          FUN_82efc920(plVar4 + iVar5 * 4);
          return;
        }
      }
      iVar5 = iVar5 + 1;
      plVar1 = plVar1 + 4;
    } while (iVar5 < iVar2);
  }
  FUN_82efc920(0);
  return;
}

