# Keystroke logging analysis

Log-driven adjustments through 2026-12-21. This records the retained changes,
not every intermediate experiment.

## Adjustments

| Area | Evidence from the logs | Adjustment |
| --- | --- | --- |
| Shift | Double capitals such as `THoughts`, followed by correction of the second capital. | Introduced one-shot left Shift: tap for one capital, hold for normal Shift. The current map uses one-shot Shift on both sides. |
| Ctrl shortcuts | Ctrl+V waited until V release, adding roughly 95-104 ms after V-down. | Enabled hold-on-other-key-press for base-layer Ctrl/N, resolving allowed chords on the second key's press. |
| Ctrl chord filtering | The initial N whitelist blocked fast editing chords, including N + Backspace becoming `n` + Backspace. | Removed the restrictive N case and its redundant explicit exceptions; normal opposite-hand Chordal Hold rules apply again. |
| Ctrl navigation | Nine earlier sequences emitted F4 plus an unmodified navigation key. | Also enabled hold-on-other-key-press for navigation-layer Ctrl/F4, the key occupying N's position on that layer. |
| Navigation-layer delay | 32 of 44 activations waited about 300 ms; median 302.5 ms. Inputs could be buffered, not necessarily lost. | Reduced O's tapping term from 300 to 250 ms, leaving other tap-hold keys at 300 ms. |
| Missed Enter | Three E/I chords only 11-12 ms apart produced `ei`, then two Backspaces and an Enter retry. | Exempted Enter from Flow-Tap-based combo suppression; individual E/I keys retain Flow Tap protection. |
| Combo windows | Successful Enter chords were at most 9 ms apart; an ordinary I/E roll in "review" was 31 ms apart. | Set Enter and Tab to 20 ms, apostrophe to 30 ms, and left other combos at 40 ms. Tab remains subject to typing-time suppression. |

Related cleanup: disabled unused dynamic tapping-term adjustment and removed its
increase, decrease, and print combos. O now uses a fixed 250 ms threshold.

## Safeguards retained

- Flow Tap remains 150 ms. Press-triggered holding was not enabled for all
  home-row modifiers: ordinary T/H typing rolls showed why that would be risky.
- Existing Z + X/C/V and O + J/comma same-hand exceptions remain unchanged.
- Apostrophe and backtick still bypass typing-time combo suppression.
- Combo windows determine recognition eligibility, not guaranteed output latency.

## Evidence and follow-up

The [earlier capture](./2026,12,21.11-23_keyboard.log) showed Ctrl/navigation
failures. The [later capture](./2026,12,21.12-21_keyboard.log) contained 11 working
Ctrl-navigation sequences and 23 working N-based Ctrl+Backspace sequences, with
no repeat of the identified failure patterns.

The newer combo windows, Enter exemption, and 250 ms O threshold still need a
fresh typing capture to assess real-world errors and latency.

Supporting logging improvements added firmware timestamps, physical input events
before buffering, USB output reports, tap/hold traces, and a readable decoder.
Raw capture with `Tee-Object` preserves data while displaying live output.
Logs contain keystrokes; keep them private.

Implementation: [keymap.c](./keymaps/default/keymap.c),
[combos.def](./keymaps/default/combos.def), and
[keyboard.json](./keyboard.json).
