# ZMK Config — Ferris Sweep + Prospector Dongle

Personal ZMK firmware configuration running on ZMK `main` (Zephyr 4.1) with a **Beekeeb Prospector** desktop dongle (Seeed Studio XIAO nRF52840 + color status display).

## Hardware
- **Keyboard:** Ferris Sweep (34-key reversible direct-pin PCB) with nRFMicro 1.4 controllers (`nrfmicro/nrf52840/zmk`)
- **Central Dongle:** Seeed Studio XIAO nRF52840 (`xiao_ble//zmk`) running `sweep_dongle prospector_adapter`

## Keymap Highlights
- TailorKey Dvorak base with per-finger Home Row Mods (`tap-preferred`, opposite-hand triggers)
- 7 layers: `BASE`, `NAV`, `MSE`, `SYM`, `NUM`, `FUNC`, `MDIA`
- Left thumbs: `NAV/SPACE`, `MDIA/TAB`, and combo `MSE/ESC`
- Right thumbs: `SYM/RET`, `NUM/BSPC`, and combo `FUNC/DEL`
- Nordic/Icelandic combos (`å`, `æ`, `þ`, `´`, `ø`, `ö`, `ð`) and dead-key macros

## Firmware Artifacts (`build.yaml`)
- `sweep_dongle_prospector` — Central Prospector dongle (holds keymap, BLE host profiles, and display)
- `sweep_left` / `sweep_right` — Peripheral keyboard halves (15-min deep sleep, wake on keypress)
- `settings_reset` — Reset images for XIAO BLE and nRFMicro
