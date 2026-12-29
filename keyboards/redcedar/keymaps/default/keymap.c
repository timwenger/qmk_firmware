// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

# include <stdio.h>
# include QMK_KEYBOARD_H
# include "layers.h"
# include "print.h"
# include "g/keymap_combo.h"

// Use a * to disable chordal hold on a key.
// For more control, use the the get_chordal_hold() function below.
const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM =
    LAYOUT(
        'L', 'L', 'L', 'L', 'L', 'L',     'R', 'R', 'R', 'R', 'R', 'R',
        '*', 'L', 'L', 'L', 'L', 'L',     'R', 'R', 'R', 'R', 'R', '*',
        'L', 'L', 'L', 'L', 'L', 'L',     'R', 'R', 'R', 'R', 'R', 'R',
                  'L', 'L', '*',               '*', 'R', 'R',
                            '*', '*',     '*', '*'
    );

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /* Base (qwerty)
     * +-----------------------------------------+                             +-----------------------------------------+
     * | mute |   q  |   w  |   f  |   p  |   g  |                             |   j  |   l  |   u  |   y  | esc  |vol up|
     * |------+------+------+------+------+------|                             |------+------+------+------+------+------|
     * | shift|   a  |   r  |   s  |   t  |   d  |                             |   h  |   n  |   e  |   i  |   o  | shift|
     * |------+------+------+------+------+------|                             |------+------+------+------+------+------|
     * | pause|   z  |   x  |   c  |   v  |   b  |                             |   k  |   m  |   ,  |   .  |   ?  |vol dn|
     * +------+------+------+------+------+------+                             +------+------+------+------+------+------+
     *               | syms | nums |  bpc |                                           |sh/spc|bslsh |fslsh |
     *               +------+-------------+------+                             +------+------+------+------+
     *                             | Lock |prtscn|                             |leader| calc |
     *                             +------+------+                             +------+------+

     */
    [HOME] = LAYOUT(
        KC_AUDIO_MUTE,  KC_Q,           KC_W,               KC_F,            KC_P,              KC_G,             KC_J,      KC_L,            KC_U,           KC_Y,            KC_ESC,          KC_AUDIO_VOL_UP,
        OSM(MOD_LSFT), KC_A,            LGUI_T(KC_R),       LALT_T(KC_S),    LCTL_T(KC_T),      KC_D,             KC_H,      RCTL_T(KC_N),    RALT_T(KC_E),   RGUI_T(KC_I),    LT(R_PKY, KC_O), OSM(MOD_RSFT),
        KC_MPLY,      LT(L_LPKY, KC_Z), KC_X,               KC_C,            KC_V,              KC_B,             KC_K,      KC_M,            KC_COMM,        KC_DOT,          KC_QUES,         KC_AUDIO_VOL_DOWN,
                                        OSL(L_SYM),         OSL(L_PKY),      KC_BSPC,                                        KC_SPC,          KC_BACKSLASH,   KC_SLASH,
                                                                             LWIN(KC_L),        LWIN(LSFT(KC_S)), QK_LEAD,   KC_CALC
    ),
    [LH] = LAYOUT( /*pressing any key on the right side toggles this left-hand only layer off again.*/
        KC_TRNS,        KC_PAST,        KC_7,               KC_8,            KC_9,              KC_PPLS,          TG(LH),    TG(LH),          TG(LH),         TG(LH),          TG(LH),          TG(LH),
        KC_TRNS,        KC_0,           LGUI_T(KC_4),       LALT_T(KC_5),    LCTL_T(KC_6),      KC_EQL,           TG(LH),    TG(LH),          TG(LH),         TG(LH),          TG(LH),          TG(LH),
        KC_TRNS,    LT(L_LPKY,KC_PSLS), KC_1,               KC_2,            KC_3,              KC_PMNS,          TG(LH),    TG(LH),          TG(LH),         TG(LH),          TG(LH),          TG(LH),
                                        KC_COMM,            KC_DOT,          KC_BSPC,                                        TG(LH),          TG(LH),         TG(LH),
                                                                             KC_TRNS,           KC_TRNS,          TG(LH),    TG(LH)
    ),
    [R_PKY] = LAYOUT(
        KC_TRNS,        KC_NO,          QK_MOUSE_BUTTON_2,  KC_UP,           QK_MOUSE_BUTTON_1, KC_NO,            KC_F12,    KC_F7,            KC_F8,         KC_F9,           KC_NO,           KC_TRNS,
        KC_TRNS,        KC_HOME,        KC_LEFT,            KC_DOWN,         KC_RGHT,           KC_END,           KC_F11,    RCTL_T(KC_F4),    RALT_T(KC_F5), RGUI_T(KC_F6),   KC_NO,           KC_TRNS,
        KC_TRNS,        KC_TRNS,        KC_TRNS,            KC_TRNS,         KC_TRNS,           KC_NO,            KC_F10,    KC_F1,            KC_F2,         KC_F3,           KC_NO,           KC_TRNS,
                                        KC_TRNS,            KC_TRNS,         KC_LSFT,/*for arrow keys line select*/          KC_RSFT,          KC_TRNS,        KC_TRNS,
                                                                             KC_TRNS,           KC_TRNS,          KC_TRNS,   KC_TRNS
    ),
    [L_LPKY] = LAYOUT(
        KC_TRNS,        KC_NO,          QK_MOUSE_BUTTON_2,  KC_UP,           QK_MOUSE_BUTTON_1, KC_NO,            KC_F12,    KC_F7,            KC_F8,         KC_F9,           KC_NO,           KC_TRNS,
        KC_TRNS,        KC_HOME,        KC_LEFT,            KC_DOWN,         KC_RGHT,           KC_END,           KC_F11,    RCTL_T(KC_F4),    RALT_T(KC_F5), RGUI_T(KC_F6),   KC_NO,           KC_TRNS,
        KC_TRNS,        KC_NO,          LCTL(KC_X),         LCTL(KC_C),      LCTL(KC_V),        LCTL(KC_S),       KC_F10,    KC_F1,            KC_F2,         KC_F3,           KC_NO,           KC_TRNS,
                                        KC_TRNS,            KC_TRNS,         KC_BSPC,                                        KC_RSFT,          KC_TRNS,        KC_TRNS,
                                                                             KC_TRNS,           KC_TRNS,          KC_TRNS,   KC_TRNS
    ),
    [L_PKY] = LAYOUT( /*pressing most keys on the left side toggles off this nums layer again.*/
        KC_TRNS,        TG(L_PKY),      TG(L_PKY),          TG(L_PKY),       TG(L_PKY),         TG(L_PKY),        KC_PPLS,   KC_7,             KC_8,          KC_9,            KC_PAST,         KC_TRNS,
        KC_TRNS,        TG(L_PKY),      TG(L_PKY),          TG(L_PKY),       TG(L_PKY),         TG(L_PKY),        KC_EQL,    RCTL_T(KC_4),     RALT_T(KC_5),  RGUI_T(KC_6),    KC_0,            KC_TRNS,
        KC_TRNS,        TG(L_PKY),      TG(L_PKY),          TG(L_PKY),       TG(L_PKY),         TG(L_PKY),        KC_PMNS,   KC_1,             KC_2,          KC_3,            KC_PSLS,         KC_TRNS,
                                        KC_TRNS,            KC_TRNS,         KC_BSPC,                                        KC_SPC,           KC_COMM,       KC_DOT,
                                                                             KC_TRNS,           KC_TRNS,          KC_TRNS,   KC_TRNS
    ),
    [L_SYM] = LAYOUT(
        KC_TRNS,        TG(L_SYM),      TG(L_SYM),          TG(L_SYM),       TG(L_SYM),         TG(L_SYM),        KC_PPLS,   KC_AMPR,          KC_ASTR,       KC_LPRN,         KC_PAST,         KC_TRNS,
        KC_TRNS,        TG(L_SYM),      TG(L_SYM),          TG(L_SYM),       TG(L_SYM),         TG(L_SYM),        KC_EQL,    KC_DLR,           KC_PERC,       KC_CIRC,         KC_RPRN,         KC_TRNS,
        KC_TRNS,        TG(L_SYM),      TG(L_SYM),          TG(L_SYM),       TG(L_SYM),         TG(L_SYM),        KC_PMNS,   KC_EXLM,          KC_AT,         KC_HASH,         KC_PSLS,         KC_TRNS,
                                        KC_TRNS,            KC_TRNS,         KC_BSPC,                                        KC_SPC,           KC_COMM,       KC_DOT,
                                                                             KC_TRNS,           KC_TRNS,          KC_TRNS,   KC_TRNS
    ),
    [R_RNG] = LAYOUT( /* for slashes*/
        KC_TRNS,        KC_TRNS,        KC_TRNS,            KC_TRNS,         KC_TRNS,           KC_TRNS,          KC_TRNS,   KC_TRNS,          KC_TRNS,       KC_TRNS,         KC_TRNS,         KC_TRNS,
        KC_TRNS,        KC_TRNS,        KC_BSLS,            KC_SLSH,         KC_MINS,           KC_TRNS,          KC_TRNS,   KC_TRNS,          KC_TRNS,       KC_TRNS,         KC_TRNS,         KC_TRNS,
        KC_TRNS,        KC_TRNS,        KC_TRNS,            KC_TRNS,         KC_TRNS,           KC_TRNS,          KC_TRNS,   KC_TRNS,          KC_TRNS,       KC_TRNS,         KC_TRNS,         KC_TRNS,
                                        KC_TRNS,            KC_TRNS,         KC_LSFT,                                        KC_RSFT,          KC_TRNS,        KC_TRNS,
                                                                             KC_TRNS,           KC_TRNS,          KC_TRNS,   KC_TRNS
    )
};

bool leader_add_user(uint16_t keycode) {
    return keycode == KC_ESC;
}

void leader_end_user(void) {
    if (leader_sequence_two_keys(KC_T, KC_Y)) {
        SEND_STRING("Thank you so much!");
    } else if (leader_sequence_two_keys(KC_L, KC_L)) {
        SEND_STRING("It looks like");
    } else if (leader_sequence_two_keys(KC_L, KC_M)) {
        SEND_STRING("Let me know");
    } else if (leader_sequence_two_keys(KC_J, KC_C)) {
        SEND_STRING("just checking");
    } else if (leader_sequence_two_keys(KC_L, KC_G)) {
        SEND_STRING("Looks good to me");
    }
}

#ifdef CONSOLE_ENABLE
// Add keyboard uptime to the debug_keyboard output
static int8_t timestamped_sendchar(uint8_t c) {
    static bool line_start = true;

    if (line_start && c != '\r' && c != '\n') {
        char prefix[sizeof("[t=4294967295] ")];
        snprintf(prefix, sizeof(prefix), "[t=%lu] ", (unsigned long)timer_read32());
        // Bypass the print hook so the prefix is not timestamped recursively.
        for (const char *p = prefix; *p; ++p) {
            sendchar(*p);
        }
        line_start = false;
    }

    if (c == '\n') {
        line_start = true;
    }
    return sendchar(c);
}

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (debug_enable && IS_KEYEVENT(record->event)) {
        const uint32_t now = timer_read32();
        // Extend the event's 16-bit clock before combo/tap-hold buffering.
        const uint32_t event_time = now - (uint16_t)((uint16_t)now - record->event.time);
        dprintf("input: %lu %u %u %04X %c\n", (unsigned long)event_time,
                record->event.key.row, record->event.key.col, keycode,
                record->event.pressed ? 'd' : 'u');
    }
    return true;
}

// Show timestamped input events and USB key reports when DB_TOGG is enabled.
void keyboard_post_init_user(void) {
    print_set_sendchar(timestamped_sendchar);
    debug_keyboard = true;
}
#endif

// const key_override_t shift_space_enter = ko_make_basic(MOD_MASK_SHIFT, RSFT_T(KC_SPC), KC_ENTER);
const key_override_t shift_backspace_delete = ko_make_basic(MOD_MASK_SHIFT, KC_BSPC, KC_DEL);
const key_override_t exclamation_mark = ko_make_basic(MOD_MASK_SHIFT, KC_QUES, KC_EXCLAIM);

// This globally defines all key overrides to be used
const key_override_t *key_overrides[] = {
  &shift_backspace_delete,
  // &shift_space_enter,
  &exclamation_mark
};



/////////////////////////////////////////////////////
// Hold and tap control                            //
/////////////////////////////////////////////////////

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case OSL(L_PKY):
        case OSL(L_SYM):
            return 500;
        case LT(R_PKY, KC_O):
            return 250;
        default:
            return TAPPING_TERM;
    }
}

uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case OSL(L_PKY):
        case OSL(L_SYM):
            return 500;
        default:
            return QUICK_TAP_TERM;
    }
}

// return true when you don't want chordal hold to interfere (and let permissive hold / hold on other key press do its thing).
// return false when you want chordal hold to force the tap-hold key to be a tap (so you don't accidentally trigger chords / shortcuts)
bool get_chordal_hold(uint16_t tap_hold_keycode, keyrecord_t* tap_hold_record,
    uint16_t other_keycode, keyrecord_t* other_record) {

    switch (tap_hold_keycode) {
        case LT(L_LPKY, KC_Z):
            // Don't wait for tapping term for left-hand-only copy paste, which i use regularly.
            // It's unlikely that I want to press a 'zx' or 'zc' tap sequence, so this is okay.
            // Note that we don't use LCTL(KC_X), etc as the other keycode because the layer isn't yet activated when testing for chordal hold.
            if (other_keycode == KC_X ||
                other_keycode == KC_C ||
                other_keycode == KC_V ||
                other_keycode == KC_B) /*left-hand ctl+s */ {
                return true;
            }
            break;
        case LT(R_PKY, KC_O):
             // F keys that I want to get to very fast using right pinky
             // These are in awkward positions, so they're unlikely to be rolled.
            if (other_keycode == KC_J || // F12 (go to definition)
                other_keycode == KC_COMM) { // F2 (rename)
                return true;
            }
            break;
        case LT(L_LPKY, KC_PSLS): // fast access to navigation keys from left hand mode
            return true;
    }
    // Otherwise defer to the opposite hands rule.
    return get_chordal_hold_default(tap_hold_record, other_record);
}

// List all mod keys that you want to be "Hold on other key press" keys, rather
// than regular permissive hold keys.
// This relies on hold_on_other_key_press_per_key being set to true in the keyboard.json file.
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return keycode == LT(L_LPKY, KC_Z) ||
           keycode == RCTL_T(KC_N) || // for fast access to ctrl + z,x,c,v,s
           keycode == RCTL_T(KC_F4) || // for fast access to ctrl + navigation
           keycode == LT(L_LPKY, KC_PSLS); // for fast access to navigation keys from left hand mode
}

uint16_t get_combo_term(uint16_t combo_index, combo_t *combo) {
    switch (combo_index) {
        case TAB:
        case ENTER:
        case ENTER_CPY:
            return 20;
        case QUOTES:
        case DASH:
        case DASH_CPY:
            return 30;
        default:
            return COMBO_TERM;
    }
}

bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
  // Enable Enter, dash, apostrophe, and backtick combos during regular typing.
    if (combo_index == ENTER ||
        combo_index == ENTER_CPY ||
        combo_index == QUOTES ||
        combo_index == DASH ||
        combo_index == DASH_CPY ||
        combo_index == BACK_TICK) {
        return true;
    }
  // Disable the combo if it's pressed within the Flow Tap term.
  return !within_flow_tap_term(keycode, record);
}

// https://docs.qmk.fm/tap_hold#is-flow-tap-key
// called by get_flow_tap_term for both the tap/hold key and the previous key.
// Implementation is default
bool is_flow_tap_key(uint16_t keycode) {
    if ((get_mods() & (MOD_MASK_CG | MOD_BIT_LALT)) != 0) {
        return false; // Disable Flow Tap on hotkeys.
    }
    switch (get_tap_keycode(keycode)) {
        case KC_SPC:
        case KC_A ... KC_Z:
        case KC_DOT:
        case KC_COMM:
        case KC_SCLN:
        case KC_SLSH:
            return true;
    }
    return false;
}

// https://docs.qmk.fm/tap_hold#get-flow-tap-term
// Return a time of 0 to disable flow tap. In this way, Flow Tap may be disabled for certain tap-hold keys, or when following certain previous keys.
// Implementation is default (only explicitly defined here for clarity and ease of future modification)
uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t* record,
                           uint16_t prev_keycode) {
    if (is_flow_tap_key(keycode) && is_flow_tap_key(prev_keycode)) {
        return FLOW_TAP_TERM;
    }
    return 0;
}






/////////////////////////////////////////////////////
// Joystick mouse movement and scrolling           //
/////////////////////////////////////////////////////





bool left_side_scroll = false;
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case LT(R_PKY, KC_0):
            if(record->event.pressed){
                left_side_scroll = true;
            }
            else {
                left_side_scroll = false;
            }
            return true;
        default:
            return true;
    }
    return true;
}

// The higher the thresholds are, the longer it takes to accumulate to scroll to the next line jump
int vertical_scroll_sum = 0;
int vertical_scroll_threshold = 60;
int horizontal_scroll_sum = 0;
int horizontal_scroll_threshold = 80;
report_mouse_t pointing_device_task_combined_user(report_mouse_t left_report, report_mouse_t right_report) {
    if (left_side_scroll){
        right_report.x = left_report.x;
        right_report.y = left_report.y;
        left_report.x = 0;
        left_report.y = 0;
    }

    vertical_scroll_sum += right_report.y;
    if (vertical_scroll_sum > vertical_scroll_threshold) {
        left_report.v = -1;
        vertical_scroll_sum = 0;
    } else if (vertical_scroll_sum < (vertical_scroll_threshold * -1)) {
        left_report.v = 1;
        vertical_scroll_sum = 0;
    }

    horizontal_scroll_sum += right_report.x;
    if (horizontal_scroll_sum > horizontal_scroll_threshold){
        left_report.h = 1;
        horizontal_scroll_sum = 0;
    } else if (horizontal_scroll_sum < (horizontal_scroll_threshold * -1)){
        left_report.h = -1;
        horizontal_scroll_sum = 0;
    }

    return left_report;
}