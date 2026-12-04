# UI and UX Specification

## Design system

Landscape-first, safe-area-aware, high-contrast fantasy UI. Reusable UMG components use centralized color, spacing, type, motion and state tokens. Visual treatment should feel crafted and premium without burying combat information under ornament. Use supported CommonUI behavior where it helps input routing and controller navigation.

## Gameplay HUD

- Upper left: player health/resource and current objective.
- Upper right: pause and compact run information.
- Center/arena: unobstructed combat and contextual lock target health.
- Lower left: customizable movement stick.
- Lower right: light/heavy, dodge, elemental ability and context action cluster.
- Bottom area: carried resource slots (3 at the start, 5 at most in the prototype).
- Resource choice prompt appears only while a resource is selected; show Consume, Cast and Cultivate with distinct cost/reward cues. State the expected effect and cost before the player commits, and avoid accidental double activation.
- Feedback: short hit-stop of about 40–80 ms on significant impacts, brief adjustable camera impulses and optional haptics. Hit-stop must not pause saves, timers or UI navigation.
- Aim mode: direction/charge preview, valid target highlight and predicted reaction cue.

## Screens

Main menu, character/expedition selection, gameplay HUD, pause, settings, inventory/equipment, skill progression, quest journal, world map, collection, sanctuary restoration, boss/results and save/recovery notices. The vertical slice implements only what its content needs: main menu, HUD, pause/settings, sanctuary choice and results.

## Touch and accessibility

Landscape only until a separate portrait camera/UI design exists. Support left-handed control layout, remappable touch positions, adjustable stick/action sizing, safe areas for 16:9 through tall phones and tablets, scalable text, subtitles, screen shake and reduced motion controls. Critical combat cues must not rely on color or sound alone. Pause and resume without losing the current encounter state where safe.

Graybox implementation: native UMG currently provides a left-side drag movement zone, right-side drag camera control, light/heavy/dodge/sprint/lock-on/Cast/Consume/Cultivate/Replay buttons, and a safe-zone vitality/progression display. This is a functional prototype layout, not a final art pass; verify safe areas, multitouch and hit sizes on Android hardware before accepting it.

## Motion and feedback

Short transitions with reduced-motion mode. Reserve hit-stop for confirmed impact and avoid freezing saves/timers/navigation. Camera impulses are brief and adjustable. Target clear touch hit areas, prompt readable icons and avoid dense small text over gameplay.
