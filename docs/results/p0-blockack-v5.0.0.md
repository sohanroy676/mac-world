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

## Finding 4: in v4.2.0 the AP did not aggregate either (fact, measured)
- `cw.cc` set `BE_MaxAmpduSize` only for STAs (0). The AP attribute was left unset, and the AP behaved exactly like `--apAmpdu=0` (output byte-identical on a downlink/both cell). Setting `BE_MaxAmpduSize=65535` explicitly turns AP aggregation on (downlink cell: received 9,530 -> 21,903 packets in 3 s).
- So all v4.x downlink and both-direction results (uplink/downlink waves, `--apDir`) were produced with AP aggregation off, and all v4.x uplink results with STA aggregation off. The ns-3 attribute default of 65535 does not take effect when the attribute is not passed explicitly (cause not investigated; the explicit attribute is applied before the HE/VHT flags).
- The first flag commit (f9ee21a) had changed that default to 65535 by mistake. Fixed: `--apAmpdu` now defaults to -1 = not set (v4.2.0 behaviour); `--apAmpdu=65535` turns it on. The "802.11 default" reference in P1 therefore needs `--staAmpdu=65535 --apAmpdu=65535 --addBaVo=true`.

## Gate G0 (met 2026-12-08)
- v4.2.0 binary (`feature/v4`, optimized) vs v5 defaults (optimized): stdout identical (addresses masked) on three cells: 5,5 uplink seed 1; 5,5 `--apDir=d,b --useRts` seed 2; 4,4,4 chain `--apHidden=1-3` seed 3, each 3 s load 10.
- Debug build vs optimized build (v5, explicit `--apAmpdu=65535`): stdout identical on the same three cells.
- Chain warm-up result: Finding 3.
- Runtime: optimized 2x10 5 s sim ~30 s; 10 s ~58 s. Debug is about 2.5x slower (3 s of 20 STAs took ~70 s).
- Not done yet in P0: ns-3.36 differential trial (gate G0b), delay p50/p95 and per-AP association columns are already in the output (`delayWindow`, "Association check").

## ns-3.36 trial and gate G0b (2026-12-08)
Facts:
- ns-3.36 (cmake; source from gitlab, nsnam.org blocked) builds with GCC 13 using `-include cstdint`. The opengym C++ module from ns3-gym 1.0.0 compiled unchanged with a small CMakeLists. `cw.cc` needed about 10 source changes (`tools/ns336/cw-ns336.patch`) and runs. Time to get there: about 1 hour. Files in `tools/ns336/`.
- Not working on 3.36 yet: the per-AP CW attribute path (readback gives 0/0, so agents and oracle CW grids cannot run), the Python gym bridge (ns3-gym 1.0.2 is on a repo this session cannot read; not tried), all project flags added after v4.2.0.
- Differential, 2x5 STAs uplink load 10, 3 s, seed 1, default CW, optimized, no A-MPDU: ns-3.29 37.2 Mbps (loss_phy 0.61), ns-3.36 24.1 Mbps (loss_phy 0.81). So the models are not interchangeable: every v4 number (BEB references, oracles, learner results) would have to be regenerated.
- 2x10 STAs, seed 1, STA A-MPDU on, AP A-MPDU off: ns-3.36 gives 31.0 and 26.6 Mbps with Jain 0.90/0.81, no starvation (3.29 needs `--addBaVo`). One seed only: the ADDBA behaviour in 3.36 was not traced.
Inference: migration costs the full v4 evidence base plus the gym bridge, and P0-P3 do not need a 3.36 feature (OBSS-PD and OFDMA are optional extensions E3/E4).
**G0b recommendation: stay on ns-3.29 for v5.0.0-v5.4.0** (guarded `src/wifi` edits as in ADR-0011). Revisit 3.36 only if extension E3 (OBSS-PD) or OFDMA is approved. Decision is reversible; I proceeded on 3.29. Tell me if you want the migration instead.
