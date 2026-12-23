# Keystroke logging analysis

Log-driven adjustments through 2026-12-23. This records the retained changes,
not every intermediate experiment.

The [detailed five-capture report](./typing_improvements_report.md) contains
combo usage rankings, backspace-based spelling observations, word-macro
recommendations, and the limitations of that evidence. It is a historical
snapshot from before the later combo simplification and autocorrect changes.

## Adjustments

| Area | Evidence from the logs | Adjustment |
| --- | --- | --- |
| Shift | Double capitals such as `THoughts`, followed by correction of the second capital. | Introduced one-shot left Shift: tap for one capital, hold for normal Shift. The current map uses one-shot Shift on both sides. |
| Ctrl shortcuts | Ctrl+V waited until V release, adding roughly 95-104 ms after V-down. | Enabled hold-on-other-key-press for base-layer Ctrl/N, resolving allowed chords on the second key's press. |
| Ctrl chord filtering | The initial N whitelist blocked fast editing chords, including N + Backspace becoming `n` + Backspace. | Removed the restrictive N case and its redundant explicit exceptions; normal opposite-hand Chordal Hold rules apply again. |
| Ctrl navigation | Nine earlier sequences emitted F4 plus an unmodified navigation key. | Also enabled hold-on-other-key-press for navigation-layer Ctrl/F4, the key occupying N's position on that layer. |
| Navigation-layer delay | 32 of 44 activations waited about 300 ms; median 302.5 ms. Inputs could be buffered, not necessarily lost. | Reduced O's tapping term from 300 to 250 ms; this adjustment left other tap-hold keys unchanged. |
| Missed Enter | Three E/I chords only 11-12 ms apart produced `ei`, then two Backspaces and an Enter retry. | Exempted Enter from Flow-Tap-based combo suppression; individual E/I keys retain Flow Tap protection. |
| Combo windows | Successful Enter chords were at most 9 ms apart; an ordinary I/E roll in "review" was 31 ms apart. | Set Enter and Tab to 20 ms, apostrophe to 30 ms, and left other combos at 40 ms. Tab remains subject to typing-time suppression. |
| Reduced combos | Across the five captures, Print Screen had no attributable activations and the left/right Windows combos had one each. Close Window had none and Task Manager had one; capture counts include tests and are not overall usage rates. | Removed the Print Screen and Windows-key combos. Shortened Close Window from Q+W+F+P to W+F+P and Task Manager from Z+X+C+V to X+C+V. Dedicated screenshot and GUI mod-tap keys remain available. |
| Autocorrect | Repeated `othre -> other` repairs, plus individual typos such as `taht`, `desing`, `intersted`, and `retunr`. Partial-word repairs and wording changes were not treated as proven full-word errors. | Enabled native autocorrect through JSON with an expanded 18-entry whole-word dictionary and generated data header. B+D+G toggles it on the base layer; the default is on and the toggle choice persists across reboots. |
| Leader phrases | A later phrase review informed user-selected text shortcuts. The unused right-thumb button is awkward for fluid typing but suitable for intentional, occasional commands. No speed improvement has been measured. | Enabled Leader on that button with five two-letter phrase sequences, no initial timeout, and 200 ms per-key timing. See the [implemented phrase table](./typing_improvements_report.md#implementation-follow-up-leader-phrases-2026-12-23). |

Related cleanup: disabled unused dynamic tapping-term adjustment and removed its
increase, decrease, and print combos. O now uses a fixed 250 ms threshold.

## Safeguards retained

- Flow Tap remains 150 ms. Press-triggered holding was not enabled for all
  home-row modifiers: ordinary T/H typing rolls showed why that would be risky.
- Existing Z + X/C/V and O + J/comma same-hand exceptions remain unchanged.
- Apostrophe and backtick still bypass typing-time combo suppression.
- Combo windows determine recognition eligibility, not guaranteed output latency.
- Autocorrect uses whole-word boundaries and an accessible toggle; it has no
  application or password-field awareness. The expanded dictionary includes
  `oaky -> okay`, despite "oaky" being a legitimate word, so disable it when
  literal spelling must be preserved.
- The dictionary's text source and generated header must both be retained.
  After editing, regenerate before compiling; see the
  [autocorrect instructions](./readme.md#autocorrect).

## Evidence and follow-up

The [earlier capture](./2026,12,21.11-23_keyboard.log) showed Ctrl/navigation
failures. The [later capture](./2026,12,21.12-21_keyboard.log) contained 11 working
Ctrl-navigation sequences and 23 working N-based Ctrl+Backspace sequences, with
no repeat of the identified failure patterns.

The report also covers the Dec 22-23 captures. Different firmware versions,
capture lengths, and testing bursts prevent a controlled before/after comparison.
The autocorrect dictionary and simplified combos need fresh real-work captures
to assess false corrections, accidental chords, and actual usability gains.
The original `please`/`command`/`delete` word macros remain recommendations;
the later user-selected Leader phrases are implemented. Their usefulness and
timing still need real-work evaluation. No auto-formatting or stenography was added.

Supporting logging improvements added firmware timestamps, physical input events
before buffering, USB output reports, tap/hold traces, and a readable decoder.
Raw capture with `Tee-Object` preserves data while displaying live output.
Logs contain keystrokes; keep them private.

Implementation: [keymap.c](./keymaps/default/keymap.c),
[combos.def](./keymaps/default/combos.def), and
[keyboard.json](./keyboard.json).
