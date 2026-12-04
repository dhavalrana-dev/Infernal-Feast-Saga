# Game Balance — Initial Hypotheses

These values are prototype starting points only. Tune through controlled playtests and record build/device context; do not present them as validated balance.

| Parameter | Prototype value | Rationale / next evidence |
|---|---:|---|
| Guardian health | 100 | Simple graybox survival baseline |
| Enemy health | 80 | Supports repeated attack feedback |
| Enemy contact damage / telegraph | 8 / 0.5 s | Exposes a readable dodge window; tune on device |
| Light attack damage / lockout | 18 / 0.28 s | Fast repeatable test action |
| Heavy attack damage / lockout | 34 / 0.72 s | Clear slower commitment |
| Dodge impulse / recovery gate | 720 / 0.85 s | Prototype feel only; no i-frame implementation yet |
| Resource interaction radius | 330 cm | Makes nearby choice testable |
| Resource launch impulse | 1250 | Tune for stable, controllable mobile physics |
| Reaction pair rules | 5 configured pairs | Graybox area damage/stun; Root Snare also heals 14; values and config loading require gameplay validation |
| Slice session length | 10–15 min target | New AAA-inspired vertical-slice brief |

Next pass should capture time-to-kill, hit/miss rate, dodge success, camera comfort, object throw repeatability, and whether Consume/Cast/Cultivate produce different player decisions. Rebalance against touch input and entry-device performance.
