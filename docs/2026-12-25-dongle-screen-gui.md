# Conversation: dongle screen GUI (2026-12-25)

## Nik

> I've builded and deployed firmwear to keyboards + dongle with screen. Now explain me the GUI of screen with schema

## Claude

The screen runs the stock YADS layout: 280×240, landscape. The schema comes from the YADS source (`janpfischer/zmk-dongle-screen`, branch `upgrade-4.1`, commit `a8cec26`) plus this repo's config. Claude has not seen the real screen.

```
┌──────────────────────────────────────────┐
│  42                              > USB   │  ← ① WPM       ② output
│                                    BLE   │
│                                      1   │  ← ③ BT profile
│                                          │
│                  Base                    │  ← ④ active layer
│                 ⌃ ⇧ ⌥ ⌘                  │  ← ⑤ held modifiers
│                                          │
│         87                  92           │  ← ⑥ battery %
│     ▬▬▬▬▬▬▬▬▬──         ▬▬▬▬▬▬▬▬▬▬─      │
│       half 1              half 2         │  (these labels not on screen)
└──────────────────────────────────────────┘
```

| # | Widget | Meaning |
|---|---|---|
| ① | WPM | Typing speed. Bare number, no label. |
| ② | Output | `>` marks where keys go: USB or Bluetooth. |
| ③ | BT profile | Active Bluetooth profile, counted from 1. |
| ④ | Layer | Highest active layer: `Base`, `Nav`, `Sym`, `Fun`, `Game`, `Game+`. |
| ⑤ | Modifiers | Ctrl, Shift, Alt, GUI while held. Home-row mods show once the hold triggers. Empty when none. |
| ⑥ | Batteries | One per half. The dongle battery is not shown. |

### Colors

| Item | White | Green | Blue | Yellow | Red |
|---|---|---|---|---|---|
| USB | ready | – | – | – | not ready |
| BLE | profile free, not paired | connected | paired, not connected | – | – |
| Battery | above 10% | – | – | 1–10% | `X` = half disconnected or no data |

### Behavior

- **Sleep:** the screen turns off after 10 min idle. A keypress, a layer change or a half reconnecting wakes it.
- **Brightness:** starts at 80%, which is also the maximum.
- **Screen on/off:** `F22`. It sits only in `Game+`, on the Base `/` key. After switching off with `F22`, normal typing does not wake the screen; press `F22` again.
- **Touch:** does nothing yet. Stock YADS has no touch support.

### Gotchas in the current config

- **Battery sides can be swapped.** Slots follow pairing order, not physical left/right. To check, switch one half off and see which side shows the red `X`.
- **The GUI icon is macOS ⌘.** For the Windows logo, set `CONFIG_DONGLE_SCREEN_SYSTEM_ICON=2` in `totem_dongle.conf`.
- **Brightness keys are missing.** YADS listens for `F23` (down) and `F24` (up); the keymap has neither.

### Open question for Nik

Does the real screen match the schema, or does something look different?
