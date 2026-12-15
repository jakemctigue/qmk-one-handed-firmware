# QMK One-Handed Firmware

Custom QMK firmware for the **Sofle Choc** split keyboard, configured for **left-half-only one-handed use** with a **frequency-optimized** letter layout. Built for a **Pro Micro RP2040** controller.

## Overview

This firmware turns a single Sofle Choc half into a fully functional keyboard through:

- **7 layers** — BASE, NUM, SYM, NAV, CFG, CAT, GAME
- **32 combos** — single-row chords (2–4 keys, columns 1–4, never on the top row) producing punctuation, symbols, operators, and editing commands
- **Tap dance** — 12 entries on the GAME layer (single tap = key, double tap = F-key)
- **SOCD** — last-input-priority for gaming (W/S, A/D, Q/E pairs)
- **Cat-lock** — hold Ctrl+Alt+Shift for 500ms to lock all keys (pet-proof)
- **RGB matrix** — per-layer color theming with 50ms magenta pulse on combo triggers
- **OLED** — 32×128 rotated display with per-layer bitmaps and WPM counter
- **Encoder** — per-layer turn mapping (volume, page, arrows, scroll, RGB brightness); press = Mute on BASE, Enter on NUM, Tab on SYM, middle-click on NAV, RGB on/off on CFG; hold 500ms to leave GAME

## Hardware

| Component | Value |
|-----------|-------|
| Keyboard | Sofle Choc (left half only) |
| Controller | Pro Micro RP2040 |
| LEDs | WS2812, 29 per half (58 total in split config) |
| Display | SSD1306 OLED 128×32, rotated to 32×128 |
| Encoder | Rotary with push button |

## Firmware Files

All source files live in [`keymap/`](keymap/):

- [`keymap.c`](keymap/keymap.c) — main firmware (layers, combos, tap dance, SOCD, RGB, OLED, encoder)
- [`config.h`](keymap/config.h) — keymap-level configuration (timing, LED count, split settings)
- [`rules.mk`](keymap/rules.mk) — build rules (features, controller conversion)

### Key Config Values

| Setting | Value | Purpose |
|---------|-------|---------|
| `TAPPING_TERM` | 200ms | Hold/tap threshold |
| `COMBO_TERM` | 35ms | Window for combo key presses |
| `COMBO_ONLY_FROM_LAYER` | 0 (BASE) | Chord keys are read from the base layer |
| `COMBO_SHOULD_TRIGGER` | on | Chords fire only while BASE is active (not on NUM, SYM, GAME, …) |
| `RGB_MATRIX_TIMEOUT` | 7,200,000ms (2h) | Auto-off after 2 hours |
| `DYNAMIC_KEYMAP_LAYER_COUNT` | 10 | Max layers |

## Layer Maps

### Layer 0 — BASE (Frequency-Optimized)

The default typing layer with all 26 letters on physical keys, arranged by English frequency. Home row (S-T-H-E-I-O) carries the highest-frequency letters with T-H-E as an inward roll. Row 3 has home-row mods (GUI, ALT, CTL, SFT). All 32 combos fire from this layer.

![BASE Layer](docs/layers/base_layer.svg)

#### BASE Layer — Combo Overlay

All 32 single-row chords, grouped by row.

![BASE Combos](docs/layers/base_combos.svg)

---

### Layer 1 — NUM

Numbers, F-keys, and accented characters. Activated by holding T4 (thumb key 4).

![NUM Layer](docs/layers/num_layer.svg)

#### NUM Layer — Combo Overlay

Shows where the base-layer chords sit on the NUM layout, grouped by row.

![NUM Combos](docs/layers/num_combos.svg)

---

### Layer 2 — SYM

Symbols and operators. Activated by holding T5 (thumb key 5).

- Row 0: dead keys (KC_NO)
- Row 1: literal symbols (`!@#$%^`)
- Row 2: home-row string/math operators
- Row 3: structural/shifted symbols

![SYM Layer](docs/layers/sym_layer.svg)

---

### Layer 3 — NAV

Navigation, cursor movement, and mouse keys. Arrow cluster on the home row in an inverted-T layout.

- **Row 0–1**: Cursor navigation (Home/End, PgUp/PgDn, arrow keys)
- **Row 2**: Mouse keys (MS_L, MS_D, MS_R, BTN1–3)
- **Row 3**: Modifiers (GUI, ALT, CTL, SFT) + CFG layer access
- **Encoder**: Mouse scroll wheel

RGB: Solid green (HSV 85, 255, 200)

![NAV Layer](docs/layers/nav_layer.svg)

---

### Layer 4 — CFG

System configuration, RGB controls, and F-keys. Accessed from NAV via MO(CFG).

- **Row 0**: QK_BOOT (DFU mode), EE_CLR (EEPROM reset), RGB toggle/mode/hue
- **Rows 1–3**: F1–F12
- **Right column**: RGB value and saturation controls
- **Bottom right**: GAME toggle + CAT toggle
- **Encoder**: RGB brightness

RGB: Solid blue (HSV 170, 255, 200)

![CFG Layer](docs/layers/cfg_layer.svg)

---

### Layer 5 — CAT (Cat-Lock)

Pet-proof lockout mode. **Every key is dead** except the unlock key at R3C5.

- **Entry**: Hold Ctrl+Alt+Shift for 500ms
- **Exit**: Press the single UNLOCK key (bottom-right of the main grid)
- **All thumb keys, encoder, and other keys**: completely disabled

RGB: Solid violet (HSV 213, 255, 200)

![CAT Layer](docs/layers/cat_layer.svg)

---

### Layer 6 — GAME

Full gaming layer with WASD movement, SOCD, and tap-dance F-keys.

- **WASD diamond**: Movement keys with last-input-priority SOCD on W/S, A/D, Q/E pairs
- **Number row + R/T/F/G/Z/X/Y**: Tap dance — single tap = letter/number, double tap = F-key
- **Entry**: Hold Q+W+E for 500ms (works from any layer)
- **Exit**: Hold the encoder button for 500ms, or press CK_GAMETOG (T1 thumb)
- **Encoder**: Volume control

RGB: Gradient purple base with burnt-yellow WASD, burnt-orange ring, ice-white numbers, deep-purple mods

![GAME Layer](docs/layers/game_layer.svg)

---

## Combos

32 combos fire exclusively from the BASE layer (`COMBO_ONLY_FROM_LAYER = 0`).

**Layout rule:** every chord uses keys from a single row, in columns 1–4 only (never column 0 or 5). Each row's four chord keys allow 11 chords (6 pairs, 4 triples, 1 four-key), so the home row and row 3 are filled first, row 1 takes the rest, and the hard-to-reach top row (row 0) has none. QMK fires the longest chord whose keys all land within `COMBO_TERM`, so pairs and triples on the same keys don't clash.

| Row (keys) | Chords |
|------------|--------|
| Row 2 — home (T H E I) | E+I→`.` · T+H→`,` · H+E→`'` · H+I→`;` · T+E→`:` · T+I→`?` · T+H+E→`"` · H+E+I→`!` · T+H+I→Tab · T+E+I→Esc · T+H+E+I→Del |
| Row 3 (F Y G C) | F+Y→Undo · Y+G→Copy · Y+C→Paste · F+G→Cut · F+Y+G→Select all · F+C→`->` · G+C→`::` · Y+G+C→`!=` · F+Y+C→`==` · F+G+C→`&&` · F+Y+G+C→`\|\|` |
| Row 1 (R D U L) | R+D→`()` · D+U→`[]` · R+U→`{}` · U+L→`<>` · R+L→`/` · D+L→`\` · R+D+U→`<=` · D+U+L→`>=` · R+D+L→Caps · R+U+L→`#include ` |
| Row 0 | none |

Bracket chords type the pair and leave the cursor between them. F, Y and G are home-row mods, so their chords use the full mod-tap keycodes.

A 50ms magenta LED pulse fires on every combo trigger for visual feedback.

## Combo Trainer

An interactive HTML-based training tool is included at [`docs/trainer/combo_trainer.html`](docs/trainer/combo_trainer.html).

### Features

- **10 training modes**: Adaptive, Combos, Punctuation, Phrases, Code, Warm-up, Phases, Ngram, NUM Map, SYM Map
- **SM-2 spaced repetition** for optimized learning
- **5-phase progressive system**: learn combos in stages
- **Visual key-position grid**: SVG showing finger placement for each character
- **Per-character error analysis** and session timing history
- **Daily goal tracking** with 14-day calendar
- **Export/Import** JSON backup of all progress
- **Orange-on-black** color theme matching the keyboard aesthetic

Open the file directly in any modern browser — no build step or server required.

## Building

Place the `keymap/` contents in your QMK keymap directory:

```
qmk_firmware/keyboards/sofle_choc/keymaps/one_handed/
├── keymap.c
├── config.h
└── rules.mk
```

Compile and flash:

```bash
qmk compile -kb sofle_choc -km one_handed
qmk flash -kb sofle_choc -km one_handed
```

The `rules.mk` includes `CONVERT_TO = promicro_rp2040` for automatic controller conversion. The build produces `sofle_choc_one_handed.uf2`.

To flash by hand: double-tap the controller's reset button (or hold BOOT while plugging in) so it mounts as a USB drive named `RPI-RP2`, then copy the `.uf2` file onto it. The board reboots with the new firmware.

## Notes

- `TAP_DANCE_ENABLE` is `yes`: the 12 GAME-layer keys give their F-key on a double tap.
- `VIA_ENABLE` and `VIAL_ENABLE` are both `no` — this keymap is source-code-only.
- The right half of every layer is filled with `KC_NO` since only the left half is used.
- `SPLIT_KEYBOARD = yes` is retained for electrical compatibility.

## License

This firmware is provided as-is for personal use. QMK firmware is licensed under GPL-2.0.
