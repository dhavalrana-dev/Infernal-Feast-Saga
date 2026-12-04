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

## D-007 — Art bible palette replaces the master brief palette

`ART_BIBLE.md` uses its own palette tokens for the AAA-inspired direction. They differ from the master brief's proposed palette; for example, Spark is ivory (`#F5E8A9`) rather than violet (`#A994FF`), and Ember is gold (`#F0A94A`) rather than coral (`#FF7759`). The art bible is the source of truth. Revisit after the first look-development pass, and keep element identity readable without relying on color alone.

## D-008 — Graybox balance values differ from the master brief table

The master brief's starting values (basic enemy health 30, object impact damage 15, healing sacrifice 25, dodge cooldown 2 s) were written for a short physics roguelite. The third-person melee graybox uses its own hypotheses (enemy health 80, cast damage 24, Consume heal 26, dodge cooldown 0.85 s), recorded in `GAME_BALANCE.md`. Both sets are starting points, and neither is validated. Retune through playtests and keep the values in central balance data.

## D-009 — Adopt the master brief's directory layout as content arrives

The target Content, Source, Scripts and Docs layout is recorded in `TECHNICAL_DESIGN.md`. The graybox keeps its flat layout until production content or a second gameplay module needs the structure, which avoids moving files without benefit. Migrate before the first external asset is imported.
