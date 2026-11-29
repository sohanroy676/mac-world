| Cell | Method | Per-AP goodput (Mbit/s) | Utility U | Floors met | Share of the oracle's gain |
|---|---|---|---|---|---|
| 1-3 at 85 dB | BEB | 15.3 / 6.9 / 15.3 | 4.68 | 13/20 | - |
| 1-3 at 85 dB | IdleSense | 13.4 / 12.2 / 13.4 | 7.74 | 20/20 | 0.60 |
| 1-3 at 85 dB | DAC | 18.9 / 5.2 / 18.8 | 6.07 | 0/20 | 0.27 |
| 1-3 at 85 dB | Exact static oracle | 14.4 / 12.8 / 14.4 | 9.81 | 20/20 | 1.00 |
| 1-3 at 85 dB | kwdirect | 14.9 / 12.0 / 14.6 | 9.52 | 20/20 | 0.94 |
| 1-3 at 85 dB | RAFA (3 training seeds, seeds 103-107) | 14.6 / 13.2 / 14.3 (first seed) | 10.06 | 5/5/5 of 5 | 1.05 to 1.06 |
| 1-3 at 85 dB | Global-CW OSCAR (3 training seeds, seeds 103-107) | 14.4 / 13.3 / 14.2 (first seed) | 6.89 | 5/5/0 of 5 | -0.87 to 1.06 |
| 1-3 at 100 dB | BEB | 13.7 / 10.0 / 13.7 | 6.33 | 19/20 | - |
| 1-3 at 100 dB | IdleSense | 12.1 / 14.8 / 12.1 | 7.62 | 18/20 | 0.37 |
| 1-3 at 100 dB | DAC | 16.8 / 8.3 / 16.8 | 8.46 | 0/20 | 0.62 |
| 1-3 at 100 dB | Exact static oracle | 12.9 / 16.0 / 12.9 | 9.78 | 20/20 | 1.00 |
| 1-3 at 100 dB | kwdirect | 13.7 / 13.4 / 13.9 | 9.26 | 20/20 | 0.85 |
| 1-3 at 100 dB | RAFA (3 training seeds, seeds 103-107) | 12.6 / 16.4 / 12.7 (first seed) | 9.73 | 3/5/5 of 5 | 0.95 to 1.02 |
| 1-3 at 100 dB | Global-CW OSCAR (3 training seeds, seeds 103-107) | 12.8 / 16.2 / 12.8 (first seed) | 9.74 | 4/5/3 of 5 | 0.98 to 0.99 |
| 1>3 at 100 dB (one-way) | BEB | 10.0 / 11.1 / 14.4 | 4.62 | 8/20 | - |
| 1>3 at 100 dB (one-way) | IdleSense | 13.8 / 13.9 / 10.9 | 7.37 | 5/20 | n/a |
| 1>3 at 100 dB (one-way) | DAC | 9.3 / 10.7 / 21.0 | 7.41 | 1/20 | n/a |
| 1>3 at 100 dB (one-way) | Exact static oracle | 12.3 / 12.8 / 11.6 | 6.02 | 19/20 | n/a |
| 1>3 at 100 dB (one-way) | kwdirect | 13.3 / 13.4 / 13.3 | 8.56 | 19/20 | n/a |
| 1>3 at 100 dB (one-way) | RAFA (3 training seeds, seeds 103-107) | 13.7 / 14.5 / 10.9 (first seed) | 8.29 | 2/4/4 of 5 | n/a |
| 1>3 at 100 dB (one-way) | Global-CW OSCAR (3 training seeds, seeds 103-107) | 14.5 / 15.3 / 11.2 (first seed) | 9.20 | 2/2/2 of 5 | n/a |

Held-out seeds 103 to 122 (60 s runs, second half), 20 seeds per non-learned method; learners are scored on seeds 103 to 107. U is the proportional-fair utility of the per-AP goodputs (alpha 1). Share = (U - U of BEB) / (U of the oracle - U of BEB); not given for the one-way cell, where only one grid point meets the floors, so the oracle is not an optimum there. 'Floors met' counts the seeds in which every AP keeps at least 95 % of min(its BEB goodput, one third of BEB's total).
