# v5.0.0 P0: BlockAck starvation, metrics, warm-up (2026-12-08)

Build: ns-3.29 optimized profile with `-DNS3_LOG_ENABLE` (so `NS_LOG_UNCOND` diagnostics print); a 5 s 2x10 STA dry run takes about 30 s. Runs: `--dryRun=true --disableGym=true --offeredLoad=10 --apStaCounts=... --staAmpdu=65535`, 3 s unless stated. One seed per row, single runs (screening, not statistics).

## Finding 1: the starvation is an ns-3 management-frame bug under saturation (fact, traced)
- Symptom: with STA A-MPDU on, 2x10 STAs, seed 1: AP1 `jain_flows=0.1` (9 of 10 STAs deliver 0 packets for the whole 10 s), AP1 8.8 Mbps vs AP2 75.7 Mbps. STA A-MPDU off: Jain 0.97. 1x10 and 3,3 STAs: fine.
- Cause (NS_LOG trace of QosTxop, RegularWifiMac, WifiMacQueue): the AP answers each ADDBA request by `PushFront`-ing the response into its BE queue (`regular-wifi-mac.cc` SendAddBaResponse; comment in code: "unclear which queue"). The AP contends with 20 saturated STAs at the same CW, so the head response needed 7 attempts over 0.6 s. The nine responses behind it exceeded the `WifiMacQueue` MaxDelay (500 ms) and were removed ("stayed in the queue for too long"). The nine STAs keep the agreement PENDING, their BE queue returns "no available packets", and ns-3.29 has no ADDBA timeout, so they never send again.
- Fix (guarded, upstream ns-3 change, off by default): `RegularWifiMac::AddBaResponseOnVo` attribute, flag `--addBaVo=true`, sends ADDBA responses through AC_VO. Edits: `src/wifi/model/regular-wifi-mac.{h,cc}`.
- Result, 2x10, seeds 1/2/3, `--addBaVo=true`: Jain per AP 0.88/0.83, 0.70/0.77, 0.76/0.84 and both APs 35-40 Mbps (before, seed 1: 8.8 and 75.7). Default run (flag off) reproduces the old numbers exactly (seed 1: 8.77426 and 75.6885 Mbps).
- The earlier "+140 %" uplink gain from STA A-MPDU partly came from this bug: the winning STAs aggregated while 9 starved. Do not quote it. Fair gain must be re-measured in v5.1.0.

## Finding 2: sink vs flow-monitor mismatch is by design (fact, from code)
- `cw.cc` counts sink packets over the whole run, flow monitor only after `warmup` (1 s). With short runs the two differ a lot (6170 vs 933 packets at 3 s). Not a bug. Use the sink counts (the reward path) and do not mix with flowmon in short runs. Per-flow flowmon Jain values are for the post-warm-up window only.

## Finding 3: 3-AP hidden chain (`--apHidden=1-3`, 10,10,10, load 10)
- Traffic from t=0: middle AP's STAs mostly fail to associate (ok 0-6 of 10), middle AP 0-0.3 Mbps, with or without `--addBaVo`, with or without RTS. This is an association artifact.
- `--trafficStart=2`: all 30 STAs associate (10/10 on every AP). Middle AP still gets 0.2 Mbps (A-MPDU on, 5 s) or 0.8 Mbps (A-MPDU off) while the outer APs get about 62 and 26 Mbps. So the steady-state starvation of the middle BSS is real hidden-node starvation (P2 target), not a startup bug. `--staMaxMissedBeacons=1000` changes nothing.

## Gate G0 status
- Default behaviour unchanged by the new flags: attribute default false; reproduced old numbers in the default run. Full v4.2.0 binary comparison and debug == optimized check: see the end of this file when done.
- Chain warm-up result: recorded above.
