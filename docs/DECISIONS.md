# Architecture and Production Decisions

## D-001 — Infernal Feast Saga is the canonical product

The new Infernal Feast Saga briefs supersede the former GroveQuest concept document. Keep that Word file unchanged as historical input and use the Markdown project docs as current source of truth. Reason: the current request sets a different title, genre, camera, scope and production quality bar.

## D-002 — Third-person action leads the core loop

Use mobile third-person action RPG structure with a 10–15 minute handcrafted vertical slice. Keep physical resource manipulation as a signature tactical layer. Do not use the previous casual, drag-first 2–4 minute loop as the primary game. Reason: the mandatory project-upgrade brief explicitly changes the intended product direction.

## D-003 — Mobile Forward baseline

Start on UE 5.8 Mobile Forward with baked lighting where suitable; do not depend on Nanite/Lumen. Measure other paths on target hardware before adoption.

## D-004 — Defer GAS until requirements justify it

Keep the graybox dependency-light and data-driven. Reassess GAS when abilities, effects, tags, cooldowns and replication-like requirements become concrete. The game is offline single-player, so avoid adding infrastructure without measurable design benefit.

## D-005 — Desktop controls are only a prototype bridge

Keyboard/mouse bindings enable immediate graybox iteration. Production touch input uses Enhanced Input contexts and a responsive landscape HUD; do not claim touch quality before device tests.

## D-006 — No asset purchases or unrelated project reuse

Use built-in shapes or properly licensed free assets; do not modify Gearbound or import its work. Record provenance before production use.
