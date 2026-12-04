# Game Balance — Initial Hypotheses

These values are prototype starting points only. Tune through controlled playtests and record build/device context; do not present them as validated balance. Decision D-008 explains why they differ from the master brief's table.

## Graybox values

Apart from the reaction pairs, these values are hardcoded in C++. The technical design plans to move them into central balance data.

| Parameter | Prototype value | Rationale / next evidence |
|---|---:|---|
| Guardian health | 100 | Simple graybox survival baseline |
| Walk / sprint speed | 430 / 650 cm/s | Sprint measured on Android at 650 cm/s while held |
| Enemy health | 80 | Supports repeated attack feedback |
| Enemy contact damage / telegraph | 8 / 0.5 s | Exposes a readable dodge window; tune on device |
| Enemy attack start / cancel range / cooldown | 145 cm / 190 cm / 1.1 s | Leaving 190 cm during the wind-up cancels the strike (verified on Android) |
| Light attack damage / lockout / reach | 18 / 0.28 s / 155 cm sphere at 120 cm | Fast repeatable test action |
| Heavy attack damage / lockout / reach | 34 / 0.72 s / 190 cm sphere at 135 cm | Clear slower commitment |
| Dodge impulse / protection / cooldown | 720 / 0.20 s / 0.85 s | Protection verified on Android; perfect-dodge rewards pending |
| Lock-on acquisition range | 1500 cm | Nearest enemy within range |
| Resource interaction radius | 330 cm | Makes nearby choice testable |
| Resource launch impulse | 1250 | Tune for stable, controllable mobile physics |
| Cast impact damage | 24 | Plus reaction damage on the second element |
| Consume healing | 26 | Capped at 100 health |
| Cultivate reward | +1 sanctuary seed | No use or persistence yet |
| Defeat respawn delay | 1.5 s | Verified on Android |
| Reaction pair rules | 5 configured pairs | Graybox area damage/stun; Root Snare also heals 14; values in `DefaultGame.ini` |
| Slice session length | 10–15 min target | AAA-inspired vertical-slice brief |

## Master brief reference values

The master brief's starting table, kept for comparison. Several values (inventory, mini-boss, encounter limits) have no graybox equivalent yet.

| Parameter | Brief value |
|---|---:|
| Starting / maximum prototype inventory slots | 3 / 5 |
| Basic object impact damage | 15 |
| Basic / heavy enemy health | 30 / 100 |
| Mini-boss health | 450 |
| Standard encounter duration | 35–50 s |
| Elemental combination bonus | 25% |
| Basic healing sacrifice | 25 HP |
| Dodge cooldown | 2 s |
| Maximum initial simultaneous enemies | 12 |
| Maximum initial active interactive objects | 16 |

## Next evidence

Next pass should capture time-to-kill, hit/miss rate, dodge success, camera comfort, object throw repeatability, and whether Consume/Cast/Cultivate produce different player decisions. Rebalance against touch input and entry-device performance.
