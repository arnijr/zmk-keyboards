# ZMK Keyboards Config

Unified ZMK firmware configuration running on ZMK `main` (Zephyr 4.1), sharing a modified [Miryoku](https://github.com/manna-harbour/miryoku) layout (Dvorak base with TailorKey-tuned Home Row Mods and Nordic/Icelandic combos) across multiple split keyboards.

## Keyboards

| Keyboard | Keys | Controllers | Mode | Sleep |
| :--- | :---: | :--- | :--- | :--- |
| **Ferris Sweep** | 34 | nRFMicro 1.4 (`nrfmicro/nrf52840/zmk`) | Beekeeb Prospector dongle (`xiao_ble//zmk`) | 15 min |
| **GEIGEIGEIST TOTEM** | 38 | Seeed XIAO nRF52840 (`xiao_ble//zmk`) | Standalone BLE split | 60 min |
| **Beekeeb Toucan 2** | 36 *(42 matrix)* | Seeed XIAO nRF52840 (`xiao_ble//zmk`) | Standalone BLE split + Azoteq TPS43 trackpad + Sharp display | 60 min |

*(Planned: Prospector dongle build for TOTEM, Balbuzzard dongle, and cross-OS Nordic/macOS support.)*

## Repository Layout

```text
config/
├── west.yml                    # ZMK main + Prospector, RGBLED, Azoteq & zoom modules
├── shared/
│   ├── layers.dtsi             # Shared 4-char layer IDs (BASE..MDIA)
│   ├── macros.dtsi             # Dead-key space helpers (m_tksp, m_qtsp, m_tlsp)
│   ├── behaviors.dtsi          # TailorKey HRMs (parameterized per board) + thumbs
│   ├── combos_nordic.dtsi      # Nordic/Icelandic combos (å æ þ ´ ø ö ð)
│   ├── layers_common.dtsi      # Layout-agnostic layers (GAME, NAV, MSE, FUNC, MDIA)
│   └── layout_dvorak.dtsi      # Alpha-specific layers (BASE, SYM, NUM)
├── sweep.keymap / sweep.conf / sweep_dongle.conf
├── totem.keymap / totem.conf / totem_left.conf
├── toucan.keymap / toucan_left.conf / toucan_right.conf
└── boards/shields/
    ├── sweep/                  # Custom 34-key direct-pin shield + dongle overlay
    ├── totem/                  # 38-key matrix shield
    ├── toucan/                 # 42-key matrix shield + TPS43 trackpad config
    └── nice_view_gem/          # LVGL 9 Toucan status screen (birdy logo, L/R battery, sleep)
```

## Layout Overview

This layout adapts [Miryoku](https://github.com/manna-harbour/miryoku) around a **Dvorak** base, **TailorKey**-tuned Home Row Mods, and **Nordic/Icelandic** input on US-International:

- **Home Row Mods (`GACS`):** `GUI` (pinky), `Alt` (ring), `Ctrl` (middle), `Shift` (index), plus `RAlt` on top-row ring fingers (`,` / `R`). Per-finger `tapping-term-ms` (`260 / 240 / 230 / 190 ms` pinky → index), `tap-preferred`, `quick-tap-ms = 300`, `require-prior-idle-ms = 150 / 100 ms`, `hold-trigger-on-release`, and opposite-hand triggers.
- **Miryoku thumb swap (`MDIA` ↔ `MSE`):** `MDIA` is promoted to the inner left `TAB` thumb (`&thumbs MDIA TAB`) for easy media/BT access, while `MSE` moves to the outer left `ESC` thumb (or left thumb combo on 34-key Sweep).
- **34-key Sweep adaptations:** Missing outer thumbs are covered by thumb combos (`MSE/ESC`, `FUNC/DEL`, `DEL` on `NAV`, `MClick` on `MSE`, `)` on `SYM`, `K_APP` on `FUNC`). `NUM` keeps `0` and `-` on the `SPACE` and `TAB` thumbs to preserve 36/38-key muscle memory.
- **38-key TOTEM outer pinkies:** One-shot Shift (`&sk LSHFT`, left) and acute accent dead-key (`´`, right).
- **Dead-key helpers:** Macros send `'` + Space (`m_qtsp`), `` ` `` + Space (`m_tksp`), and `~` + Space (`m_tlsp`) so punctuation types cleanly on US-International layouts without waiting for a second keystroke.

### Layers

| # | Name | Trigger | Purpose |
| :-: | :--- | :--- | :--- |
| `0` | `BASE` | Default | TailorKey Dvorak + Home Row Mods |
| `1` | `GAME` | Toggle (`MDIA` + `J`) | Plain QWERTY (no HRMs / no Nordic combos) for gaming & demos; plain `SPACE`, `NAV` on `ESC` thumb/combo |
| `2` | `NAV` | Hold Left `SPACE` thumb | Clipboard shortcuts, `Caps Word`, arrows, `Home`/`End`/`PgUp`/`PgDn` |
| `3` | `MSE` | Hold Left `ESC` thumb / L combo | Mouse movement, scroll, and click keys |
| `4` | `SYM` | Hold Right `RET` thumb | Shifted number-row symbols, brackets, `¿` / `¡` / `ß` |
| `5` | `NUM` | Hold Right `BSPC` thumb | Left-hand numpad, `/`, `=`, `\`, quotes/ticks |
| `6` | `FUNC` | Hold Right `DEL` thumb / R combo | `F1`–`F12`, `PrtSc`, `ScrLk`, `K_APP` |
| `7` | `MDIA` | Hold Left `TAB` thumb | BT profiles `0`–`4`, `BT_CLR`, `&tog GAME`, `OUT_TOG`/`OUT_USB`, mirrored `&bootloader`, media controls |

### Nordic & Icelandic Combos (`BASE`, 40 ms)

| Character | Keys | Fingers | Binding (US-Intl) |
| :---: | :--- | :--- | :--- |
| **å** | `O + E` | Left ring + middle | `RA(W)` |
| **æ** | `E + U` | Left middle + index | `RA(Z)` |
| **þ** | `, + .` | Left top ring + middle | `RA(T)` |
| **´** *(acute)* | `T + N` | Right middle + ring | `SQT` (dead-key) |
| **ø** | `H + T` | Right index + middle | `RA(L)` |
| **ö** | `H + N` | Right index + ring | `RA(P)` |
| **ð** | `C + R` | Right top middle + ring | `RA(D)` |

## Keymap Diagrams

Auto-generated on keymap changes by [keymap-drawer](https://github.com/caksoylar/keymap-drawer).

<details open>
<summary><strong>Ferris Sweep (34-key)</strong></summary>

![Ferris Sweep Keymap](keymap-drawer/sweep.svg)

</details>

<details>
<summary><strong>GEIGEIGEIST TOTEM (38-key)</strong></summary>

![TOTEM Keymap](keymap-drawer/totem.svg)

</details>

<details>
<summary><strong>Beekeeb Toucan 2 (36 active / 42 matrix)</strong></summary>

![Toucan 2 Keymap](keymap-drawer/toucan.svg)

</details>

## Firmware Artifacts (`build.yaml`)
- `sweep_dongle_prospector` — Central Prospector dongle for Ferris Sweep
- `sweep_left` / `sweep_right` — Peripheral Ferris Sweep halves
- `totem_standalone_left` / `totem_standalone_right` — Standalone TOTEM halves
- `toucan_standalone_left` / `toucan_standalone_right` — Standalone Toucan 2 halves (display + RGBLED / TPS43 trackpad + RGBLED)
- `settings_reset` — Reset images for `xiao_ble//zmk` and `nrfmicro/nrf52840/zmk`

## Credits
- **[Miryoku](https://github.com/manna-harbour/miryoku)** by Manna Harbour — foundational 36-key ergonomic layer & thumb architecture
- **[Prospector ZMK Module](https://github.com/carrefinho/prospector-zmk-module)** — dongle status screen
- **[TOTEM](https://github.com/GEIGEIGEIST/TOTEM)** by GEIGEIGEIST, **[Ferris Sweep](https://github.com/davidphilipbarr/Sweep)** by David Philip Barr & **[Toucan](https://github.com/beekeeb/zmk-keyboard-toucan)** by Beekeeb — keyboard hardware, trackpad/display drivers & shield definitions
- **[keymap-drawer](https://github.com/caksoylar/keymap-drawer)** by caksoylar — automated SVG keymap diagrams
