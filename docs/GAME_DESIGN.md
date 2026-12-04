# Game Design

## Core play

Landscape, over-the-shoulder third-person action. Move, sprint, evade, target, attack and interact contextually. The camera favors clear threat reading over a fixed diorama. Mobile virtual controls are the intended final input; keyboard/mouse is for the first greybox pass.

### Combat verbs

- Walk/run/sprint, jump where traversal design requires it, and dodge with a short recovery window.
- Light/heavy attacks with deliberate wind-up, active frames, recovery and cancel rules tuned through play.
- Optional soft target selection and explicit lock-on; target changes should preserve camera comfort.
- Perfect dodge and parry/counter windows, introduced only after reliable enemy telegraphs exist.
- Elemental abilities with readable costs, cooldowns and reaction rules.
- Launch nearby physical resources into enemies, hazards or other objects; clamp speed and use deterministic reaction outcomes.

### Graybox controls

| Action | Keyboard/mouse | Gamepad |
|---|---|---|
| Move / camera | WASD / mouse | Left / right stick |
| Light / heavy attack | Left mouse / Q | South / East face buttons |
| Dodge / sprint | Space / Left Shift | West face button / left shoulder |
| Lock on | Tab | Right stick click |
| Cast / consume / cultivate | E / F / C | North face button / right shoulder / D-pad up |

These are prototype bindings built with Enhanced Input; touch controls and remapping are not implemented.

### Consume, Cast or Cultivate

Each eligible resource supports three distinct verbs:

| Choice | In-run value | Lasting value | Cost |
|---|---|---|---|
| Consume | Immediate heal, defense or elemental burst | None | Resource leaves the run economy |
| Cast | Physics tool, damage, control or reaction setup | None unless recovered | May be lost, spent or exposed to danger |
| Cultivate | Usually no immediate combat swing | Sanctuary restoration, unlock or route progress | Gives up a tactical answer now |

In the graybox, Cast launches the nearest available essence from its position in the arena. With a fiend locked, the orb follows a ballistic arc toward the fiend's position when tapped. Obstacles can intercept it and a moving fiend can evade it. Free casts and targets outside ballistic reach use the guardian's forward throw.

Resources remain authored data: family, mass/launch profile, reaction tags, consume effect, cultivate reward, recovery rules and visual/audio cues. The three choices should differ in cost and clarity, not in menu wording alone.

## Element families

| Family | Combat language | World interaction |
|---|---|---|
| Ember | Burst, pressure, damage over time | Ignites designated dry growth and braziers |
| Tide | Displacement, setup, cleansing | Moves light objects, wets conductive surfaces |
| Bloom | Rooting, healing, area control | Grows marked roots and restores living nodes |
| Spark | Stun, chaining, precision | Conducts through authored wet/metallic fantasy materials |

Initial reaction hypotheses: Ember + Bloom (Wildfire), Tide + Spark (Conductive Arc), Tide + Bloom (Root Snare), Ember + Tide (Steam Burst), and Ember + Spark (Volatile Burst). The graybox reads pair values from `DefaultGame.ini`; all five currently resolve as bounded area damage and stun, with Root Snare also healing the player. Unique chain, damage-over-time, concealment, and VFX/audio behaviors are future work, not implemented yet. Tune and validate clarity/accessibility before treating these as final designs.

## Region one: Luminous Wilds

Handcrafted, compact routes around a broken shrine. Key landmark: a root-wrapped beacon visible from the opening path. Use layered sightlines, a safe tutorial pocket, one traversal loop, one optional discovery and an arena that teaches the boss rules. Environmental narrative tells how living places were severed from their elemental cycle. Keep combat and landmarks readable on a phone screen; avoid empty traversal distance.

## Slice encounter plan

Teach movement and camera; introduce a telegraphed melee enemy; reward a dodge then punish window; add a ranged/controller archetype; place throwable elemental objects near optional hazards; use an elite to test crowd pressure; finish with a boss whose phases alter arena affordances, not only health and damage. Checkpoint before the boss and skip-enabled intro/transition cinematics.

## Encounter rules

- Telegraphs must be distinguishable by shape, animation, sound and timing; color alone is insufficient.
- Limit simultaneous pressure and stagger-lock risk on touch.
- Let the player recover from camera obstruction and interrupted input.
- Give every boss phase a readable state change and recovery opportunity.
- Use controlled destruction and authored break states; do not rely on unbounded Chaos simulation.

## Progression and saving

Persist sanctuary state, unlocked abilities, discovered elements, accessibility/settings, checkpoint and schema version. Run state is separate and may be lost on failure according to clear rules. Commit extraction rewards exactly once; recover safely from suspension and interrupted saves. Prototype cultivated count is temporary and is not yet a real save.
