## 11. Future work
- A downlink method that works: a model-based CW for the middle AP of a hidden chain (the online search and the learner reach at most 0.41 of the oracle in downlink cells), and a one-way-link method (an AP that nobody defers to cannot be helped by its own CW).
- Distance-based path loss with real positions (the simulator sets loss per pair of BSSs only).
- An OBSS-PD approximation through a per-AP carrier-sense threshold (a PHY change that needs an explicit decision).
- TCP and bursty traffic.
- A controller that matches the beacon-style update rate (Gate C), and a test of the original independent per-AP OSCAR in the max-CW cells.
- A central-critic variant that scales beyond four APs.
- Closing the 0.10 gap of kwdirect in S4 at alpha 1 (hidden chain) with a schedule-aware search.
