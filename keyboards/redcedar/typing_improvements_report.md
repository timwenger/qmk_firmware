# Red Cedar typing analysis

Analysis of the five supplied captures, 2026-12-21 through 2026-12-23.
This is a historical snapshot from before the subsequent combo simplification
and autocorrect implementation. For the retained changes, see
[Keystroke logging analysis](./keystroke_logging_analysis.md).
The analysis itself changed no firmware behavior, combo declaration order, or
feature settings. Autocorrect and word macros below were recommendations at
the time of analysis.

The [Leader phrase follow-up](#implementation-follow-up-leader-phrases-2026-12-23)
records the later user-selected macros separately from those original recommendations.

## Summary

- 39,977 six-key USB reports; 19,221 reported non-modifier key-down transitions.
- 1,238 reported Backspace presses: 1,101 without Ctrl and 137 with Ctrl.
  These are not counts of deleted characters: host-generated repeats are invisible.
- Eight capture segments, including reconnects/restarts within F4; no identical
  nonempty segment event streams were found.
- 535 attributable combo activations, including seven logging-enable activations.
- The conservative decoder retained **3,025 word-completion observations**
  and **281 local backspace-revision episodes**. These include fragments and edits,
  not 281 proven spelling mistakes or 3,025 final-document words.
- Start with a small whole-word autocorrect dictionary and, separately, macros for
  **please**, **command**, and **delete**.

## Captures

Paths are relative to this report. Raw keystroke captures are private, local
files ignored by Git; they are not included with this report.

| ID | Capture | Output key-downs | Plain Backspace | Ctrl+Backspace |
|---|---|---:|---:|---:|
| F1 | [Dec 21, 11:23](./2026,12,21.11-23_keyboard.log) | 2,611 | 209 | 16 |
| F2 | [Dec 21, 12:21](./2026,12,21.12-21_keyboard.log) | 4,754 | 199 | 35 |
| F3 | [Dec 22, 09:02](./2026,12,22.9-02_keyboard.log) | 1,639 | 94 | 11 |
| F4 | [Dec 22, numbers toggle](./2026,12,22.11-00_nums-toggle_keyboard.log) | 9,155 | 528 | 67 |
| F5 | [Dec 23, numbers toggle](./2026,12,23.09-24_nums-toggle_keyboard.log) | 1,062 | 71 | 8 |

## 1. Combos, most to least observed

These are attributed activations, not counts of characters such as Enter or Tab.
Attribution requires a synthetic combo-processing record plus a matching action
and recent constituent presses. Historical mod-tap/layer-tap encodings are
normalized for attribution, including the former A and I layer-taps.

Ties retain the definition-file order at the time of analysis.

| Rank | Combo | Activations |
|---:|---|---:|
| 1 | ENTER | 316 |
| 2 | QUOTES | 75 |
| 3 | TAB | 35 |
| 4 | BACK_TICK | 31 |
| 5 | DASH | 21 |
| 6 | L_PARENTHESIS | 18 |
| 7 | CAPS_WORD | 10 |
| 8 | R_PARENTHESIS | 9 |
| 9 | TOGGLE_DEBUG | 7* |
| 10 | SEMICOLON | 3 |
| 11 | DASH_CPY | 3 |
| 12 | ENTER_CPY | 2 |
| 13 | TASK_MANAGER | 1 |
| 14 | L_WIN | 1 |
| 15 | R_WIN | 1 |
| 16 | L_SQUARE_BRACKET | 1 |
| 17 | R_SQUARE_BRACKET | 1 |
| 18 | PAGE_UP | 0 |
| 19 | PAGE_DOWN | 0 |
| 20 | CLOSE_WINDOW | 0 |
| 21 | PRINT_SCREEN | 0 |
| 22 | TOGGLE_TO_L_HAND | 0 |
| 23 | TOGGLE_FROM_L_HAND | 0 |
| 24 | L_CURLY_BRACE | 0 |
| 25 | R_CURLY_BRACE | 0 |
| 26 | SEMICOLON_CPY | 0 |
| 27 | L_HAND_ENTER | 0 |
| 28 | L_HAND_SPACE | 0 |
| 29 | L_BOOTLOADER | 0 |
| 30 | R_BOOTLOADER | 0 |

*TOGGLE_DEBUG counts seven observed enable events at capture starts. Disable
events and use while logging is off are not comprehensively observable.
Bootloader activations can also end a capture before a confirming record.
Zero means no attributable activation, not proof that a combo is unused.

### Historical qualifications

| Combo | F1 | F2 | F3 | F4 | F5 |
|---|---:|---:|---:|---:|---:|
| ENTER | 43 | 82 | 9 | 176 | 6 |
| QUOTES | 10 | 14 | 9 | 35 | 7 |
| TAB | 2 | 8 | 5 | 20 | 0 |
| BACK_TICK | 3 | 0 | 0 | 24 | 4 |
| DASH | 0 | 0 | 0 | 17 | 4 |
| DASH_CPY | 0 | 0 | 0 | 0 | 3 |
| ENTER_CPY | 0 | 0 | 0 | 0 | 2 |

- Enter including its numbers copy totals **318**; dash including its numbers
  copy totals **24**.
- The numbers-copy dash activations are a short three-press burst in F5 around
  uptime 115.6-115.9 seconds. The two numbers-copy Enter activations are another
  burst around 120.4-120.6 seconds. These look like testing, not established
  daily-use frequency.
- The captures have different firmware and logging durations. Do not compare
  raw before/after counts as an improvement rate, or treat a newer combo's
  historical zeros as evidence against it.
- The dictionary is ranked here rather than physically reordered in
  [combos.def](./keymaps/default/combos.def).
  QMK's equal-size overlapping-combo resolution can depend on processing order;
  for example, Enter, dash, and right parenthesis overlap on N/E/I. Sorting
  definitions could therefore change an ambiguous three-key chord's winner.
- A separate existing mismatch: `L_HAND_SPACE` names `LGUI_T(KC_5)` and
  `LALT_T(KC_6)`, whereas LH currently maps those positions to `LALT_T(KC_5)` and
  `LCTL_T(KC_6)`. Its zero count should not be interpreted purely as preference.
  This was not changed.

## 2. Backspace-based spelling observations

### Most repeatedly repaired word families

Counts below are local repair episodes, including corrections made before the
word was finished. They are not independent error-rate estimates.

| Intended word | Observed forms and counts | Interpretation |
|---|---|---|
| this | `thir` x2, `thes` x2, `ths` x1 | Five repairs; some forms could also be incomplete attempts at other words. |
| have | `ahv`, `har`, `ahve`, `havi`, once each | Four spelling/partial-word repairs, plus two separate spacing repairs described below. |
| there | `ther` x2, `theree` x1 | Three repairs; the short form `ther` is not unambiguous in general. |
| other | `othre` x2 | Clearest repeated transposition, present in both F2 and F4. |
| neighbors | `neighboar`, `neighbora`, once each | Two in-progress repairs; too little evidence for a specific full-word rule. |

Two `havea` observations were repaired to `have` followed by a separately typed
`a`: these are **missing-space repairs**, not evidence to delete the article.

Representative evidence:

- `othre`: F2 line 21,235 and F4 line 98,007.
- `ther`: F2 line 73,186 and F3 line 7,147.
- `thir`: F2 line 87,150 and F4 line 63,659.
- `thes`: F4 lines 55,003 and 73,373.
- `havea` spacing repairs: F2 line 40,190 and F4 line 98,817.

### Other useful observed spelling repairs

Each pair below occurred once. A "before boundary" observation may be an
unfinished word, so the exact full misspelling should not be assumed.

| Observed form | Repaired word | Boundary already typed? | Evidence |
|---|---|---|---|
| sesseion | session | No | F1:6529 |
| oaky | okay | No | F1:9836 |
| controll | control | No | F1:34835 |
| nede | need | No | F2:14683 |
| taht | that | Yes | F2:19473 |
| exxor | error | No | F2:27125 |
| desing | design | Yes | F2:94066 |
| intersted | interested | Yes | F3:864 |
| featurs | features | No | F3:8045 |
| clal | call | No | F4:4576 |
| messag | message | Yes | F4:24616 |
| instaed | instead | No | F4:50283 |
| likme | like | No | F4:55632 |
| partila | partial | Yes | F4:73986 |
| importand | important | Yes | F4:100308 |
| emial | email | No | F4:102784 |
| sentecen | sentence | Yes | F4:126043 |
| ahve | have | Yes; Ctrl+Backspace replacement | F4:142720 |
| retunr | return | Yes | F4:174999 |
| outup | output | No | F5:5746 |
| poeplo | people | No | F5:12640 |
| beyong | beyond | Yes | F5:13687 |
| firmwas | firmware | No | F5:16581 |
| workds | words | No | F5:17555 |

This is a selected list of ordinary spelling-related repairs, not a dump of
private text or every edit. For example, `this -> these` and `previously ->
previous` are plausible wording changes, not safe autocorrect rules.
The `plaes -> pleas -> please` sequence in F2 is two successive repairs to
one word, not two independent occasions of misspelling "please."

### Recommended initial autocorrect candidates

The strongest starting rule is `othre -> other`, because it repeats across
captures. The remaining rules are plausible **one-observation candidates**,
not statistically established habits.

Use whole-word boundaries initially:

```text
:othre:     -> other
:taht:      -> that
:desing:    -> design
:intersted: -> interested
:partila:   -> partial
:importand: -> important
:sentecen:  -> sentence
:retunr:    -> return
:beyong:    -> beyond
:ahve:      -> have
```

These rules were proposals at the time of analysis. Whole-word boundaries avoid
changing substrings inside valid words or longer identifiers, but cannot provide
application, language, or password-field awareness. Keep an accessible disable
toggle. The later implementation uses an expanded dictionary; see the linked
improvements document for its status.

Watchlist after more recording: `sesseion`, `instaed`, `emial`, `workds`,
`poeplo`. These look promising, but the observed repair occurred before a
word boundary, so the eventual full mistyped spelling is less certain.

Do **not** initially automate:

- `oaky -> okay`: "oaky" is a legitimate English word.
- `thes -> this`, `ther -> there`: ambiguous intended completions.
- `havea -> have`: this would lose the article; the observed repair was spacing.
- Real-word substitutions such as `this -> these`.
- Old `ei` artifacts such as `worksei -> works`: these can be failed Enter
  chords from older combo behavior, not a stable spelling habit.
- Capitalization artifacts from the earlier Shift setup.

## 3. Word-macro recommendations

Counts are observed completions in reconstructed local typing spans, including
completions later edited. Timing uses the original physical letter-down times,
not delayed USB delivery. All letters retained in these word observations
matched logged physical inputs.

The median excludes backspace-revised occurrences, nonmonotonic physical
timelines, and occurrences with any inter-letter gap above two seconds.
Duration runs from first letter-down to last letter-down; it excludes the
initial decision time, final space, and application response. Pauses can still
reflect thought or interruption rather than finger difficulty.

| Suggested priority | Word/stem | Completions | Clean timing samples | Median duration | Why |
|---:|---|---:|---:|---:|---|
| 1 | please | 13 | 11 | 809 ms | Frequent, relatively slow, useful outside keyboard discussions. |
| 2 | command | 10, plus 6 `commands` | 9 | 694 ms | A stem macro also covers the plural; avoids doubled M. |
| 3 | delete | 11 | 10 | 800 ms | Repeated across F1/F2/F4; five clean samples have a gap of at least 300 ms. |
| 4 | explain | 9 | 9 | 764 ms | Useful recurring request word, with a consistent sample. |
| 5 | output | 7 | 6 | 907 ms | Slow and repaired in F5; T-to-P uses the same left index column in the current layout. |
| 6 | layer | 13 | 13 | 680 ms | Strong frequency here, but likely inflated by keyboard-configuration conversations. |
| 7 | switch | 5 | 4 | 952 ms | Slow in this sample, but weaker evidence and more topic-dependent. |

On a hypothetical two-key trigger, the first three macros could save roughly
**176 letter/trigger key-downs across these captures**, if used every time:
52 for `please`, 80 for `command`/`commands` with a manually typed plural S,
and 44 for `delete`. This is a theoretical key-count saving, not a measured
speed improvement; learning and trigger access can erase it.

### Secondary candidates

- `example`: five completions, three repair-associated observations; only two
  clean timing samples, median 964 ms. Worth watching, not enough evidence yet
  to rank its awkwardness confidently.
- `access`: four clean observations, median 924 ms; doubled C and S offer a
  concrete repetitive-motion reason to consider a macro or Repeat.
- `transparent`: three clean observations, median 1,487 ms. Long, but strongly
  tied to the recent configuration discussion.
- `implementation`: two observations, just one clean timing sample at 2,117 ms.
  Too little evidence for a first-round macro.
- `schedule`: three observations, two repair-associated, one clean sample at
  1,598 ms; all in F1. Collect broader usage before assigning a key.
- `control`: seven observations, all in F1 while Ctrl behavior was being tuned.
  Do not treat this capture-specific vocabulary as a general habit.

### What not to prioritize merely because it is frequent

`this` occurs 60 times but its 53 clean observations have a median of 257 ms.
`that` occurs 37 times with 35 clean observations and a median of 217 ms.
They have high theoretical key savings, but are already quick. A word-macro
trigger and recall time may cost as much as normal typing.

### A low-risk first trial

Try only **please**, **command**, and **delete**, on a small explicit macro
layer or intentional prefix mechanism. Treat suggested mnemonic keys P/C/D as
illustrative, not final bindings.

- Emit words without an automatic trailing space initially, so plural suffixes,
  punctuation, and identifiers remain convenient.
- Decide capitalization and one-shot Shift behavior deliberately.
- Do not take an existing frequent combo's chord just because its output could
  become a word. New alpha combos also need consideration of the current
  Flow-Tap suppression and overlap with existing shortcuts.
- Collect a comparable mixed-work capture before adding more macros.
- No auto-formatting or stenography is proposed here.

## Method and limitations

1. Decode newly pressed HID usages from successive reports, rather than counting
   every appearance of a held key. Include Shift, keypad digits/operators,
   report-level shortcuts, releases, and observable Caps Lock changes.
2. Reset at capture boundaries/reconnects and firmware-clock resets. For local
   word reconstruction, also reset across navigation, unsupported actions,
   shortcuts, and idle gaps longer than five seconds.
3. Use logged original physical press times to avoid treating mod-tap buffering
   as human hesitation. Interpret historical letters from reports, not from
   projecting today's numbers-toggle layout backward.
4. Separate ordinary Backspace and Ctrl+Backspace. Conservatively exclude
   cross-word deletion associations (50 resets), long Backspace holds (11),
   and long character holds (26), because host auto-repeat is not visible.
5. Match local before/after word forms, then distinguish likely spelling edits
   from word changes, spacing repairs, incomplete words, and old firmware
   artifacts. Synthetic self-tests cover transpositions, before/after-boundary
   repairs, Ctrl+Backspace, ordinary words, and cross-word rejection.

The logs do not reveal mouse-driven cursor movement, app focus, clipboard
contents, IME behavior, host remapping, or host-generated repeats. A US host
layout and initially inactive Caps Lock are assumed. These limitations prevent
an exact final-document reconstruction or a trustworthy overall typing-error
rate. No words or private log contents were sent to an external analysis service.

## Implementation follow-up: Leader phrases (2026-12-23)

Following a separate phrase review, the user selected these five macros.
They are implemented additions, not measured improvements or a frequency
ranking from the original keystroke captures. The original `please`, `command`,
and `delete` macro recommendations remain unimplemented.

Press and release the unused right-thumb button, now `QK_LEAD`, then type:

| Sequence after Leader | Exact output |
| --- | --- |
| `t y` | `Thanks so much` |
| `l l` | `It looks like` |
| `l m` | `Let me know` |
| `j c` | `just checking` |
| `l g` | `Looks good to me` |

Capitalization is as shown. No trailing space, punctuation, or Enter is added.
The first letter has no deadline, allowing time to reposition after pressing
the awkward button. Subsequent letters must arrive within 200 ms of each
other. After the last letter, pause for just over 200 ms for the phrase to
be emitted. Escape cancels immediately; unmatched or incomplete sequences
are consumed without output. Use the base layer for these letter sequences.

Leader uses normal tap-key extraction, so the existing Ctrl/T mod-tap can
provide `t` without changing the home-row layout. Configuration stays in
[keyboard.json](./keyboard.json), including the newly mapped
`leader_key.no_timeout` setting; the empty keymap configuration header is unchanged.
Raw messages and private source material are not included in this repository.
