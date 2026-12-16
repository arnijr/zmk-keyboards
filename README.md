# ZMK Keyboards Config

Unified ZMK firmware configuration running on ZMK `main` (Zephyr 4.1), sharing a modified [Miryoku](https://github.com/manna-harbour/miryoku) layout (Dvorak base with TailorKey-tuned Home Row Mods and Nordic/Icelandic combos) across multiple split keyboards.

## Keyboards

| Keyboard | Keys | Controllers | Mode | Sleep |
| :--- | :---: | :--- | :--- | :--- |
| **Ferris Sweep** | 34 | nRFMicro 1.4 (`nrfmicro/nrf52840/zmk`) | Beekeeb Prospector dongle (`xiao_ble//zmk`) | 15 min |
| **GEIGEIGEIST TOTEM** | 38 | Seeed XIAO nRF52840 (`xiao_ble//zmk`) | Standalone BLE split | 60 min |

*(Planned: standalone Toucan 2, Prospector dongle build for TOTEM, Balbuzzard dongle, and cross-OS Nordic/macOS support.)*

## Repository Layout

```text
config/
├── west.yml                    # ZMK main + Prospector module
├── shared/
│   ├── layers.dtsi             # Shared 4-char layer IDs (BASE..MDIA)
│   ├── macros.dtsi             # Dead-key space helpers (m_tksp, m_qtsp, m_tlsp)
│   ├── behaviors.dtsi          # TailorKey HRMs (parameterized per board) + thumbs
│   ├── combos_nordic.dtsi      # Nordic/Icelandic combos (å æ þ ´ ø ö ð)
│   ├── layers_common.dtsi      # Layout-agnostic layers (NAV, MSE, FUNC, MDIA)
│   └── layout_dvorak.dtsi      # Alpha-specific layers (BASE, SYM, NUM)
├── sweep.keymap / sweep.conf / sweep_dongle.conf
├── totem.keymap / totem.conf / totem_left.conf
└── boards/shields/
    ├── sweep/                  # Custom 34-key direct-pin shield + dongle overlay
    └── totem/                  # 38-key matrix shield
```

## Keymap Highlights
- **Base:** TailorKey Dvorak with per-finger Home Row Mods (`tap-preferred`, opposite-hand triggers)
- **7 Layers:** `BASE`, `NAV`, `MSE`, `SYM`, `NUM`, `FUNC`, `MDIA`
- **Thumbs:** `NAV/SPACE`, `MDIA/TAB`, `MSE/ESC` (left) | `SYM/RET`, `NUM/BSPC`, `FUNC/DEL` (right) — 3rd thumbs mapped to thumb combos on 34-key Sweep
- **TOTEM extra outer pinkies:** One-shot Shift (`&sk LSHFT`, left) and acute dead-key (`´`, right)
- **Nordic/Icelandic combos:** `å`, `æ`, `þ`, `´`, `ø`, `ö`, `ð`
- **Media & BT (`MDIA`):** BT profiles `0`–`4`, `BT_PRV`/`BT_NXT`, `BT_CLR`/`BT_CLR_ALL`, `OUT_TOG`/`OUT_USB`, mirrored `&bootloader`, and right-hand media controls (`Stop`, `Prev`, `Vol-`, `Vol+`, `Next`, `Mute`, `Play/Pause`)

## Firmware Artifacts (`build.yaml`)
- `sweep_dongle_prospector` — Central Prospector dongle for Ferris Sweep
- `sweep_left` / `sweep_right` — Peripheral Ferris Sweep halves
- `totem_standalone_left` / `totem_standalone_right` — Standalone TOTEM halves
- `settings_reset` — Reset images for `xiao_ble//zmk` and `nrfmicro/nrf52840/zmk`

## Credits
- **[Miryoku](https://github.com/manna-harbour/miryoku)** by Manna Harbour — foundational 36-key ergonomic layer & thumb architecture
- **[Prospector ZMK Module](https://github.com/carrefinho/prospector-zmk-module)** — dongle status screen
- **[TOTEM](https://github.com/GEIGEIGEIST/TOTEM)** by GEIGEIGEIST & **[Ferris Sweep](https://github.com/davidphilipbarr/Sweep)** by David Philip Barr — keyboard hardware & shield definitions
