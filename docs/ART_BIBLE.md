# Art Bible

## Visual thesis

Stylized, painterly fantasy with premium cinematic composition and a clear original identity. The player is a small, capable guardian against expressive living threats. Forms should read first by silhouette, then by broad material/color planes, then by restrained surface detail. Build handcrafted density around a few strong landmarks rather than a huge empty landscape.

## World: Luminous Wilds

The first region contrasts deep indigo shade, living emerald foliage, warm amber Ember, cool mineral Tide, saturated Bloom and sharp Spark. A fractured shrine and root-wrapped beacon organize the opening vista. Ruin is organic and elemental rather than industrial. Environmental storytelling appears in damaged roots, dormant altars, changed vegetation and enemy nesting behavior.

## Palette tokens

| Token | Hex | Use |
|---|---|---|
| Root shadow | `#17282B` | Deep foliage, silhouette anchors |
| Living jade | `#2F7961` | Healthy vegetation |
| Shrine stone | `#777A80` | Neutral structural material |
| Ember gold | `#F0A94A` | Heat family and warm focal accents |
| Tide teal | `#58BFC1` | Water family |
| Bloom rose | `#D881A3` | Growth/healing family |
| Spark ivory | `#F5E8A9` | Electrical highlights |

Hue supports family recognition but never carries gameplay information alone; use shape, animation, particles and icon language too.

## Character and animation

Create original principal designs. Start with strong body/weapon silhouettes, readable face and attachment zones. Production pipeline: concept sheet and turnaround → proportion/silhouette approval → optimized high/low mesh → UV/PBR → skeleton/weights → LODs/collision → animation state machine, montages and hit reactions → portrait and cinematic setup. Use IK, motion warping and facial work when the camera and device budget justify them. Keep animation transitions responsive and anticipation readable.

## Rendering constraints

Stylized PBR, baked/static environmental illumination where suitable, measured dynamic light/shadows, lightweight fog and restrained bloom. Use a small master material library and instances. Limit transparent overdraw, sampler count, material complexity and dynamic lights. Mobile Forward is the starting point. Do not enable Nanite, Lumen, heavy volumetrics or desktop-only post effects to imitate screenshots.

## Mobile budgets (initial hypotheses)

Texture targets: hero 1K–2K where visible, common props 512–1K, small icons/effects 256–512; profile memory before locking. LODs for every repeat/view-critical mesh; collision meshes simplified and named consistently. Character mesh budget and texture residency are set after the first device profile and memory measurements. Effects favor short-lived opaque/small translucent bursts with low particle counts. All budgets are hypotheses until measured.

## Asset gate

Every external or generated asset must have source, exact license/terms, attribution needs, date checked, edits, destination and approval recorded. No paid assets without approval. Audit topology, materials, texture size, dependencies, animation cost, collision and mobile rendering before production import. Keep staging separate from approved project content. The current graybox uses built-in Unreal primitive shapes only.
